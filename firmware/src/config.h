#ifndef CONFIG_H
#define CONFIG_H

#include "secrets.h"

// WiFi timeout (ms) + jeda percobaan reconnect berikutnya
#define WIFI_TIMEOUT    15000
#define WIFI_RETRY_MS   10000

// Fallback WiFi; isi WIFI_FALLBACK_PASSWORD di secrets.h jika jaringan memakai sandi.
#ifndef WIFI_FALLBACK_SSID
#define WIFI_FALLBACK_SSID "jon"
#endif
#ifndef WIFI_FALLBACK_PASSWORD
#define WIFI_FALLBACK_PASSWORD ""
#endif

// WPA2-Enterprise UNNES-ID (PEAP/MSCHAPv2) DINONAKTIFKAN: device memakai
// hotspot "jon" (WPA2-PSK). Kode enterprise tetap ada di connectWiFi(), cukup
// set 1 di sini untuk kembali memakai WIFI_SSID/WIFI_USERNAME/WIFI_IDENTITY.
#define WIFI_ENTERPRISE_ENABLED 0

// Firebase Realtime Database (Spark gratis, tanpa kartu kredit).
// DEVICE_ID & kredensial akun perangkat ada di secrets.h (satu per unit).
#define FIREBASE_DB_URL       "https://smart-greenhouse-e214c-default-rtdb.asia-southeast1.firebasedatabase.app"
#define LOGS_PATH             "/zones/" DEVICE_ID "/sensor_logs"
#define DB_PUSH_MS            20000
#define DB_POLL_MS            5000

// ID token Firebase berlaku 1 jam; re-login lebih awal agar tidak expired
// di tengah push. 55 menit = 5 menit margin.
#define TOKEN_REFRESH_MS      3300000

// Sensor suhu/kelembapan DHT22 pada GPIO digital yang mendukung output.
// Pasang pull-up eksternal DATA ke 3,3 V bila modul belum memilikinya.
#define DHT_PIN         4
#define DHT_STALE_GRACE_MS  8000UL
#define ACTUATOR_SETTLE_MS  300UL

// Tiga probe soil (kapasitif) supaya satu zona terwakili beberapa titik tanam.
// WAJIB di ADC1: selama WiFi aktif, ADC2 (GPIO 0,2,4,12-15,25-27) tidak bisa
// dipakai. Pemakaian ADC1 sekarang: 34/33/39 = soil, 32 = PUMP_DIST (digital).
// GPIO 35 dan 36 bebas. 34/39 input-only tanpa pull-up - aman untuk keluaran
// analog modul ini.
#define SOIL_COUNT      3
#define SOIL_PINS       {34, 33, 39}

// I2C bus LCD 16x2 (backpack PCF8574 0x27; 0x3F = cadangan).
// Hanya dua baris, jadi SEMUA teks (nilai sensor & status) digeser bergantian
// oleh lcdScrollTask; tidak ada baris statis.
#define I2C_SDA         21
#define I2C_SCL         22
#define LCD_ADDR        0x27
#define LCD_COLS        16
#define LCD_ROWS        2

// Aktuator via modul XY-MOS 400W (umumnya AKTIF-HIGH: HIGH = ON).
// Kalau modul Anda aktif-LOW, set MOSFET_INVERTED 1 (di setActuators).
// Blower: 2 kipas 12x12cm DIPARALEL pada satu output PWM (LEDC).
#define MOSFET_MIST     26
#define BLOWER_PIN      25
#define BLOWER_FREQ     1000   // XY-MOS: spesifikasi PWM 0-20 kHz (25 kHz mati <100%); 1 kHz teruji
#define BLOWER_RES      8
// Duty minimum blower yang benar-benar memutar kipas (hw_test Okt 2026: start
// ~20 %, stop ~13 %). Level fuzzy di bawah ini dibulatkan naik ke nilai ini
// supaya perintah 0 < level < min tidak memerintahkan kipas yang diam.
#define BLOWER_MIN_DUTY 0.20f
#define MOSFET_INVERTED 0

// Empat pompa fertigasi. GPIO27/13/14 tidak dipakai pin map firmware ini;
// verifikasi terhadap wiring fisik sebelum driver dipasang. Pompa via MOSFET.
#define PUMP_FILL           27   // tandon air -> tandon pencampuran
#define PUMP_DOSE_A         13   // stok pupuk A -> tandon pencampuran
#define PUMP_DOSE_B         14   // stok pupuk B -> tandon pencampuran
#define PUMP_DIST           32   // tandon pencampuran -> tanaman

// Nilai debit ukur terbaru dari pengguna (belum verifikasi ulang pada alat).
#define FILL_FLOW_RATE       125.36f // L/hour
#define DOSE_A_FLOW_RATE      15.79f // L/hour
#define DOSE_B_FLOW_RATE      15.79f // L/hour
#define DIST_FLOW_RATE       125.36f // L/hour
#define FILL_FLOW_CORRECTION  1.0f
#define DOSE_A_FLOW_CORRECTION 1.0f
#define DOSE_B_FLOW_CORRECTION 1.0f
#define DIST_FLOW_CORRECTION  1.0f
#define L_HOUR_TO_ML_SECOND  (1000.0f / 3600.0f)
#define FILL_FLOW_ML_S       (FILL_FLOW_RATE * L_HOUR_TO_ML_SECOND * FILL_FLOW_CORRECTION)
#define DOSE_A_FLOW_ML_S     (DOSE_A_FLOW_RATE * L_HOUR_TO_ML_SECOND * DOSE_A_FLOW_CORRECTION)
#define DOSE_B_FLOW_ML_S     (DOSE_B_FLOW_RATE * L_HOUR_TO_ML_SECOND * DOSE_B_FLOW_CORRECTION)
#define DIST_FLOW_ML_S       (DIST_FLOW_RATE * L_HOUR_TO_ML_SECOND * DIST_FLOW_CORRECTION)

// Resep Hydro J sesuai instruksi produk (jangan dipakai untuk merek/formulasi lain).
#define DOSE_SEMAI_A_ML_PER_L      3.0f
#define DOSE_SEMAI_B_ML_PER_L      3.0f
#define DOSE_VEGETATIF_A_ML_PER_L  5.0f
#define DOSE_VEGETATIF_B_ML_PER_L  5.0f
#define DOSE_GENERATIF_A_ML_PER_L  7.0f
#define DOSE_GENERATIF_B_ML_PER_L  7.0f
#define FERTILIZER_DOSE_ENABLED 1 // Hydro J A/B aktif; verifikasi produk & stok sebelum dipakai
#define IRRIG_SETTLE_MS      30000UL
#define IRRIG_PHASE_TIMEOUT_MS 600000UL // 10 menit; 18 L pada rate nominal ≈517 s
#define IRRIG_MAX_CYCLE_ML   18000.0f
#define IRRIG_MAX_DOSE_ML    500.0f
#define MIX_TANK_CAPACITY_ML 18000.0f
#define STOCK_A_CAPACITY_ML  6216.0f
#define STOCK_B_CAPACITY_ML  6216.0f
#define IRRIG_CONTROL_TICK_MS 20UL
static_assert(PUMP_FILL != PUMP_DOSE_A && PUMP_FILL != PUMP_DOSE_B &&
              PUMP_FILL != PUMP_DIST && PUMP_DOSE_A != PUMP_DOSE_B &&
              PUMP_DOSE_A != PUMP_DIST && PUMP_DOSE_B != PUMP_DIST,
              "Fertigation pump GPIO assignments must be unique");
static_assert(FILL_FLOW_ML_S > 0 && DOSE_A_FLOW_ML_S > 0 &&
              DOSE_B_FLOW_ML_S > 0 && DIST_FLOW_ML_S > 0,
              "All configured pump flow rates must be positive");
static_assert(PUMP_FILL != MOSFET_MIST && PUMP_FILL != BLOWER_PIN &&
              PUMP_DOSE_A != MOSFET_MIST && PUMP_DOSE_A != BLOWER_PIN &&
              PUMP_DOSE_B != MOSFET_MIST && PUMP_DOSE_B != BLOWER_PIN &&
              PUMP_DIST != MOSFET_MIST && PUMP_DIST != BLOWER_PIN &&
              PUMP_FILL != I2C_SDA && PUMP_FILL != I2C_SCL &&
              PUMP_DOSE_A != I2C_SDA && PUMP_DOSE_A != I2C_SCL &&
              PUMP_DOSE_B != I2C_SDA && PUMP_DOSE_B != I2C_SCL &&
              PUMP_DIST != I2C_SDA && PUMP_DIST != I2C_SCL,
              "Pump GPIO conflicts with another configured actuator or I2C");
static_assert(PUMP_FILL != 34 && PUMP_FILL != 33 && PUMP_FILL != 39 &&
              PUMP_DOSE_A != 34 && PUMP_DOSE_A != 33 && PUMP_DOSE_A != 39 &&
              PUMP_DOSE_B != 34 && PUMP_DOSE_B != 33 && PUMP_DOSE_B != 39 &&
              PUMP_DIST != 34 && PUMP_DIST != 33 && PUMP_DIST != 39 &&
              PUMP_FILL != 5 && PUMP_FILL != 18 && PUMP_FILL != 19 && PUMP_FILL != 23 &&
              PUMP_DOSE_A != 5 && PUMP_DOSE_A != 18 && PUMP_DOSE_A != 19 && PUMP_DOSE_A != 23 &&
              PUMP_DOSE_B != 5 && PUMP_DOSE_B != 18 && PUMP_DOSE_B != 19 && PUMP_DOSE_B != 23 &&
              PUMP_DIST != 5 && PUMP_DIST != 18 && PUMP_DIST != 19 && PUMP_DIST != 23,
              "Pump GPIO conflicts with configured soil ADC or SD SPI");
// Luas wetted zona: 10 polybag 30x30 cm, 2 baris -> 900 cm2 per tanaman
// (asumsi: permukaan atas polibag = area wetted), total 9000 cm2.
// Cara ukur ulang: hitung luas dasar tiap polybag (pi * d^2 / 4 dengan d =
// diameter polybag) x jumlah polybag.
#define IRRIG_AREA_CM2       9000.0f
// Jumlah siklus irigasi per hari. Dosis per siklus = anggaran harian / nilai
// ini, jeda minimum antar siklus = 24 jam / nilai ini.
// Cara tetapkan: dari kebutuhan harian (ETc x area) dan debit pompa -> bagi
// jadi beberapa dosis kecil supaya tidak ada siram besar sekaligus.
#define IRRIG_CYCLES_PER_DAY 2
// Gate keputusan fuzzy: 0 menahan otomatis. Manual tetap melalui pemeriksaan
// dosis, waktu, kapasitas tangki, dan batas volume yang sama.
#define IRRIG_AUTO_ENABLED   1
// Efisiensi aplikasi belum diukur; 1.0 adalah nilai awal net=gross, dapat
// diubah setelah uji lapangan. Gross volume = net ETc / efficiency.

// MicroSD (SPI, pin default VSPI ESP32: SCK 18, MISO 19, MOSI 23, CS 5).
// Backup lokal: seluruh log + antrian saat push Firebase gagal.
#define SD_CS           5
#define SD_BACKLOG_MAX  100
#define SD_BACKLOG_FLUSH_PER_CALL 20
// Tulis ulang seluruh file backlog setiap flush wears kartu SD.
// Push tiap 20s, jadi flush cukup 1x per 5 menit.
#define SD_FLUSH_MS     300000
#define SD_LOG_FLUSH_EVERY  30

// DHT22 perlu jeda minimal 2 s antarbacaan; periode controlTask dipertahankan.
#define LCD_INTERVAL    1000

// Dua baris LCD (16 kolom) di-scroll karena teks nilai sensor & status lebih
// panjang dari lebar layar. controlTask cuma refresh tiap 2 s (terlalu lambat
// untuk marquee) sehingga geseran dikerjakan task kecil sendiri.
// 350 ms/karakter = ~7 s per putaran 20 kolom; ukur dengan mata di jarak baca
// ~1 m: kalau terasa cepat naikkan, kalau lambat turunkan.
#define LCD_SCROLL_MS       350
// Jeda di awal dan akhir teks supaya sempat terbaca sebelum mulai bergeser.
#define LCD_SCROLL_HOLD_MS  1500
// Prioritas di bawah netTask (2) dan controlTask (3): scroll tidak boleh
// menyalip kontrol aktuator. Core 0 (tempat netTask) supaya core 1 tetap
// khusus kontrol.
#define LCD_SCROLL_PRIO     1
#define LCD_SCROLL_STACK    3072   // Wire + LiquidCrystal_I2C + snprintf

// PSU cadangan: hardware-only — ESP32 + aktuator bisa ditenagai powerbank/PSU
// kedua saat listrik mati. Tidak ada kode khusus; dokumentasi di Laporan.

// ==== Blaney-Criddle: kebutuhan air ====
// Sumber: FAO Irrigation and Drainage Paper 24, "Crop Water Requirements",
// bab 1.1 (hal. 3), persamaan ETo = c * [ p * (0.46T + 8) ], dan Table 1
// "Mean Daily Percentage (p) of Annual Daytime Hours for Different Latitudes"
// (hal. 6). Berkas: 02/FAO Crop Water Requirement.pdf.
//
// Cara pakai p DIVALIDASI dari contoh terbuka Kairo pada halaman yang sama:
// lintang 30 derajat Utara bulan Juli, T = 28.5 C -> p = 0.31 -> p(0.46T+8)
// = 6.5 mm/hari. Artinya p dipakai LANGSUNG sebagai pecahan tabel (0.31),
// BUKAN sebagai persen (31) dan BUKAN sebagai hasil tafsir rumus (N/24).
//
// Nilai p tabel FAO-24 berada di kisaran 0.23-0.41 untuk lintang 0-60, dan
// mendekati 0.27 pada lintang rendah. Angka 0.48 yang dipakai sebelumnya
// berasal dari tafsir rumus (N/24) di atas, bukan dari tabel -> ETo melebih
// sekitar 65 persen, dan karena ETc langsung menentukan dosis pompa,
// kelebihan itu ikut terkirim ke tanaman.
//
// Faktor penyesuaian c (bergantung pada RHmin, n/N, dan angin siang) TIDAK
// dipakai di sini (c = 1). FAO-24 meminta metode ini dipakai dengan skeptis
// pada daerah khatulistiwa yang suhunya nyaris konstan, dan Penman-Monteith
// (FAO-56) tetap metode standar. Hasil di sini karena itu dilabeli
// pendekatan, bukan ETo standar.
//
// p per bulan untuk lintang Semarang (6 derajat 58 LS, dibulatkan 7 LS).
// Tabel FAO-24 hanya memuat lintang 0, 5, 10, ... sehingga nilai berikut
// DIHASILKAN DENGAN INTERPOLASI LINIER antara baris 5 dan 10, memakai
// ketentuan catatan kaki tabel: "Southern latitudes: apply 6 month
// difference" (bulan Selatan memakai kolom Utara yang digeser 6 bulan).
// Baris mentah 5 LS dan 10 LS hanya berselisih 0.01, jadi galat
// interpolasinya kecil.
// Nilai hasil interpolasi Table 4 FAO training manual (lihat FERTIGATION.md),
// bukan bacaan langsung pada lintang 7 derajat.
static const float SUN_P_MONTH[12] = {
    0.284f, // Januari
    0.280f, // Februari
    0.280f, // Maret
    0.270f, // April
    0.266f, // Mei
    0.266f, // Juni
    0.266f, // Juli
    0.270f, // Agustus
    0.270f, // September
    0.280f, // Oktober
    0.280f, // November
    0.284f  // Desember
};
// Konstanta rumus Blaney-Criddle: ETo = p * (BC_T_COEF * Tmean + BC_T_CONST).
#define BC_T_COEF        0.46f
#define BC_T_CONST       8.0f
// Tmean = rerata periode 24 jam (ember 1 menit); baru sah setelah jendela
// 24 jam penuh. Blaney-Criddle daily approximation harus memakai rerata harian.
// FAO-56 menetapkan
// Penman-Monteith sebagai metode standar; Blaney-Criddle (FAO-24) dikalibrasi
// untuk periode panjang, jadi hasil di sini PENDEKATAN PRAKTIS (bukan ETo
// standar) dan harus diberi label begitu di log maupun telemetri.
#define BC_TMEAN_BUCKET_MS   60000UL   // 1 menit per ember
#define BC_TMEAN_BUCKETS     1440     // 24 jam x 1 menit
// Sebelum jendela 24 jam terisi, ETc memakai suhu EMA terakhir yang valid
// sebagai Tmean sementara. Fallback hanya dipakai selama sampel masih segar;
// setelah itu dosis kembali 0 dan alasan tahan dilaporkan.
#define TMEAN_FALLBACK_MAX_AGE_MS 300000UL // 5 menit
// Batas atas ETo (mm/hari) supaya nilai ekstrem tidak dipakai.
#define MAX_ET0        12.0
#define IRRIG_EFFICIENCY 1.0f // tidak ada data efisiensi lapangan; kalibrasikan bila diketahui

// Kc per fase pertumbuhan. Sumber: Tabel 2.1 proposal ("Nilai koefisien
// tanaman (Kc) pada tanaman cabai merah", data Supriadi et al. [10]):
// Awal 0,40 | Vegetatif 0,75 | Pembungaan 1,10 | Pemuliaan buah 1,00 | Panen 0,90
// Default = fase "Vegetatif" -> perilaku lama (Kc 0,75) tetap berlaku.
#define KC_AWAL           0.40f
#define KC_VEGETATIF      0.75f
#define KC_PEMBUNGAAN     1.10f
#define KC_PEMULIAAN_BUAH 1.00f
#define KC_PANEN          0.90f
#define KC_DEFAULT        KC_VEGETATIF

// Soil Moisture Calibration (modul KAPASITIF, inverted ADC: kering=tinggi, basah=rendah).
// Urutan array = urutan SOIL_PINS: {34, 33, 39}.
// Kalibrasi PER PROBE: dua modul model sama bisa beda ratusan count, jadi satu
// angka untuk semuanya membuat persentase salah. Cara ukur (~10 menit):
//   1) probe di udara kering, tunggu ~3 menit, baca "raw" pada baris Soil:n
//   2) probe terendam penuh di air, baca lagi
//   3) isi SOIL_DRY_CAL = bacaan kering, SOIL_WET_CAL = bacaan basah
//      (kering selalu > basah karena ADC terbalik; kalau tidak, kabel tertukar)
// Angka di bawah = hasil ukur per probe (bukan asumsi): kering 2509/3231/3255,
// basah 913/1012/1050. Tanpa probe terpasang pin mengambang: probe 1/3 terbaca
// 0, probe 2 (GPIO33) melompat ratusan count (pernah ~320-340) - semuanya di
// luar jendela, jadi ditolak. Ukur ulang hanya kalau probe benar-benar diganti.
#define SOIL_DRY_CAL    {2509, 3231, 3255}
#define SOIL_WET_CAL    {913, 1012, 1050}
// Toleransi raw ADC di luar titik kalibrasi. Probe dicabut -> ADC mengambang
// (0 atau 4095, atau nilai acak di tengah) -> di luar rentang ini -> ditandai
// tidak valid (bukan 100 % basah / 0 % kering palsu).
// 300 = nilai asli. Jendela 150 berisiko menolak probe sah saat media lebih
// kering dari hari kalibrasi (dry+150 masih jauh di bawah ADC maks 4095).
// Penjaga probe palsu yang sebenarnya = sebaran sampel di bawah, bukan lebar
// jendela: pin mengambang di GPIO33 (~320-340) tetap di luar jendela ini.
#define SOIL_RAW_TOL 300
// Sebaran (max-min) SOIL_SAMPLES bacaan satu kanal. Pin mengambang bergetar
// puluhan-ratusan count antarsampel, sedangkan probe terpasang di tanah/media
// stabil. Ini penjaga utama "probe terpasang" palsu: kalibrasi saja tidak bisa
// membedakan pin mengambang yang kebetulan mendarat di dalam rentang.
#define SOIL_RAW_SPREAD_MAX 120
// Sampel per kanal. Sampel pertama DIBUANG (bukan dirata-rata) karena ADC
// ESP32 masih membawa sisa muatan kanal sebelumnya; kapasitif berimpedansi
// tinggi sehingga satu bacaan pertama sering meleset jauh.
#define SOIL_SAMPLES   4
// Jeda antar kanal. Kalau angka tiga probe terlihat saling "menular" (mis. probe
// 33 mengikuti nilai 34), naikkan ini; kelipatan 10 ms murah di loop 2 s.
#define SOIL_SETTLE_MS 10

// Filter EMA (Exponential Moving Average): y[n] = alpha*x[n] + (1-alpha)*y[n-1].
// alpha kecil = lebih halus tapi lebih lambat. Dipakai untuk suhu & kelembaban
// (input VPD) serta soil, agar VPD dan keputusan irigasi tidak bergetar.
// Alfa di sini PER-SAMPEL, bukan per-detik: konstanta waktunya t = dt/alfa.
// Loop controlTask 2000 ms dengan alfa 0.2 -> t = 10 s (63% perubahan dalam
// 10 s). Kalau periode loop diubah, alfa harus diskalakan ulang: alfa = dt/(t+dt).
#define EMA_ALPHA_TEMP  0.2f
#define EMA_ALPHA_HUM   0.2f
#define EMA_ALPHA_SOIL  0.2f

// Kontrol VPD berbasis setpoint fase (di-set admin dari dashboard). Setpoint
// ini KOREKSI terhadap keluaran fuzzy, bukan pengganti: fuzzy tetap menentukan
// apa yang dijalankan, setpoint hanya mendorong satu arah.
// VPD > target+BAND -> tambah/pertahankan misting (blower tetap sesuai fuzzy).
// VPD < target-BAND -> dorong blower proporsional (misting tetap sesuai fuzzy).
// Di dalam band -> fuzzy menentukan sepenuhnya.
#define VPD_BAND_KPA    0.2f
// Duty maksimum yang boleh ditambahkan setpoint ke blower. Setpoint tidak
// pernah menaikkan blower ke penuh mendadak; duty penuh hanya bila fuzzy
// juga memintanya.
#define VPD_BOOST_MAX   0.6f
// Rentang VPD target yang diterima dari dashboard (kPa). Di luar ini perintah
// ditolak di sisi device (VPD wajar hortikultura: 0,3-2,5 kPa).
#define VPD_TARGET_MIN  0.3f
#define VPD_TARGET_MAX  2.5f


// Setelan fase default (dipakai bila NVS masih kosong). Admin dapat mengubah
// nama fase, VPD target, dan durasi dari dashboard; tersimpan di NVS.
#define PHASE_DEFAULT_VPD       1.0f       // kPa
#define PHASE_DEFAULT_NAME      "Vegetatif"
#define PHASE_DEFAULT_DURATION  0u         // detik; 0 = tanpa batas
#define NVS_NAMESPACE           "smartgh"

// Batas durasi override manual (ms). Setelah lewat, aktuator yang di-override
// otomatis kembali ke kendali fuzzy — misting tidak boleh menyala semalaman.
#define MANUAL_MAX_MS           600000UL   // 10 menit

// Timeout Task WDT (detik) + inisialisasi eksplisit (lihat RumahHijau.ino).
#define WDT_TIMEOUT_S           5

// Cooldown perintah restart (ms) supaya reboot berulang tidak memutus
// siklus irigasi.
#define RESTART_COOLDOWN_MS     60000UL

// Durasi fase maksimum (detik) = 365 hari, biar tidak overflow uint32.
#define PHASE_MAX_DURATION_SEC  31536000UL

#endif
