#define NUMERO_DO_PAGER 3

#define SIGNAL_PIN 2
#define LED_PIN 10
#define BUZZER_PIN 8
#define MOTOR_PIN 9

bool tocando = false;
unsigned long startTime = 0;

unsigned long lastRise = 0;
int pulseCount = 0;

void setup() {
  Serial.begin(9600);

  pinMode(SIGNAL_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(MOTOR_PIN, OUTPUT);

  lastRise = millis();
}

void parar() {
  tocando = false;
  digitalWrite(LED_PIN, LOW);
  analogWrite(MOTOR_PIN, 0);
  noTone(BUZZER_PIN);
}

void loop() {

  // Detecta bordas
  if (digitalRead(SIGNAL_PIN) == HIGH) {
    unsigned long t = millis();
    while (digitalRead(SIGNAL_PIN) == HIGH);
    unsigned long dur = millis() - t;

    if (dur > 150) pulseCount += 10;
    else pulseCount++;

    lastRise = millis();
  }

  if (millis() - lastRise > 120 && pulseCount > 0) {

    if (pulseCount >= 30) parar();
    else if (pulseCount >= 10) parar();
    else if (pulseCount == NUMERO_DO_PAGER) {
      tocando = true;
      startTime = millis();
    }

    pulseCount = 0;
  }

  if (tocando) {

    if (millis() - startTime >= 5000) {
      parar();
      return;
    }

    digitalWrite(LED_PIN, HIGH);
    analogWrite(MOTOR_PIN, 200);
    tone(BUZZER_PIN, 1000);
  }
  else {
    digitalWrite(LED_PIN, LOW);
    analogWrite(MOTOR_PIN, 0);
    noTone(BUZZER_PIN);
  }
}
