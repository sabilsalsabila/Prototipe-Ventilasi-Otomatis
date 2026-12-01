#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // Jika LCD tidak tampil, coba ubah ke 0x3F

// Pin sensor
const int pinTMP = A0;   // Sensor suhu TMP36
const int pinMQ = A1;    // Sensor MQ-2
const int kipas = 3;     // MOSFET gate (kontrol kipas)

// Nilai ambang
const float batasSuhu = 31.0;  // suhu batas 31°C
const int batasAsap = 500;     // nilai analog ambang MQ-2

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();

  pinMode(kipas, OUTPUT);
  digitalWrite(kipas, LOW);

  lcd.setCursor(0, 0);
  lcd.print("Sistem Ventilasi");
  lcd.setCursor(0, 1);
  lcd.print("Otomatis");
  delay(2000);
  lcd.clear();
}

void loop() {
  // ==== Sensor TMP36 ====
  int nilaiTMP = analogRead(pinTMP);
  float voltTMP = nilaiTMP * (5.0 / 1023.0);
  float suhu = (voltTMP - 0.5) * 100.0; // rumus TMP36

  // ==== Sensor MQ-2 ====
  int nilaiMQ = analogRead(pinMQ);

  // ==== Logika Kendali ====
  if (suhu > batasSuhu) {
    // suhu panas → kipas ON
    digitalWrite(kipas, HIGH);
    tampilLCD(suhu, nilaiMQ, "Suhu Buruk");
  }
  else if (suhu <= batasSuhu && nilaiMQ > batasAsap) {
    // suhu normal tapi ada asap → kipas ON
    digitalWrite(kipas, HIGH);
    tampilLCD(suhu, nilaiMQ, "Asap Terdeteksi");
  }
  else {
    // suhu normal & tidak ada asap → kipas OFF
    digitalWrite(kipas, LOW);
    tampilLCD(suhu, nilaiMQ, "Suhu Baik");
  }

  // Debug serial
  Serial.print("Suhu: "); Serial.print(suhu);
  Serial.print(" *C | MQ: "); Serial.println(nilaiMQ);

  delay(1000);
}

void tampilLCD(float suhu, int mq, String status) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Suhu: ");
  lcd.print(suhu, 1);
  lcd.print((char)223);
  lcd.print("C");

  lcd.setCursor(0, 1);
  lcd.print(status);
}
