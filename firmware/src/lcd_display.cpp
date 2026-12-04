#include "lcd_display.h"
#include "sensor.h"    // i2cLock/i2cUnlock: akses bus LCD dari dua task
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

static LiquidCrystal_I2C lcd(LCD_ADDR, LCD_COLS, LCD_ROWS);

// Dua baris LCD 16x2, KEDUANYA digeser karena teksnya lebih panjang dari 16
// kolom: baris 0 = nilai sensor, baris 1 = status/error. controlTask cuma
// menyerahkan teksnya; geseran dikerjakan task kecil sendiri (periode kontrol
// 2 s terlalu lambat untuk marquee).
static char scrollMetrics[64] = "";
static char scrollStatus[96] = "";
static SemaphoreHandle_t textMux = nullptr;
static volatile bool scrollReset = true;   // teks berubah -> mulai dari awal

// Tulis satu baris, dipangkas + di-padding sampai LCD_COLS supaya sisa
// karakter baris sebelumnya tidak tertinggal (LCD tidak auto-clear).
// Gagal dapat bus I2C = lewati; menunggu LCD tidak boleh menahan kontrol.
static void lcdLine(uint8_t row, const char* text) {
    char buf[LCD_COLS + 1];
    snprintf(buf, sizeof(buf), "%-*.*s", LCD_COLS, LCD_COLS, text);
    if (!i2cLock(pdMS_TO_TICKS(50))) return;
    lcd.setCursor(0, row);
    lcd.print(buf);
    i2cUnlock();
}

// Angka sensor yang tidak terbaca dikirim sebagai NaN -> tampilkan "--",
// bukan angka palsu (0,00 atau nilai basi).
static void fmtVal(char* buf, size_t n, float v, int dec, const char* suffix) {
    if (isnan(v)) snprintf(buf, n, "--%s", suffix);
    else snprintf(buf, n, "%.*f%s", dec, v, suffix);
}

void initLcd() {
    if (!textMux) textMux = xSemaphoreCreateMutex();
    Wire.begin(I2C_SDA, I2C_SCL);
    lcd.begin(LCD_COLS, LCD_ROWS);
    lcd.backlight();
    lcdLine(0, "Smart Watering");
    lcdLine(1, "Starting...");
}

// Baris 0 milik task scroll. Isinya semua nilai sensor digabung satu baris;
// kalau lebih dari 16 kolom, sisanya muncul lewat geseran.
void updateLcd(float temp, float humidity, float soilMoisture, float vpd,
               float etc) {
    char tStr[12], hStr[12], sStr[12], vStr[12], eStr[12];
    fmtVal(tStr, sizeof(tStr), temp, 1, "C");
    fmtVal(hStr, sizeof(hStr), humidity, 0, "%");
    fmtVal(sStr, sizeof(sStr), soilMoisture, 0, "%");
    fmtVal(vStr, sizeof(vStr), vpd, 2, "");
    fmtVal(eStr, sizeof(eStr), etc, 1, "mm");

    char line0[64];
    // Contoh tampilan: "T:28.4C H:65% S:45% VPD:1.23 ETc:1.2mm"
    snprintf(line0, sizeof(line0), "T:%s H:%s S:%s VPD:%s ETc:%s",
             tStr, hStr, sStr, vStr, eStr);

    if (!textMux) return;
    xSemaphoreTake(textMux, portMAX_DELAY);
    if (strcmp(scrollMetrics, line0) != 0) {
        snprintf(scrollMetrics, sizeof(scrollMetrics), "%s", line0);
        scrollReset = true;
    }
    xSemaphoreGive(textMux);
}

void lcdScrollSetStatus(const char* status) {
    if (!status || !textMux) return;
    xSemaphoreTake(textMux, portMAX_DELAY);
    if (strcmp(scrollStatus, status) != 0) {
        snprintf(scrollStatus, sizeof(scrollStatus), "%s", status);
        scrollReset = true;
    }
    xSemaphoreGive(textMux);
}

// Satu baris marquee: tulis teks statis kalau muat, geser satu karakter per
// LCD_SCROLL_MS dengan jeda tahan di awal/akhir supaya ujung teks (penanda
// error) sempat terbaca. Mengembalikan isi jendela yang harus ditulis.
static void scrollStep(const char* text, int& off, bool& hold, int& holdTicks,
                       char* win, size_t winSize) {
    int len = (int)strlen(text);
    if (off > 0 && off > len - LCD_COLS) off = 0;   // teks memendek
    if (len <= LCD_COLS) {
        snprintf(win, winSize, "%-*.*s", LCD_COLS, LCD_COLS, text);
        off = 0;
        hold = true;
        holdTicks = 0;
        return;
    }
    snprintf(win, winSize, "%-*.*s", LCD_COLS, off + LCD_COLS, text + off);
    if (hold) {
        if (++holdTicks * LCD_SCROLL_MS >= LCD_SCROLL_HOLD_MS) {
            hold = false;
            holdTicks = 0;
        }
    } else if (off >= len - LCD_COLS) {
        // Jendela terakhir ditahan dulu sebelum kembali ke awal.
        if (++holdTicks * LCD_SCROLL_MS >= LCD_SCROLL_HOLD_MS) {
            off = 0;
            hold = true;
            holdTicks = 0;
        }
    } else {
        off++;
    }
}

// Task marquee dua baris. Sengaja TIDAK subscribe Task WDT: kalau macet,
// hanya LCD yang berhenti, kontrol/aktuator tidak ikut.
static void lcdScrollTask(void* arg) {
    char metrics[64], status[96];
    char winM[LCD_COLS + 1], winS[LCD_COLS + 1];
    char shownM[LCD_COLS + 1] = "";   // isi yang sudah benar-benar ditulis
    char shownS[LCD_COLS + 1] = "";
    int  offM = 0, offS = 0;
    bool holdM = true, holdS = true;
    int  holdTicksM = 0, holdTicksS = 0;
    TickType_t lastWake = xTaskGetTickCount();

    for (;;) {
        xSemaphoreTake(textMux, portMAX_DELAY);
        snprintf(metrics, sizeof(metrics), "%s", scrollMetrics);
        snprintf(status, sizeof(status), "%s", scrollStatus);
        bool reset = scrollReset;
        scrollReset = false;
        xSemaphoreGive(textMux);

        if (reset) {
            offM = offS = 0;
            holdM = holdS = true;
            holdTicksM = holdTicksS = 0;
        }
        scrollStep(metrics, offM, holdM, holdTicksM, winM, sizeof(winM));
        scrollStep(status,  offS, holdS, holdTicksS, winS, sizeof(winS));

        // Tulis hanya kalau isinya berubah. "shown" ditandai hanya kalau tulis
        // sukses, supaya lock yang gagal dicoba lagi di tick berikutnya.
        bool needM = strcmp(winM, shownM) != 0;
        bool needS = strcmp(winS, shownS) != 0;
        if ((needM || needS) && i2cLock(pdMS_TO_TICKS(50))) {
            if (needM) {
                lcd.setCursor(0, 0);
                lcd.print(winM);
                snprintf(shownM, sizeof(shownM), "%s", winM);
            }
            if (needS) {
                lcd.setCursor(0, 1);
                lcd.print(winS);
                snprintf(shownS, sizeof(shownS), "%s", winS);
            }
            i2cUnlock();
        }
        vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(LCD_SCROLL_MS));
    }
}

void lcdScrollStart() {
    if (!textMux) textMux = xSemaphoreCreateMutex();
    xTaskCreatePinnedToCore(lcdScrollTask, "lcd", LCD_SCROLL_STACK, nullptr,
                            LCD_SCROLL_PRIO, nullptr, 0);
}
