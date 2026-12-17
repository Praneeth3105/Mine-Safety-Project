# Mine Worker Safety Monitoring — educational prototype

ESP32 sends readings to Firebase using email/password authentication. Flask signs in as the same user, reads the latest record, runs a Random Forest and sends Telegram alerts. The dashboard is local-only (no browser login); Firebase authentication protects cloud data. No GPS required.

## Firebase
Create a Firebase project, enable Authentication > Email/password, add a dedicated user, create Realtime Database, and paste firebase_rules.json into Rules and publish. Copy the database URL and Web API key from project settings. Use the same dedicated account in both configurations. Do not publish credentials. 

## ESP32
Arduino IDE: install esp32 board package and ArduinoJson 7. Select ESP32 Dev Module (classic 30-pin), select port. Copy secrets.example.h to secrets.h and fill values. Open MineSafety.ino, upload, serial 115200. MQ2 AO GPIO34, MQ135 AO GPIO35 (use voltage dividers, never apply 5V to ADC); MPU6050 SDA21 SCL22 VCC3.3V GND/AD0 GND; active buzzer GPIO25 via suitable driver if required. Common ground. Use proper sensor power supplies. The bundled GTS roots may need updating if the server certificate chain changes; do not disable TLS verification.

## Python (Windows PowerShell)
Run from the extracted MineSafety directory:
```
python -m venv venv
.\venv\Scripts\python.exe -m pip install -r requirements.txt
Copy-Item config.example.json config.json
notepad config.json
.\venv\Scripts\python.exe train.py
.\venv\Scripts\python.exe app.py
```
Open http://127.0.0.1:5000. Stop with Ctrl+C. Telegram: create bot using BotFather, send /start to bot, obtain your chat ID using getUpdates, enter token and ID in config.json. Never share token. Alerts repeat at most every five minutes during a continuous warning, subject to successful delivery. Keep Flask running. Cloud loss does not stop local buzzer; offline dashboard status is shown but offline Telegram alerts are not implemented.

## Limitations
Synthetic training data uses arbitrary ADC thresholds, not measured mining data. Confidence is model output, not a safety probability. The 3-minute startup delay is only a demo timer, not proof of gas sensor readiness; follow manufacturer burn-in, warmup and calibration requirements. MQ readings are not ppm, do not identify specific gases, and cannot establish safe air. Impact is not verified fall detection. No certified hardware, oxygen monitoring, intrinsic safety or real-world validation. Do not deploy in a mine or explosive environment. Never test with combustible gas or by striking a person. Dashboard is local-only and not production hardened. No hardware or live Firebase/Telegram tests performed.
