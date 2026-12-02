# Sistem Penyiram Tanaman Otomatis Berbasis ESP32-C3 Super Mini dan Sensor Kelembaban Tanah Resistif

Proyek praktikum **Pengantar Teknologi Informasi (PTI)** pada **Program Studi D-3 Teknik Informatika, Fakultas Vokasi, Universitas Sumatera Utara** yang bertujuan mengotomatisasi proses penyiraman tanaman menggunakan sistem kendali *closed-loop* berbasis pengukuran kadar air media tanam.

---

## Identitas Pembuat (Kelompok 4)
* **Heryan Jentri Keliat** (`261712044`)
* **Dennis Alex Candra Napitupulu**(`261712042`)
* **Nur Hafshah** (`261712025`)
* **Qesa Asura** (`261712011`)
* **KOM:** KOM A'26
* **Dosen Pengajar:** Yudhistira Adhitya Pratama, S.Kom., M.Kom.
* **Asisten Laboratorium:** Dhea Tri Lova Simanjuntak
* **Tahun:** 2026

---

## Daftar Komponen Perangkat Keras
1. **Mikrokontroler:** ESP32-C3 Super Mini (pengolah data dan pengendali utama)
2. **Sensor Kelembaban Tanah:** Probe sensor tanah resistif 2 cabang (pengindra media tanam)
3. **Modul Antarmuka Sensor:** Modul komparator LM393 (keluaran `AO` dan `DO`)
4. **Modul Pengendali:** Modul Relay 1 Channel 5V *Active LOW* (sakelar elektronik pompa)
5. **Aktuator:** Pompa Air Celup Mini (*Submersible Water Pump*) DC 5V + Selang Air
6. **Media Perakitan:** Breadboard, kabel jumper, dan pin header (tersolder dua sisi)
7. **Kabel & Sumber Daya:** Kabel USB Type-C (catu daya 5V dan pemrograman)

---

## Skema Pengkabelan (*Wiring*)

### 1. Probe & Modul Sensor LM393 ke ESP32-C3 Super Mini
| Dari Pin / Komponen | Ke Pin / Komponen | Keterangan |
| :--- | :--- | :--- |
| Probe Resistif (2 pin) | Pin Probe Modul LM393 | Bebas polaritas |
| LM393 `VCC` | ESP32-C3 `3V3` | Catu daya 3,3V (bukan 5V) |
| LM393 `GND` | `GND` | Referensi *ground* bersama |
| LM393 `AO` | ESP32-C3 `GPIO 2` (Pin `2`) | Keluaran sinyal analog (ADC1) |
| LM393 `DO` | *Tidak disambung* | Tidak digunakan |

### 2. Modul Relay 5V ke ESP32-C3 Super Mini (Sisi Pin Input)
| Pin Modul Relay | Pin ESP32-C3 Super Mini | Keterangan |
| :--- | :--- | :--- |
| `DC+` | `5V` | Catu daya modul relay 5V |
| `DC-` | `GND` | Referensi *ground* bersama |
| `IN` | `GPIO 4` (Pin `4`) | Sinyal pemicu sakelar relay (*Active LOW*) |

### 3. Terminal Output Relay ke Pompa Air DC 5V
| Terminal Relay | Keterangan Aksara | Sambungkan ke |
| :--- | :--- | :--- |
| `NO` (*Normally Open*) | **常开** | Kabel Merah (`+`) Pompa Air |
| `COM` (*Common*) | **公共** | Jalur `5V` dari ESP32-C3 |
| `NC` (*Normally Closed*) | **常闭** | *Tidak digunakan (kosong)* |

*(Catatan: Kabel Hitam (`-`) dari pompa air disambungkan langsung ke jalur `GND`).*

---

## Pengaturan Arduino IDE
Sebelum melakukan proses *upload* kode program (`.ino`) ke papan **ESP32-C3 Super Mini**, pastikan konfigurasi pada menu **Tools** di Arduino IDE diatur sebagai berikut agar komunikasi *Serial Monitor* terbaca dan papan stabil saat *booting*:

* **Board:** `ESP32C3 Dev Module`
* **USB CDC On Boot:** `Enabled`
* **Flash Frequency:** `40MHz`
* **Baud Rate Serial Monitor:** `115200`

---

## Cara Kalibrasi & Penggunaan

### 1. Kalibrasi Sensor & Penentuan Ambang Batas (`batasKering`)
Sistem membaca nilai mentah ADC 12-bit (`0–4095`) dengan mengambil rata-rata **10 sampel** (jeda `10 ms` per sampel) dan memperbarui keputusan setiap `±1,1 detik`. Ambang batas ditetapkan melalui kalibrasi dua titik acuan ekstrem:
* **Kering di udara terbuka:** `±4095`
* **Basah tercelup di dalam air:** `±2900`
* **Titik tengah & ambang batas:** `(4095 + 2900) / 2 = 3497,5` → ditetapkan variabel **`batasKering = 3500`**.

**Logika Kendali & Hasil Uji Media Tanam:**
* **`ADC > 3500` (`KERING`):** Teruji pada tanah kering (`±3910`). Pin `GPIO 4` diatur menjadi `OUTPUT` bernilai `LOW` untuk mengaktifkan relay sehingga **pompa menyala**.
* **`ADC <= 3500` (`LEMBAP/BASAH`):** Teruji pada tanah lembap (`±3180`). Pin `GPIO 4` diatur ke mode impedansi tinggi (`INPUT`) untuk mematikan relay sepenuhnya sehingga **pompa mati**.

*(Catatan: Apabila digunakan pada jenis media tanam lain, pantau nilai pembacaan tanah kering dan tanah lembap di Serial Monitor, lalu sesuaikan nilai `batasKering` di antara kedua angka tersebut).*

### 2. Langkah Penggunaan Alat
1. Periksa seluruh sambungan pengkabelan sesuai skema di atas dalam keadaan **tanpa daya**.
2. Pilih board `ESP32C3 Dev Module`, aktifkan `USB CDC On Boot`, dan atur `Flash Frequency` ke `40MHz` di Arduino IDE.
3. Unggah program ke ESP32-C3 melalui kabel USB Type-C dengan **kabel positif (`+`) pompa masih dilepas** dari terminal `NO`.
4. Buka **Serial Monitor** pada `115200 baud`, lalu periksa pembacaan nilai ADC dan respons logika relay.
5. Lepas daya, pasang kembali kabel `(+)` pompa ke terminal `NO`, dan lakukan **priming** dengan merendam seluruh badan pompa celup di dalam wadah air agar udara tidak terjebak di area impeler.
6. Tancapkan bagian bilah cabang probe ke media tanam, sementara bagian sambungan kabel di atas probe dan seluruh rangkaian elektronik dijaga tetap kering.
7. Hubungkan daya melalui kabel USB Type-C ke laptop atau adaptor USB 5V yang sesuai.
8. Lepas daya setelah selesai digunakan atau ketika air di dalam wadah penampung hampir habis.

> **⚠️ Peringatan:** Alat ini belum dilengkapi sensor ketinggian air (*water level*) maupun pembatas durasi nyala pompa. Awasi alat selama beroperasi agar pompa tidak bekerja dalam kondisi kering (*dry-run*) dan tanaman tidak tersiram secara berlebihan.

1. Unggah file program utama ke **ESP32-C3 Super Mini** menggunakan kabel data USB Type-C.
2. Buka **Serial Monitor** pada baud rate `115200` untuk melihat nilai pembacaan mentah (*raw ADC 12-bit*) sensor.
3. Catat nilai sensor saat kering di udara terbuka (contoh: `~2900`) dan saat bilah sensor dicelupkan ke dalam air hingga batas garis putih (contoh: `~1800`).
4. Sesuaikan variabel `batasKering` pada bagian atas kode program dengan nilai tengah di antara kedua hasil pengukuran tersebut, lalu unggah ulang kode.
5. Pindahkan sumber daya dari port USB laptop ke adaptor charger HP 5V atau *powerbank* saat menjalankan pompa air secara penuh.
