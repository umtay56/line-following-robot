#include <Arduino.h>

// MOTOR PINLERI
const int ENA = 5;
const int ENB = 6;
const int IN1 = 7;
const int IN2 = 8;
const int IN3 = 9;
const int IN4 = 10;

// MOTOR HIZLARI
const int SOL_HIZ = 150;
const int SAG_HIZ = 150;
const int IC_HIZ = 95;

// MOTOR YONLERI
const bool SOL_TERS = false;
const bool SAG_TERS = false;

// SENSOR YONU
const bool SENSOR_TERS = false;

// SENSOR PINLERI
const byte pinler[] = {A0, A1, A2, A3, A4};

// SENSOR ESIK DEGERI
const int ESIK = 420;

// DEGISKENLER
bool takip = false;
bool siyahYuksek = false;

byte sayac = 0;

unsigned long sonYazi = 0;


// MOTOR KONTROLU

void motor(int sol, int sag) {

  analogWrite(ENA, sol);
  analogWrite(ENB, sag);
}


// SETUP

void setup() {

  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  motor(0, 0);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Sol motor ileri

  digitalWrite(IN1, !SOL_TERS);
  digitalWrite(IN2, SOL_TERS);

  // Sag motor ileri

  digitalWrite(IN3, !SAG_TERS);
  digitalWrite(IN4, SAG_TERS);

  pinMode(LED_BUILTIN, OUTPUT);

  digitalWrite(LED_BUILTIN, LOW);

  delay(2000);
}


// ANA DONGU

void loop() {

  int ham[5];
  bool s[5];

  // SENSORLERI OKU

  for (byte i = 0; i < 5; i++) {

    ham[i] = analogRead(
      pinler[SENSOR_TERS ? 4 - i : i]
    );

    s[i] = ham[i] > ESIK;
  }


  // OTOMATIK CIZGI ALGILAMA

  if (!takip) {

    bool ortada = (s[0] == s[4] &&
                   s[2] != s[0]);

    if (!ortada || s[2] != siyahYuksek) {

      sayac = 0;
    }

    siyahYuksek = s[2];

    if (ortada && ++sayac >= 10) {

      takip = true;

      sayac = 0;
    }
  }


  // SIYAH = 1
  // BEYAZ = 0

  for (byte i = 0; i < 5; i++) {

    s[i] = (s[i] == siyahYuksek);
  }


  // CIZGI ALGILANMADIYSA DUR

  if (!takip) {

    motor(0, 0);
  }


  // KESKIN SOL

  else if (s[0] == 1 && s[4] == 0) {

    motor(0, SAG_HIZ);
  }


  // KESKIN SAG

  else if (s[4] == 1 && s[0] == 0) {

    motor(SOL_HIZ, 0);
  }


  // HAFIF SOL

  else if (s[1] == 1 && s[3] == 0) {

    motor(IC_HIZ, SAG_HIZ);
  }


  // HAFIF SAG

  else if (s[3] == 1 && s[1] == 0) {

    motor(SOL_HIZ, IC_HIZ);
  }


  // DUZ ILERI

  else if (s[2] == 1) {

    motor(SOL_HIZ, SAG_HIZ);
  }


  // CIZGI KAYBOLDUYSA DUR

  else {

    motor(0, 0);

    takip = false;
  }


  // LED KONTROLU

  digitalWrite(LED_BUILTIN, takip);


  // SERI MONITOR

  if (millis() - sonYazi >= 200) {

    sonYazi = millis();

    if (takip) {

      for (byte i = 0; i < 5; i++) {

        Serial.print(s[i]);
      }

    } else {

      Serial.print("Ortala: ");

      for (byte i = 0; i < 5; i++) {

        Serial.print(ham[i]);
        Serial.print(" ");
      }
    }

    Serial.println();
  }

  delay(5);
}
