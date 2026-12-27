/*
  langkah1_baca_sensor.ino - @N00T0N
  Langkah 1: hanya membaca sensor. Angkanya muncul di Serial Monitor.
  Di atas 35 C muncul peringatan dan buzzer bunyi. Ini bukan alarm kebakaran.
  Belum memakai Wi-Fi. Halaman web ada di langkah 2: esp8266_suhu_wifi

  Board   : NodeMCU ESP8266 (Tools > Board > esp8266 > NodeMCU 1.0)
  Library : DHT sensor library (Adafruit) + Adafruit Unified Sensor

  Kabel sensor : D5 -> S    D7 -> tengah (+)    G di sebelah D5 -> -
  Kabel buzzer : D1 -> I/O  3V -> VCC           G di sebelah D5 -> GND
  PERINGATAN   : ini untuk modul DHT11 HW-481. Modul lain bisa beda urutan
                 kakinya. Ikuti labelnya: data -> D5, + -> D7, - -> GND.
*/

#include <DHT.h>

#define TIPE_SENSOR DHT11        // sensor putih? ganti jadi DHT22

const int PIN_DAYA   = D7;       // memberi daya ke sensor
const int PIN_DATA   = D5;       // menerima data dari sensor
const int PIN_BUZZER = D1;       // buzzer peringatan, bunyi saat LOW
const int BUZZER_DIAM = HIGH;    // buzzer diam saat HIGH

DHT sensor(PIN_DATA, TIPE_SENSOR);

void setup() {
  digitalWrite(PIN_BUZZER, BUZZER_DIAM);
  pinMode(PIN_BUZZER, OUTPUT);

  Serial.begin(115200);
  Serial.println();

  pinMode(PIN_DAYA, OUTPUT);
  digitalWrite(PIN_DAYA, HIGH);  // D7 jadi sumber 3,3 V untuk sensor
  delay(2000);                   // tunggu sensor siap
  sensor.begin();
}

void loop() {
  float lembap = sensor.readHumidity();
  float suhu = sensor.readTemperature();

  if (suhu > 35) {
    Serial.println("Kemungkinan kebakaran!");
    digitalWrite(PIN_BUZZER, LOW);
  } else {
    digitalWrite(PIN_BUZZER, HIGH);
  }

  if (isnan(lembap) || isnan(suhu)) {
    Serial.println("nan: cek kabel D7, D5, dan GND");
  } else {
    Serial.printf("Suhu %.1f C, kelembapan %.1f %%\n", suhu, lembap);
  }
  delay(2500);                   // sensor butuh lebih dari 2 detik
}
