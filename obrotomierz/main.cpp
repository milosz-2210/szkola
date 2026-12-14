
int pot = A0;

int IN1 = 7;
int IN2 = 8;
int ENA = 9;

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  // Odczyt potencjometru (ADC)
  int adc = analogRead(pot);

  // Przeliczenie na przepustnice od -100 do 100%
  int przepustnica = map(adc, 0, 1023, -100, 100);

  // Obliczenie PWM od 0 do 255
  int pwm = map(abs(przepustnica), 0, 100, 0, 255);

  // Obroty w lewo
  if (przepustnica < -2) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, pwm);
  }

  // Obroty w prawo
  else if (przepustnica > 2) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    analogWrite(ENA, pwm);
  }

  // Zatrzymanie silnika
  else {
    analogWrite(ENA, 0);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }

  // Wyświetlanie wyników
  Serial.print("ADC: ");
  Serial.print(adc);

  Serial.print(" | Przepustnica: ");
  Serial.print(przepustnica);

  Serial.print("% | PWM: ");
  Serial.println(pwm);

  delay(100);
}
