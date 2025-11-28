#include <IRremote.hpp>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define IR_PIN 11
#define SIGNAL_PIN 7
#define LED_GREEN 9

LiquidCrystal_I2C lcd(0x27, 16, 2);

bool systemOn = false;
String buffer = "";
unsigned long lastCode = 0;

// Códigos IR
#define CODE_0 4077698816
#define CODE_1 4010852096
#define CODE_2 3994140416
#define CODE_3 3977428736
#define CODE_4 3944005376
#define CODE_5 3927293696
#define CODE_6 3910582016
#define CODE_7 3877158656
#define CODE_8 3860446976
#define CODE_9 3843735296
#define CODE_ENTER 4194680576
#define CODE_CANCEL 4211392256
#define CODE_NEXT 4177968896
#define CODE_CANCEL_ALL 4244815616
#define CODE_POWER 4278238976

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(IR_PIN);

  pinMode(SIGNAL_PIN, OUTPUT);
  digitalWrite(SIGNAL_PIN, LOW);

  pinMode(LED_GREEN, OUTPUT);
  digitalWrite(LED_GREEN, LOW);
}

void ligarSistema() {
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Sistema ON");
  delay(2000);          // mantem 2 segundos como voce pediu
  lcd.clear();
  lcd.print("Digite o Pager");
}

void desligarSistema() {
  lcd.clear();
  lcd.noBacklight();
}

void loop() {

  if (IrReceiver.decode()) {
    unsigned long code = IrReceiver.decodedIRData.decodedRawData;
    lastCode = code;
    Serial.println(code);

    digitalWrite(LED_GREEN, HIGH);
    delay(180);
    digitalWrite(LED_GREEN, LOW);

    IrReceiver.resume();

    // POWER liga/desliga LCD
    if (code == CODE_POWER) {
      systemOn = !systemOn;
      if (systemOn) ligarSistema();
      else desligarSistema();
      return;
    }

    if (!systemOn) return;

    // Dígitos (0..9)
    if (code == CODE_0 || code == CODE_1 || code == CODE_2 || code == CODE_3 ||
        code == CODE_4 || code == CODE_5 || code == CODE_6 || code == CODE_7 ||
        code == CODE_8 || code == CODE_9) {

      if (buffer.length() < 3) {
        int digit = -1;
        if (code == CODE_0) digit = 0;
        if (code == CODE_1) digit = 1;
        if (code == CODE_2) digit = 2;
        if (code == CODE_3) digit = 3;
        if (code == CODE_4) digit = 4;
        if (code == CODE_5) digit = 5;
        if (code == CODE_6) digit = 6;
        if (code == CODE_7) digit = 7;
        if (code == CODE_8) digit = 8;
        if (code == CODE_9) digit = 9;

        buffer += String(digit);

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Digitando:");
        lcd.setCursor(0, 1);
        lcd.print(buffer);
      }
      return;
    }

    // ENTER
    if (code == CODE_ENTER && buffer.length() > 0) {
      int pager = buffer.toInt();

      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Chamando o Pager");
      lcd.setCursor(0,1);
      lcd.print(pager);

      Serial.print("ENVIANDO: ");
      Serial.println(pager);

      for (int i = 0; i < pager; i++) {
        digitalWrite(SIGNAL_PIN, HIGH);
        delay(10);
        digitalWrite(SIGNAL_PIN, LOW);
        delay(10);
      }

      buffer = "";
      return;
    }

    // NEXT
    if (code == CODE_NEXT) {
      buffer = "";
      lcd.clear();
      lcd.print("Proximo Pager");
      delay(1500);
      lcd.clear();
      lcd.print("Digite o Pager");
      return;
    }

    // CANCELAR
    if (code == CODE_CANCEL) {
      Serial.println("CANCELANDO PAGER UNICO");
      digitalWrite(SIGNAL_PIN, HIGH);
      delay(300);
      digitalWrite(SIGNAL_PIN, LOW);

      buffer = "";
      lcd.clear();
      lcd.print("CANCELAR");
      delay(1500);
      lcd.clear();
      lcd.print("Digite o Pager");
      return;
    }

    // CANCELAR TODOS
    if (code == CODE_CANCEL_ALL) {
      Serial.println("CANCELANDO TODOS");
      for (int i = 0; i < 3; i++) {
        digitalWrite(SIGNAL_PIN, HIGH);
        delay(200);
        digitalWrite(SIGNAL_PIN, LOW);
        delay(200);
      }
      lcd.clear();
      lcd.print("CANCELAR TODOS");
      delay(1500);
      lcd.clear();
      lcd.print("Digite o Pager");
      return;
    }
  }
}