// Sistem Penyiram Tanaman Otomatis - ESP32-C3 Super Mini

int batasKering = 3300;                    // Ambang kering (0-4095); ubah sesuai hasil kalibrasi

const bool RELAY_AKTIF_LOW = true;         // true = Active LOW (umumnya relay biru); false = Active HIGH

const int PIN_SENSOR = 2;                  // AO modul LM393 ke GPIO 2 (ADC1)
const int PIN_RELAY  = 4;                  // IN modul relay ke GPIO 4
const int JUMLAH_SAMPEL = 10;              // Jumlah pembacaan ADC yang dirata-rata
const unsigned long JEDA_BACA = 1000;      // Jeda antar siklus pembacaan (milidetik)

// Fungsi khusus untuk menyalakan/mematikan relay 5V secara tuntas dari ESP32-C3 (3.3V)
void aturRelay(bool nyalakan) {
  if (RELAY_AKTIF_LOW) {
    if (nyalakan) {
      pinMode(PIN_RELAY, OUTPUT);
      digitalWrite(PIN_RELAY, LOW);        // Tarik ke GND -> Relay MENYALA
    } else {
      pinMode(PIN_RELAY, INPUT);           // Putus jalur sinyal -> Relay langsung MATI total
    }
  } else {
    pinMode(PIN_RELAY, OUTPUT);
    digitalWrite(PIN_RELAY, nyalakan ? HIGH : LOW); // Mode Active HIGH
  }
}

int bacaSensor() {                         // Fungsi: mengembalikan rata-rata nilai ADC
  long total = 0;                          // Penampung jumlah seluruh sampel
  for (int i = 0; i < JUMLAH_SAMPEL; i++) {  // Ulangi sebanyak jumlah sampel
    total += analogRead(PIN_SENSOR);       // Baca ADC lalu tambahkan ke total
    delay(10);                             // Jeda 10 ms antar sampel
  }                                        // Akhir perulangan
  return total / JUMLAH_SAMPEL;            // Kembalikan nilai rata-rata
}                                          // Akhir fungsi bacaSensor

void setup() {                             // Dijalankan sekali saat menyala atau reset
  aturRelay(false);                        // Segera pastikan pompa mati saat awal

  Serial.begin(115200);                    // Mulai komunikasi serial 115200 baud
  delay(2000);                             // Beri waktu USB serial agar siap

  analogReadResolution(12);                // Resolusi ADC 12-bit (0-4095)
  analogSetPinAttenuation(PIN_SENSOR, ADC_11db);  // Redaman 11 dB agar rentang ukur sekitar 0-3,1 V

  Serial.println("=== Penyiram Tanaman Otomatis ===");  // Tampilkan judul program
  Serial.print("Batas kering: ");          // Tampilkan label ambang
  Serial.println(batasKering);             // Tampilkan nilai ambang
}                                          // Akhir setup

void loop() {                              // Dijalankan berulang terus-menerus
  int nilaiSensor = bacaSensor();          // Ambil nilai kelembapan (makin besar = makin kering)
  bool tanahKering = nilaiSensor > batasKering;  // true jika kering; false jika <= batas (lembap)

  if (tanahKering) {                       // Jika tanah kering
    aturRelay(true);                       // Aktifkan relay: pompa menyala
  } else {                                 // Jika tanah basah atau lembap
    aturRelay(false);                      // Nonaktifkan relay: pompa mati
  }                                        // Akhir percabangan

  Serial.print("Nilai ADC: ");             // Tampilkan label nilai sensor
  Serial.print(nilaiSensor);               // Tampilkan nilai ADC rata-rata
  Serial.print(" | Tanah: ");              // Tampilkan label kondisi tanah
  Serial.print(tanahKering ? "KERING" : "LEMBAP/BASAH");  // Tampilkan kondisi tanah
  Serial.print(" | Pompa: ");              // Tampilkan label status pompa
  Serial.println(tanahKering ? "NYALA" : "MATI");  // Tampilkan status pompa lalu pindah baris

  delay(JEDA_BACA);                        // Tunggu sebelum siklus berikutnya
}                                          // Akhir loop
