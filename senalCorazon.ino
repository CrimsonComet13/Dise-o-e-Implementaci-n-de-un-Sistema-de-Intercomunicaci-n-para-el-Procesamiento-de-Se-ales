// --- Configuración de la Señal ------------------------------------------EMISOR
const float escalaTiempo = 0.05;
const float amplitudGlobal = 50;
float x = 0;

const int pinSalida = 9; // pin PWM

void setup() {
  Serial.begin(9600);
  pinMode(pinSalida, OUTPUT);
}

void loop() {

  float valor = 0;

  // --- MODELADO DEL COMPLEJO PQRST ---

  if (x >= 0.5 && x < 1.2) {
    valor = 0.15 * exp(-pow(x - 0.85, 2) / 0.02);
  }

  else if (x >= 1.2 && x < 1.5) {
    valor = -0.15 * exp(-pow(x - 1.4, 2) / 0.005);
  }

  else if (x >= 1.5 && x < 1.8) {
    valor = 1.0 * exp(-pow(x - 1.65, 2) / 0.003);
  }

  else if (x >= 1.8 && x < 2.2) {
    valor = -0.25 * exp(-pow(x - 1.9, 2) / 0.005);
  }

  else if (x >= 3.0 && x < 4.5) {
    valor = 0.35 * exp(-pow(x - 3.7, 2) / 0.15);
  }

  else {
    valor = 0;
  }

  float salida = valor * amplitudGlobal;

  // Convertir a PWM
  int pwm = salida + 128;
  pwm = constrain(pwm, 0, 255);

  analogWrite(pinSalida, pwm);

  Serial.println(salida);

  x += escalaTiempo;

  if (x > 6) {
    x = 0;
  }

  delay(20);
}


----------------------------------------------------------RECEPTOR

int pinEntrada = A0;

void setup() {
  Serial.begin(9600);
}

void loop() {

  int lectura = analogRead(pinEntrada);

  Serial.println(lectura);

  delay(20);
}
