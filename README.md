# Basic DHT Alarm (ESP8266 + DHT11)

**[Bahasa Indonesia](#bahasa-indonesia) | [English](#english)**

Room temperature and humidity on a web page over Wi-Fi, with a buzzer alarm. Made for beginners, from the YouTube channel [@N00T0N](https://www.youtube.com/@N00T0N).

![Wiring / Kabel](images/wiring.png)


---

![Web page example / Contoh halaman web](images/halaman_web.png)

*Contoh tampilan, angkanya hanya contoh / Example view, the numbers are samples.*

---

## Bahasa Indonesia

Sensor suhu dan kelembapan ruangan. Hasilnya tampil di Serial Monitor atau di browser lewat Wi-Fi, dan buzzer bunyi kalau terlalu panas. Tidak perlu aplikasi, tidak perlu akun.

### Dua program, pilih sesuai kebutuhan

| Folder | Isinya | Wi-Fi |
| --- | --- | --- |
| [`langkah1_baca_sensor`](langkah1_baca_sensor) | Baca sensor di Serial Monitor + buzzer. **Mulai dari sini.** | Tidak |
| [`esp8266_suhu_wifi`](esp8266_suhu_wifi) | Baca sensor + halaman web + buzzer | Ya, 2,4 GHz |

Kabelnya sama untuk keduanya.

### Yang dibutuhkan

- NodeMCU ESP8266 (NodeMCU 1.0, ESP-12E Module)
- Modul sensor DHT11 (di video: HW-481)
- Modul buzzer 3 pin, bunyi saat sinyal LOW
- Kabel, solder, kabel USB, kotak plastik kecil

### Kabel

Cabut USB dulu sebelum menyambung kabel.

| NodeMCU | Ke |
| --- | --- |
| D5 | Sensor S (data) |
| D7 | Sensor kaki tengah (+) |
| G di sebelah D5 | Sensor − dan buzzer GND |
| D1 | Buzzer I/O |
| 3V | Buzzer VCC |

- **Modul sensor kamu bisa beda.** Ikuti labelnya: data (S, OUT, DATA) ke D5, + (VCC) ke D7, − (GND) ke G. Plus dan minus terbalik bisa merusak sensor.
- **Kenapa + ke D7?** Supaya program bisa mematikan dan menyalakan sensor lagi kalau macet. Hanya untuk arus kecil seperti sensor ini.
- **Buzzer polos tanpa modul:** jangan langsung ke D1. Pakai transistor 2N2222 dan resistor 1k. Di program web, ganti `BUZZER_BUNYI` jadi `HIGH`.

### Siapkan Arduino IDE

1. **File > Preferences**, tempel alamat ini di *Additional boards manager URLs*:
   `https://arduino.esp8266.com/stable/package_esp8266com_index.json`
2. **Tools > Board > Boards Manager**, cari `esp8266`, lalu Install.
3. **Sketch > Include Library > Manage Libraries**, cari `DHT sensor library` dari Adafruit, klik Install, pilih **Install All**.

### Langkah 1: baca sensor

1. Buka `langkah1_baca_sensor/langkah1_baca_sensor.ino`.
2. Pilih board **NodeMCU 1.0 (ESP-12E Module)** dan port-nya, lalu Upload.
3. Buka Serial Monitor, atur ke **115200**.

### Langkah 2: halaman web

1. Di folder `esp8266_suhu_wifi`, salin `rahasia_contoh.h` dan beri nama `rahasia.h`.
2. Isi nama dan password Wi-Fi 2,4 GHz kamu di `rahasia.h`. Jangan bagikan file ini.
3. Buka `esp8266_suhu_wifi.ino`, lalu Upload.
4. Buka Serial Monitor (115200) dan tekan RST di board. Salin alamat yang muncul ke browser.

HP atau komputer harus di Wi-Fi yang sama. Halaman ini tidak punya password, jadi jangan dibuka ke internet.

### Yang bisa diubah

- Sensor putih (DHT22): ganti `DHT11` jadi `DHT22` di `TIPE_SENSOR`.
- Batas alarm di program web: `BATAS_SUHU` (35 °C) dan `SELISIH_MATI` (1 °C, jadi alarm mati di 34 °C).

### Kalau muncul `nan`

Board tidak menerima data dari sensor. Cabut USB, lalu cek kabel D5, D7, dan G. Cek juga `TIPE_SENSOR`.

### Penting

- **Ini bukan pengganti alarm kebakaran.**
- Jangan memanaskan sensor dengan korek. Pakai pengering rambut. DHT11 dirancang untuk 0 sampai 50 °C.

---

## English

A room temperature and humidity sensor. It shows the readings in the Serial Monitor or in a browser over Wi-Fi, and a buzzer sounds when it gets too hot. No app, no account.

### Two programs, pick the one you need

| Folder | What it does | Wi-Fi |
| --- | --- | --- |
| [`langkah1_baca_sensor`](langkah1_baca_sensor) (step 1) | Readings in the Serial Monitor + buzzer. **Start here.** | No |
| [`esp8266_suhu_wifi`](esp8266_suhu_wifi) (step 2) | Readings + web page + buzzer | Yes, 2.4 GHz |

The wiring is the same for both. Comments in the code are in Indonesian.

### What you need

- NodeMCU ESP8266 (NodeMCU 1.0, ESP-12E Module)
- DHT11 sensor module (HW-481 in the video)
- 3-pin buzzer module that sounds on a LOW signal
- Wire, soldering iron, USB cable, small plastic box

### Wiring

Unplug the USB before you connect anything.

| NodeMCU | To |
| --- | --- |
| D5 | Sensor S (data) |
| D7 | Sensor middle pin (+) |
| G next to D5 | Sensor − and buzzer GND |
| D1 | Buzzer I/O |
| 3V | Buzzer VCC |

- **Your sensor module may be different.** Follow its labels: data (S, OUT, DATA) to D5, + (VCC) to D7, − (GND) to G. Swapping plus and minus can damage the sensor.
- **Why + to D7?** So the program can turn the sensor off and on again if it gets stuck. Only for small currents like this sensor.
- **Bare buzzer with no module:** don't connect it straight to D1. Use a 2N2222 transistor and a 1k resistor. In the web program, change `BUZZER_BUNYI` to `HIGH`.

### Set up the Arduino IDE

1. **File > Preferences**, paste this into *Additional boards manager URLs*:
   `https://arduino.esp8266.com/stable/package_esp8266com_index.json`
2. **Tools > Board > Boards Manager**, search `esp8266`, then Install.
3. **Sketch > Include Library > Manage Libraries**, search `DHT sensor library` by Adafruit, click Install, choose **Install All**.

### Step 1: read the sensor

1. Open `langkah1_baca_sensor/langkah1_baca_sensor.ino`.
2. Choose the board **NodeMCU 1.0 (ESP-12E Module)** and its port, then Upload.
3. Open the Serial Monitor and set it to **115200**.

### Step 2: the web page

1. In the `esp8266_suhu_wifi` folder, copy `rahasia_contoh.h` and name the copy `rahasia.h` ("rahasia" means secret).
2. Put your 2.4 GHz Wi-Fi name (`WIFI_NAMA`) and password (`WIFI_PASSWORD`) in `rahasia.h`. Don't share this file.
3. Open `esp8266_suhu_wifi.ino`, then Upload.
4. Open the Serial Monitor (115200) and press RST on the board. Copy the address that appears into a browser.

Your phone or computer must be on the same Wi-Fi. The page has no password, so don't open it to the internet.

### What you can change

- White sensor (DHT22): change `DHT11` to `DHT22` in `TIPE_SENSOR`.
- Alarm limits in the web program: `BATAS_SUHU` (35 °C) and `SELISIH_MATI` (1 °C, so the alarm stops at 34 °C).

### If you see `nan`

The board isn't getting data from the sensor. Unplug the USB, then check the wires on D5, D7 and G. Check `TIPE_SENSOR` too.

### Important

- **This does not replace a real fire alarm.**
- Don't heat the sensor with a lighter. Use a hair dryer. The DHT11 is made for 0 to 50 °C.

**Diuji / Tested:** kedua program berjalan di NodeMCU asli (Desember 2026). Langkah 1 di sini dirapikan setelah tes dan baru di-compile. / Both programs ran on a real NodeMCU (December 2026). Step 1 here was tidied after the test and has only been compiled since.

**Versi / Versions:** esp8266 3.1.2, DHT sensor library 1.4.7, Adafruit Unified Sensor 1.2.0
