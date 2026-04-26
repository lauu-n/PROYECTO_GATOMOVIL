#define S0 A1
#define S1 A2
#define S2 A3
#define S3 A4
#define OUT_COLOR A5

int leerCanal(bool s2, bool s3) {
  digitalWrite(S2, s2);
  digitalWrite(S3, s3);
  delay(50);
  return pulseIn(OUT_COLOR, LOW, 100000);
}

void setup() {
  Serial.begin(9600);
  pinMode(S0, OUTPUT); pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT); pinMode(S3, OUTPUT);
  pinMode(OUT_COLOR, INPUT);

  // Escala de frecuencia al 20%
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  Serial.println("=== Test TCS3200 ===");
  Serial.println("Acerca un objeto de color al sensor");
}

void loop() {
  int rojo  = leerCanal(LOW,  LOW);
  int verde = leerCanal(HIGH, HIGH);
  int azul  = leerCanal(LOW,  HIGH);

  Serial.print("R: "); Serial.print(rojo);
  Serial.print("  G: "); Serial.print(verde);
  Serial.print("  B: "); Serial.println(azul);

  // Color dominante (valor más bajo = más intensidad)
  if (rojo < verde && rojo < azul)
    Serial.println(">> ROJO");
  else if (verde < rojo && verde < azul)
    Serial.println(">> VERDE");
  else if (azul < rojo && azul < verde)
    Serial.println(">> AZUL");
  else
    Serial.println(">> Indefinido");

  Serial.println("─────────────────");
  delay(800);
}