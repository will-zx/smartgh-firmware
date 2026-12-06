#include "actuator.h"
#include <esp_arduino_version.h>

// Modul XY-MOS 400W. Umumnya aktif-HIGH (HIGH = ON); kalau modul Anda
// aktif-LOW, cukup set MOSFET_INVERTED 1 di config.h.
#if ESP_ARDUINO_VERSION_MAJOR < 3
static const int BLOWER_CH = 0;
#endif

static uint32_t lastActuatorSwitchMs = 0;
static bool actuatorSwitchSeen = false;

void noteActuatorSwitch() {
    lastActuatorSwitchMs = millis();
    actuatorSwitchSeen = true;
}

void waitForActuatorSettle() {
    if (!actuatorSwitchSeen) return;
    uint32_t elapsed = millis() - lastActuatorSwitchMs;
    if (elapsed < ACTUATOR_SETTLE_MS) delay(ACTUATOR_SETTLE_MS - elapsed);
}

void setActuators(bool mist, bool blower, float blowerLevel) {
    static bool previousMist = false, previousBlower = false;
    if (mist != previousMist || blower != previousBlower) noteActuatorSwitch();
    previousMist = mist;
    previousBlower = blower;
    digitalWrite(MOSFET_MIST, (mist ^ MOSFET_INVERTED) ? HIGH : LOW);
    // 2 kipas 12x12cm paralel; kecepatan proporsional blowerLevel (0..1) dari fuzzy.
    // Level di bawah duty minimum kipas dibulatkan naik: tanpa ini perintah
    // 0 < level < BLOWER_MIN_DUTY menyalakan kipas yang tidak berputar.
    static bool reported = false;
    if (blower && blowerLevel > 0.0f && blowerLevel < BLOWER_MIN_DUTY) {
        if (!reported) {
            Serial.printf("[act] blower duty %.0f%% -> %.0f%% (min kipas)\n",
                          blowerLevel * 100, BLOWER_MIN_DUTY * 100);
            reported = true;
        }
        blowerLevel = BLOWER_MIN_DUTY;
    }
    uint8_t duty = blower ? (uint8_t)(blowerLevel * ((1 << BLOWER_RES) - 1)) : 0;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcWrite(BLOWER_PIN, duty);
#else
    ledcWrite(BLOWER_CH, duty);
#endif
}

void initActuators() {
    pinMode(MOSFET_MIST, OUTPUT);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcAttach(BLOWER_PIN, BLOWER_FREQ, BLOWER_RES);  // 1 kHz: spek XY-MOS 0-20 kHz
#else
    ledcSetup(BLOWER_CH, BLOWER_FREQ, BLOWER_RES);  // 1 kHz: spek XY-MOS 0-20 kHz
    ledcAttachPin(BLOWER_PIN, BLOWER_CH);
#endif

    // Semua pompa default OFF sebelum task kontrol mulai.
    const uint8_t pumps[] = {PUMP_FILL, PUMP_DOSE_A, PUMP_DOSE_B, PUMP_DIST};
    for (uint8_t pin : pumps) {
        digitalWrite(pin, MOSFET_INVERTED ? HIGH : LOW);
        pinMode(pin, OUTPUT);
    }

    setActuators(false, false, 0.0);
}
