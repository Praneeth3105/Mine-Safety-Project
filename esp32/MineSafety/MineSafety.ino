
/*
====================================================
       MINE WORKER SAFETY MONITORING SYSTEM
====================================================

ESP32 + MQ2 + MQ135 + MPU6050 + Buzzer
Firebase Authentication
Firebase Realtime Database
Machine Learning Dashboard
Telegram Notifications through Python

====================================================
*/

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <math.h>
#include <time.h>

#include "secrets.h"
#include "firebase_certs.h"

// ==========================================
// PIN CONFIGURATION
// ==========================================

#define MQ2_PIN       34
#define MQ135_PIN     35
#define BUZZER_PIN    25

#define SDA_PIN       21
#define SCL_PIN       22

#define MPU_ADDR      0x68

// ==========================================
// BUZZER CONFIGURATION
// ==========================================

// false = Active HIGH buzzer
// true  = Active LOW buzzer module

const bool BUZZER_ACTIVE_LOW = false;

// ==========================================
// SENSOR THRESHOLDS
// ==========================================

const int MQ2_THRESHOLD = 2000;
const int MQ135_THRESHOLD = 2000;

const float IMPACT_THRESHOLD = 2.5f;

// Three-minute demonstration warm-up

const unsigned long GAS_WARMUP_TIME = 180000UL;

// Impact warning hold time: 15 seconds

const unsigned long IMPACT_HOLD_TIME = 15000UL;

// ==========================================
// SENSOR DATA STRUCTURE
// ==========================================

struct Reading
{
    int mq2;
    int mq135;

    float acceleration;

    bool impact;
    bool mpu_ok;
    bool gas_ready;
};

// ==========================================
// GLOBAL VARIABLES
// ==========================================

QueueHandle_t readings;

String token;
String uid;

unsigned long authAt = 0;
unsigned long impactAt = 0;
unsigned long startupAt = 0;

bool impacted = false;

bool gasWarmupCompleted = false;

float ax = 0;
float ay = 0;
float az = 0;

// ==========================================
// BUZZER OUTPUT
// ==========================================

void setBuzzer(bool on)
{
    if (BUZZER_ACTIVE_LOW)
    {
        digitalWrite(
            BUZZER_PIN,
            on ? LOW : HIGH
        );
    }
    else
    {
        digitalWrite(
            BUZZER_PIN,
            on ? HIGH : LOW
        );
    }
}

// ==========================================
// MPU6050 REGISTER WRITE
// ==========================================

bool writeReg(byte reg, byte val)
{
    Wire.beginTransmission(MPU_ADDR);

    Wire.write(reg);
    Wire.write(val);

    return Wire.endTransmission() == 0;
}

// ==========================================
// MPU6050 INITIALIZATION
// ==========================================

bool initializeMPU()
{
    // Wake up MPU6050

    if (!writeReg(0x6B, 0x00))
        return false;

    // Accelerometer range: +/-8g

    if (!writeReg(0x1C, 0x10))
        return false;

    // Low-pass filter

    if (!writeReg(0x1A, 0x03))
        return false;

    return true;
}

// ==========================================
// MPU6050 ACCELERATION READING
// ==========================================

bool readMotion(float &acceleration)
{
    Wire.beginTransmission(MPU_ADDR);

    Wire.write(0x3B);

    if (Wire.endTransmission(false) != 0)
    {
        return false;
    }

    if (
        Wire.requestFrom(
            (uint8_t)MPU_ADDR,
            (uint8_t)6
        ) != 6
    )
    {
        return false;
    }

    int16_t values[3];

    for (int i = 0; i < 3; i++)
    {
        int highByte = Wire.read();
        int lowByte = Wire.read();

        values[i] = (int16_t)(
            (highByte << 8) | lowByte
        );
    }

    // +/-8g sensitivity = 4096 LSB/g

    ax = values[0] / 4096.0f;
    ay = values[1] / 4096.0f;
    az = values[2] / 4096.0f;

    acceleration = sqrtf(
        ax * ax +
        ay * ay +
        az * az
    );

    return true;
}

// ==========================================
// FIREBASE AUTHENTICATION
// ==========================================

bool login()
{
    WiFiClientSecure client;

    client.setCACert(ROOT_CA);

    HTTPClient http;

    http.setTimeout(8000);

    String url =
        String(
            "https://identitytoolkit.googleapis.com/"
            "v1/accounts:signInWithPassword?key="
        ) + API_KEY;

    if (!http.begin(client, url))
    {
        return false;
    }

    http.addHeader(
        "Content-Type",
        "application/json"
    );

    JsonDocument request;

    request["email"] = AUTH_EMAIL;
    request["password"] = AUTH_PASSWORD;
    request["returnSecureToken"] = true;

    String body;

    serializeJson(request, body);

    int code = http.POST(body);

    bool success = false;

    if (code == 200)
    {
        JsonDocument response;

        if (
            !deserializeJson(
                response,
                http.getString()
            )
        )
        {
            token =
                response["idToken"].as<String>();

            uid =
                response["localId"].as<String>();

            authAt = millis();

            success =
                token.length() > 0 &&
                uid.length() > 0;
        }
    }

    http.end();

    if (success)
    {
        Serial.println(
            "[FIREBASE] Authentication successful"
        );
    }
    else
    {
        Serial.printf(
            "[FIREBASE] Authentication failed: %d\n",
            code
        );
    }

    return success;
}

// ==========================================
// FIREBASE CLOUD TASK
// ==========================================

void cloud(void *parameter)
{
    for (;;)
    {
        if (
            WiFi.status() == WL_CONNECTED &&
            time(nullptr) > 1700000000
        )
        {
            // Refresh authentication

            if (
                token.isEmpty() ||
                millis() - authAt > 3000000UL
            )
            {
                if (!login())
                {
                    vTaskDelay(
                        pdMS_TO_TICKS(5000)
                    );

                    continue;
                }
            }

            Reading r;

            if (
                xQueuePeek(
                    readings,
                    &r,
                    0
                ) == pdTRUE
            )
            {
                WiFiClientSecure client;

                client.setCACert(ROOT_CA);

                HTTPClient http;

                http.setTimeout(8000);

                String databaseURL = String(DB_URL);

                if (databaseURL.endsWith("/"))
                {
                    databaseURL.remove(
                        databaseURL.length() - 1
                    );
                }

                String url =
                    databaseURL +
                    "/workers/" +
                    uid +
                    "/latest.json?auth=" +
                    token;

                if (http.begin(client, url))
                {
                    http.addHeader(
                        "Content-Type",
                        "application/json"
                    );

                    JsonDocument j;

                    j["mq2"] = r.mq2;

                    j["mq135"] = r.mq135;

                    j["acceleration"] =
                        r.acceleration;

                    j["impact"] = r.impact;

                    j["mpu_ok"] = r.mpu_ok;

                    j["gas_ready"] = r.gas_ready;

                    j["timestamp"][".sv"] =
                        "timestamp";

                    String body;

                    serializeJson(j, body);

                    int code = http.PUT(body);

                    Serial.printf(
                        "Firebase HTTP: %d\n",
                        code
                    );

                    if (
                        code == 401 ||
                        code == 403
                    )
                    {
                        token = "";
                    }

                    http.end();
                }
            }
        }

        vTaskDelay(
            pdMS_TO_TICKS(2000)
        );
    }
}

// ==========================================
// SETUP
// ==========================================

void setup()
{
    Serial.begin(115200);

    startupAt = millis();

    pinMode(MQ2_PIN, INPUT);
    pinMode(MQ135_PIN, INPUT);

    pinMode(BUZZER_PIN, OUTPUT);

    // Initially switch buzzer OFF

    setBuzzer(false);

    analogReadResolution(12);

    // Initialize I2C

    Wire.begin(SDA_PIN, SCL_PIN);

    Wire.setClock(100000);

    delay(200);

    Serial.println();

    Serial.println(
        "========================================"
    );

    Serial.println(
        "    MINE WORKER SAFETY MONITORING"
    );

    Serial.println(
        "========================================"
    );

    if (initializeMPU())
    {
        Serial.println(
            "[OK] MPU6050 connected"
        );
    }
    else
    {
        Serial.println(
            "[ERROR] MPU6050 not connected"
        );
    }

    // Create sensor data queue

    readings = xQueueCreate(
        1,
        sizeof(Reading)
    );

    if (readings == nullptr)
    {
        Serial.println(
            "[ERROR] Queue creation failed"
        );

        setBuzzer(true);

        while (true)
        {
            delay(1000);
        }
    }

    // Wi-Fi configuration

    WiFi.mode(WIFI_STA);

    WiFi.setAutoReconnect(true);

    WiFi.begin(
        WIFI_SSID,
        WIFI_PASSWORD
    );

    Serial.println(
        "[WIFI] Connecting..."
    );

    // Network time for TLS verification

    configTime(
        0,
        0,
        "pool.ntp.org",
        "time.google.com"
    );

    // Start cloud task

    BaseType_t taskCreated = xTaskCreate(
        cloud,
        "cloud",
        16384,
        nullptr,
        1,
        nullptr
    );

    if (taskCreated != pdPASS)
    {
        Serial.println(
            "[ERROR] Cloud task creation failed"
        );
    }

    Serial.println(
        "[MQ2] Sensor initialized"
    );

    Serial.println(
        "[MQ135] Sensor initialized"
    );

    Serial.println(
        "[BUZZER] GPIO 25"
    );

    Serial.println(
        "[SYSTEM] Gas sensor warm-up started"
    );

    Serial.println(
        "[SYSTEM] Initialization completed"
    );
}

// ==========================================
// MAIN LOOP
// ==========================================

void loop()
{
    static unsigned long printed = 0;

    static unsigned long retry = 0;

    static bool configured = false;

    unsigned long now = millis();

    Reading r = {};

    // ======================================
    // READ GAS SENSORS
    // ======================================

    r.mq2 = analogRead(MQ2_PIN);

    r.mq135 = analogRead(MQ135_PIN);

    // ======================================
    // MPU6050 CONNECTION CHECK
    // ======================================

    if (
        !configured &&
        now - retry >= 1000UL
    )
    {
        retry = now;

        configured = initializeMPU();
    }

    r.mpu_ok =
        configured &&
        readMotion(r.acceleration);

    if (!r.mpu_ok)
    {
        configured = false;

        ax = 0;
        ay = 0;
        az = 0;
    }

    // ======================================
    // IMPACT DETECTION
    // ======================================

    if (
        r.mpu_ok &&
        r.acceleration >= IMPACT_THRESHOLD
    )
    {
        impactAt = now;

        impacted = true;
    }

    r.impact =
        impacted &&
        now - impactAt < IMPACT_HOLD_TIME;

    if (!r.impact)
    {
        impacted = false;
    }

    // ======================================
    // GAS SENSOR WARM-UP
    // ======================================

    if (
        !gasWarmupCompleted &&
        now - startupAt >= GAS_WARMUP_TIME
    )
    {
        gasWarmupCompleted = true;

        Serial.println(
            "[SYSTEM] Demonstration warm-up completed"
        );
    }

    r.gas_ready = gasWarmupCompleted;

    // ======================================
    // WARNING CONDITIONS
    // ======================================

    bool gasAlert =
        r.mq2 >= MQ2_THRESHOLD;

    bool airAlert =
        r.mq135 >= MQ135_THRESHOLD;

    bool motionAlert =
        r.impact;

    bool sensorFault =
        !r.mpu_ok;

    bool warmingUp =
        !r.gas_ready;

    bool danger =
        gasAlert ||
        airAlert ||
        motionAlert;

    bool warning =
        danger ||
        sensorFault ||
        warmingUp;

    // ======================================
    // INTELLIGENT BUZZER PATTERNS
    // ======================================

    bool buzzerOn = false;

    if (danger)
    {
        // Continuous buzzer for high sensor
        // response or sudden impact

        buzzerOn = true;
    }
    else if (sensorFault)
    {
        // 300ms beep every second

        buzzerOn =
            (now % 1000UL) < 300UL;
    }
    else if (warmingUp)
    {
        // 150ms beep every five seconds

        buzzerOn =
            (now % 5000UL) < 150UL;
    }
    else
    {
        // No active warning

        buzzerOn = false;
    }

    setBuzzer(buzzerOn);

    // ======================================
    // SEND DATA TO FIREBASE QUEUE
    // ======================================

    xQueueOverwrite(
        readings,
        &r
    );

    // ======================================
    // SERIAL MONITOR OUTPUT
    // ======================================

    if (now - printed >= 1000UL)
    {
        printed = now;

        Serial.println();

        Serial.println(
            "========================================"
        );

        Serial.println(
            "       LIVE WORKER SAFETY DATA"
        );

        Serial.println(
            "========================================"
        );

        Serial.print("MQ2 ADC        : ");
        Serial.println(r.mq2);

        Serial.print("MQ135 ADC      : ");
        Serial.println(r.mq135);

        Serial.print("Acceleration X : ");
        Serial.print(ax, 2);
        Serial.println(" g");

        Serial.print("Acceleration Y : ");
        Serial.print(ay, 2);
        Serial.println(" g");

        Serial.print("Acceleration Z : ");
        Serial.print(az, 2);
        Serial.println(" g");

        Serial.print("Total Accel    : ");
        Serial.print(r.acceleration, 2);
        Serial.println(" g");

        Serial.print("MPU6050        : ");

        Serial.println(
            r.mpu_ok
                ? "CONNECTED"
                : "NOT CONNECTED"
        );

        Serial.print("Impact         : ");

        Serial.println(
            r.impact
                ? "DETECTED"
                : "NOT DETECTED"
        );

        Serial.print("Gas Ready      : ");

        Serial.println(
            r.gas_ready
                ? "YES"
                : "WARMING UP"
        );

        // Remaining warm-up time

        if (!r.gas_ready)
        {
            unsigned long elapsed =
                now - startupAt;

            unsigned long remaining =
                elapsed < GAS_WARMUP_TIME
                    ? GAS_WARMUP_TIME - elapsed
                    : 0;

            Serial.print("Warm-up left   : ");

            Serial.print(
                (remaining + 999UL) / 1000UL
            );

            Serial.println(" seconds");
        }

        Serial.print("WiFi           : ");

        Serial.println(
            WiFi.status() == WL_CONNECTED
                ? "CONNECTED"
                : "DISCONNECTED"
        );

        Serial.print("Warning        : ");

        Serial.println(
            warning
                ? "ACTIVE"
                : "NO ACTIVE WARNING"
        );

        Serial.print("Buzzer         : ");

        Serial.println(
            buzzerOn
                ? "ON"
                : "OFF"
        );

        Serial.print("Warning Reason : ");

        if (gasAlert)
        {
            Serial.print(
                "HIGH MQ2 RESPONSE | "
            );
        }

        if (airAlert)
        {
            Serial.print(
                "HIGH MQ135 RESPONSE | "
            );
        }

        if (motionAlert)
        {
            Serial.print(
                "IMPACT DETECTED | "
            );
        }

        if (sensorFault)
        {
            Serial.print(
                "MPU6050 FAULT | "
            );
        }

        if (warmingUp)
        {
            Serial.print(
                "SENSOR WARM-UP | "
            );
        }

        if (!warning)
        {
            Serial.print(
                "NONE"
            );
        }

        Serial.println();

        if (
            r.mq2 == 4095 ||
            r.mq135 == 4095
        )
        {
            Serial.println(
                "[ADC] Saturation detected. "
                "Check sensor output voltage."
            );
        }

        Serial.println(
            "========================================"
        );
    }

    delay(20);
}
