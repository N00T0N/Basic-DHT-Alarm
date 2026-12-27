/*
  esp8266_suhu_wifi.ino - @N00T0N
  Langkah 2: suhu dan kelembapan di halaman web, dibuka dari HP.
  Coba langkah1_baca_sensor dulu, supaya yakin sensornya terbaca.

  Board   : NodeMCU ESP8266 (Tools > Board > esp8266 > NodeMCU 1.0)
  Library : DHT sensor library (Adafruit) + Adafruit Unified Sensor

  Kabel sensor : D5 -> S    D7 -> tengah (+)    G di sebelah D5 -> -
  PERINGATAN   : ini untuk modul DHT11 HW-481. Modul lain bisa beda urutan
                 kakinya. Ikuti labelnya: data -> D5, + -> D7, - -> GND.
  Kabel buzzer : D1 -> I/O   3V3 -> VCC   G yang sama -> GND (lihat README untuk buzzer polos)

  Sebelum upload: salin rahasia_contoh.h menjadi rahasia.h,
  lalu isi nama dan password Wi-Fi kamu di sana.
*/

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DHT.h>
#include "rahasia.h"
#include "halaman.h"

// ---------- Yang boleh kamu ubah ----------
#define TIPE_SENSOR DHT11            // sensor putih? ganti jadi DHT22

const float BATAS_SUHU = 35.0;       // buzzer bunyi mulai suhu ini (Celsius)
const float SELISIH_MATI = 1.0;      // buzzer diam lagi setelah turun 1 derajat

const int BUZZER_BUNYI = LOW;        // modul 3 pin "low level trigger" = LOW
                                     // buzzer polos + transistor 2N2222 = HIGH
// ------------------------------------------

const int PIN_DAYA   = D7;           // memberi daya ke sensor
const int PIN_DATA   = D5;           // menerima data dari sensor
const int PIN_BUZZER = D1;           // aman: tidak ikut mengatur proses booting

const int BUZZER_DIAM = (BUZZER_BUNYI == HIGH) ? LOW : HIGH;

const unsigned long JEDA_BACA = 2500;  // sensor butuh lebih dari 2 detik
const int GAGAL_MAKS = 5;              // gagal 5 kali = restart sensor

DHT sensor(PIN_DATA, TIPE_SENSOR);
ESP8266WebServer server(80);

float suhu = NAN;                    // NAN = belum ada angka yang benar
float lembap = NAN;
bool alarmAktif = false;
int jumlahGagal = 0;
unsigned long bacaTerakhir = 0;

void nyalakanSensor() {
  pinMode(PIN_DAYA, OUTPUT);
  digitalWrite(PIN_DAYA, HIGH);      // D7 jadi sumber 3,3 V untuk sensor
  delay(2000);                       // tunggu sensor siap
  sensor.begin();
}

void restartSensor() {
  Serial.println("Sensor tidak menjawab, saya restart.");
  pinMode(PIN_DATA, OUTPUT);
  digitalWrite(PIN_DATA, LOW);       // supaya sensor benar-benar mati
  digitalWrite(PIN_DAYA, LOW);
  delay(1000);
  pinMode(PIN_DATA, INPUT_PULLUP);
  nyalakanSensor();
}

void bacaSensor() {
  float h = sensor.readHumidity();
  float t = sensor.readTemperature();

  if (isnan(h) || isnan(t)) {        // bacaan gagal
    suhu = NAN;
    lembap = NAN;
    alarmAktif = false;
    jumlahGagal++;
    Serial.println("nan: cek kabel D7, D5, dan GND");
    if (jumlahGagal >= GAGAL_MAKS) {
      restartSensor();
      jumlahGagal = 0;
    }
    return;
  }

  jumlahGagal = 0;
  suhu = t;
  lembap = h;

  if (suhu >= BATAS_SUHU) alarmAktif = true;
  if (suhu <= BATAS_SUHU - SELISIH_MATI) alarmAktif = false;

  Serial.printf("Suhu %.1f C, kelembapan %.1f %%\n", suhu, lembap);
}

void aturBuzzer() {                  // bunyi 0,2 detik setiap 1 detik
  bool bunyi = alarmAktif && (millis() % 1000 < 200);
  digitalWrite(PIN_BUZZER, bunyi ? BUZZER_BUNYI : BUZZER_DIAM);
}

void kirimHalaman() {
  server.send_P(200, "text/html", HALAMAN);
}

void kirimData() {
  char teks[96];
  if (isnan(suhu)) {
    snprintf(teks, sizeof(teks), "{\"ok\":false}");
  } else {
    snprintf(teks, sizeof(teks),
             "{\"ok\":true,\"suhu\":%.1f,\"lembap\":%.1f,\"alarm\":%s}",
             suhu, lembap, alarmAktif ? "true" : "false");
  }
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", teks);
}

void setup() {
  digitalWrite(PIN_BUZZER, BUZZER_DIAM);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, BUZZER_DIAM);

  Serial.begin(115200);
  Serial.println();

  nyalakanSensor();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAMA, WIFI_PASSWORD);
  Serial.print("Menyambung ke Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Buka di HP: http://");
  Serial.println(WiFi.localIP());

  server.on("/", kirimHalaman);
  server.on("/data", kirimData);
  server.begin();
}

void loop() {
  server.handleClient();             // layani HP yang membuka halaman

  if (millis() - bacaTerakhir >= JEDA_BACA) {
    bacaTerakhir = millis();
    bacaSensor();
  }

  aturBuzzer();
}
