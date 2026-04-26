#define TRIG_F 6
#define ECHO_F 7
#define TRIG_L 11
#define ECHO_L 12
#define TRIG_R 13
#define ECHO_R A0

float medirDistancia(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duracion = pulseIn(echoPin, HIGH, 30000);
  if (duracion == 0) return 999;
  return duracion * 0.0343 / 2.0;
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_F, OUTPUT); pinMode(ECHO_F, INPUT);
  pinMode(TRIG_L, OUTPUT); pinMode(ECHO_L, INPUT);
  pinMode(TRIG_R, OUTPUT); pinMode(ECHO_R, INPUT);
  Serial.println("=== Test HC-SR04 ===");
}

void loop() {
  float distF = medirDistancia(TRIG_F, ECHO_F);
  float distL = medirDistancia(TRIG_L, ECHO_L);
  float distR = medirDistancia(TRIG_R, ECHO_R);

  Serial.print("Frontal:   "); Serial.print(distF); Serial.println(" cm");
  Serial.print("Izquierdo: "); Serial.print(distL); Serial.println(" cm");
  Serial.print("Derecho:   "); Serial.print(distR); Serial.println(" cm");
  Serial.println("─────────────────");

  delay(500);
}