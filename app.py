
import csv
import json
import time
import threading
import subprocess
import sys
import math

from pathlib import Path
from datetime import datetime

import requests
import joblib

from flask import (
    Flask,
    render_template,
    jsonify,
    send_file
)

# ==========================================
# CONFIGURATION
# ==========================================

B = Path(__file__).resolve().parent

cfg = json.loads(
    (B / "config.json").read_text()
)

MODEL_PATH = B / "model.joblib"

if not MODEL_PATH.exists():
    subprocess.check_call([
        sys.executable,
        str(B / "train.py")
    ])

model = joblib.load(MODEL_PATH)

app = Flask(__name__)

# ==========================================
# THRESHOLDS
# ==========================================

MQ2_THRESHOLD = 2000
MQ135_THRESHOLD = 2000
IMPACT_THRESHOLD = 2.5

TELEGRAM_INTERVAL = 300

# ==========================================
# GLOBAL VARIABLES
# ==========================================

lock = threading.Lock()

state = {
    "status": "Connecting",
    "latest": {},
    "history": [],
    "sensor_status": "Waiting for data"
}

log = B / "readings.csv"

fields = [
    "timestamp",
    "mq2",
    "mq135",
    "acceleration",
    "impact",
    "mpu_ok",
    "gas_ready",
    "sensor_status",
    "prediction",
    "confidence",
    "alert"
]

# ==========================================
# CSV INITIALIZATION
# ==========================================

def initialize_csv():

    if log.exists():

        with log.open("r", newline="") as f:
            old_fields = next(csv.reader(f), [])

        if old_fields != fields:

            backup = B / (
                "readings_backup_"
                + datetime.now().strftime("%Y%m%d_%H%M%S")
                + ".csv"
            )

            log.rename(backup)

    if not log.exists():

        with log.open("w", newline="") as f:

            writer = csv.DictWriter(
                f,
                fieldnames=fields
            )

            writer.writeheader()


initialize_csv()

# ==========================================
# BOOLEAN CONVERSION
# ==========================================

def to_bool(value):

    if isinstance(value, bool):
        return value

    return str(value).strip().lower() in (
        "true", "1"
    )

# ==========================================
# TELEGRAM ALERT
# ==========================================

def send_telegram(message):

    token = cfg.get("telegram_token")
    chat_id = cfg.get("telegram_chat_id")

    if not token or not chat_id:

        print("[TELEGRAM] Not configured")
        return False

    try:

        response = requests.post(
            f"https://api.telegram.org/bot{token}/sendMessage",
            json={
                "chat_id": chat_id,
                "text": message
            },
            timeout=8
        )

        response.raise_for_status()

        if response.json().get("ok"):

            print("[TELEGRAM] Alert sent")
            return True

    except requests.RequestException:

        print("[TELEGRAM] Delivery failed")

    return False

# ==========================================
# FIREBASE MONITORING
# ==========================================

def worker():

    token = None
    expiry = 0
    uid = None

    last_timestamp = None
    last_alert = 0
    last_attempt = 0
    was_alert = False

    while True:

        try:

            # Firebase authentication

            if time.time() >= expiry:

                response = requests.post(
                    "https://identitytoolkit.googleapis.com/v1/accounts:signInWithPassword",
                    params={
                        "key": cfg["api_key"]
                    },
                    json={
                        "email": cfg["email"],
                        "password": cfg["password"],
                        "returnSecureToken": True
                    },
                    timeout=10
                )

                response.raise_for_status()

                auth = response.json()

                token = auth["idToken"]
                uid = auth["localId"]

                expiry = (
                    time.time()
                    + int(auth["expiresIn"])
                    - 120
                )

                print("[FIREBASE] Authentication successful")

            # Get latest Firebase readings

            url = (
                cfg["database_url"].rstrip("/")
                + "/workers/"
                + uid
                + "/latest.json"
            )

            response = requests.get(
                url,
                params={"auth": token},
                timeout=10
            )

            if response.status_code == 401:
                expiry = 0

            response.raise_for_status()

            d = response.json()

            if not d:

                with lock:
                    state["status"] = "Waiting for Firebase data"

                time.sleep(3)
                continue

            timestamp = int(d["timestamp"])

            # Check stale readings

            age = time.time() - timestamp / 1000

            if age > 20 or age < -30:

                with lock:
                    state["status"] = "Offline / stale data"
                    state["sensor_status"] = "No fresh readings"

                time.sleep(3)
                continue

            if timestamp == last_timestamp:

                time.sleep(3)
                continue

            # ==================================
            # SENSOR VALUES
            # ==================================

            mq2 = int(d["mq2"])
            mq135 = int(d["mq135"])

            acceleration = float(
                d["acceleration"]
            )

            impact = to_bool(
                d.get("impact", False)
            )

            mpu_ok = to_bool(
                d.get("mpu_ok", False)
            )

            gas_ready = to_bool(
                d.get("gas_ready", False)
            )

            readings_valid = (
                0 <= mq2 <= 4095
                and 0 <= mq135 <= 4095
                and math.isfinite(acceleration)
                and 0 <= acceleration <= 14
            )

            valid = (
                mpu_ok
                and gas_ready
                and readings_valid
            )

            # ==================================
            # SENSOR DIAGNOSTICS
            # ==================================

            problems = []

            if not mpu_ok:
                problems.append("MPU6050 NOT CONNECTED")

            if "gas_ready" not in d:
                problems.append("GAS READY FLAG MISSING")

            elif not gas_ready:
                problems.append("GAS SENSORS WARMING UP")

            if not readings_valid:
                problems.append("INVALID SENSOR READINGS")

            sensor_status = (
                " | ".join(problems)
                if problems
                else "ALL SENSORS READY"
            )

            # ==================================
            # MACHINE LEARNING PREDICTION
            # ==================================

            confidence = None

            if valid:

                x = [[
                    mq2,
                    mq135,
                    acceleration
                ]]

                prediction = str(
                    model.predict(x)[0]
                )

                confidence = round(
                    float(
                        max(model.predict_proba(x)[0])
                    ) * 100,
                    1
                )

            else:

                prediction = "SENSOR NOT READY"

            # ==================================
            # WARNING DETECTION
            # ==================================

            alert = bool(
                mq2 >= MQ2_THRESHOLD
                or mq135 >= MQ135_THRESHOLD
                or impact
                or (
                    mpu_ok
                    and acceleration >= IMPACT_THRESHOLD
                )
                or not valid
                or prediction == "HIGH RESPONSE"
            )

            # ==================================
            # PREPARE DASHBOARD DATA
            # ==================================

            row = {
                "timestamp": timestamp,
                "mq2": mq2,
                "mq135": mq135,
                "acceleration": round(acceleration, 2),
                "impact": impact,
                "mpu_ok": mpu_ok,
                "gas_ready": gas_ready,
                "sensor_status": sensor_status,
                "prediction": prediction,
                "confidence": confidence,
                "alert": alert
            }

            # ==================================
            # CSV LOGGING
            # ==================================

            with lock:

                with log.open(
                    "a",
                    newline=""
                ) as f:

                    writer = csv.DictWriter(
                        f,
                        fieldnames=fields
                    )

                    writer.writerow(row)

                state["status"] = "Live"
                state["latest"] = row
                state["sensor_status"] = sensor_status

                state["history"] = (
                    state["history"] + [row]
                )[-60:]

            last_timestamp = timestamp

            # ==================================
            # TERMINAL OUTPUT
            # ==================================

            print("\n" + "=" * 45)

            print("MQ2          :", mq2)
            print("MQ135        :", mq135)
            print("Acceleration :", round(acceleration, 2))
            print("Impact       :", impact)
            print("MPU6050      :", mpu_ok)
            print("Gas Ready    :", gas_ready)
            print("Sensor Status:", sensor_status)
            print("ML Prediction:", prediction)
            print("Confidence   :", confidence)
            print("Warning      :", alert)

            print("=" * 45)

            # ==================================
            # TELEGRAM NOTIFICATIONS
            # ==================================

            now = time.time()

            if not alert:
                last_alert = 0
                last_attempt = 0

            if (
                alert
                and (
                    not was_alert
                    or now - last_alert >= TELEGRAM_INTERVAL
                )
                and now - last_attempt >= 30
            ):

                last_attempt = now

                message = (
                    "⚠️ MINE WORKER PROTOTYPE WARNING\n\n"
                    f"MQ2 ADC: {mq2}\n"
                    f"MQ135 ADC: {mq135}\n"
                    f"Acceleration: {acceleration:.2f} g\n"
                    f"Impact: {impact}\n"
                    f"MPU6050: {mpu_ok}\n"
                    f"Gas Ready: {gas_ready}\n"
                    f"Sensor Status: {sensor_status}\n"
                    f"ML Prediction: {prediction}\n"
                    f"Model Confidence: {confidence}\n"
                )

                if send_telegram(message):

                    last_alert = time.time()

            was_alert = alert

        except Exception as e:

            with lock:

                state["status"] = "Connection or data error"

            print(
                "[ERROR]",
                type(e).__name__
            )

            if isinstance(e, KeyError):
                print("Missing Firebase field:", e)

        time.sleep(3)

# ==========================================
# FLASK ROUTES
# ==========================================

@app.route("/")
def index():

    return render_template("index.html")


@app.route("/api/readings")
def readings():

    with lock:

        return jsonify(state)


@app.route("/api/status")
def status():

    with lock:

        return jsonify({
            "status": state["status"],
            "sensor_status": state["sensor_status"],
            "latest": state["latest"]
        })


@app.route("/download")
def download():

    if log.exists():

        return send_file(
            log,
            as_attachment=True
        )

    return "No readings yet", 404

# ==========================================
# START APPLICATION
# ==========================================

if __name__ == "__main__":

    print("=" * 45)
    print("MINE WORKER SAFETY MONITORING")
    print("Firebase + ML + Telegram")
    print("=" * 45)

    threading.Thread(
        target=worker,
        daemon=True
    ).start()

    app.run(
        host="127.0.0.1",
        port=5000,
        debug=False
    )
