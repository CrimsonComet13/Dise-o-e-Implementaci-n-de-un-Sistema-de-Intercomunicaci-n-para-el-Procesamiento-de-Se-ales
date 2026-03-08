----------------------------------------------------------------------------------Emisor

const float escalaTiempo = 0.05;
const float amplitudGlobal = 50;

float x1 = 0;
float x2 = -1;
float x3 = 0;

int estado = 0;

const int pinSalida = 9;

void setup() {
  Serial.begin(9600);
  pinMode(pinSalida, OUTPUT);
}

// -------- SENAL 1 (ECG) --------

float senal1(float x){

  float valor = 0;

  if (x >= 0.5 && x < 1.2)
    valor = 0.15 * exp(-pow(x - 0.85, 2) / 0.02);

  else if (x >= 1.2 && x < 1.5)
    valor = -0.15 * exp(-pow(x - 1.4, 2) / 0.005);

  else if (x >= 1.5 && x < 1.8)
    valor = 1.0 * exp(-pow(x - 1.65, 2) / 0.003);

  else if (x >= 1.8 && x < 2.2)
    valor = -0.25 * exp(-pow(x - 1.9, 2) / 0.005);

  else if (x >= 3.0 && x < 4.5)
    valor = 0.35 * exp(-pow(x - 3.7, 2) / 0.15);

  else
    valor = 0;

  return valor * amplitudGlobal;
}

// -------- SENAL 2 --------

float senal2(float x){

  float valor = 0;

  if (x >= -1 && x < 0)
    valor = 0;

  else if (x >= 0 && x < 1)
    valor = -1;

  else if (x >= 1 && x < 2)
    valor = sin(PI * (x - 1));

  else if (x >= 2 && x < 3)
    valor = sin(PI * (x - 2));

  else if (x >= 3 && x < 4)
    valor = -sin(PI * (x - 3));

  else
    valor = 0;

  return valor * amplitudGlobal;
}

// -------- SENAL 3 --------

float senal3(float x){

  if (0 <= x && x <= 1)
    return x * amplitudGlobal;

  else if (x >= 1 && x <= 2)
    return 1 * amplitudGlobal;

  else if (x >= 2 && x <= 3)
    return (x - 1) * amplitudGlobal;

  else if (x >= 3 && x <= 4)
    return (4 * pow((x - 3.5), 2) + 1) * amplitudGlobal;

  else if (x >= 4 && x <= 6)
    return (-x + 6) * amplitudGlobal;

  return 0;
}

void loop() {

  float salida = 0;

  if(estado == 0){

    salida = senal1(x1);
    x1 += escalaTiempo;

    if(x1 > 6){
      x1 = 0;
      estado = 1;
    }
  }

  else if(estado == 1){

    salida = senal2(x2);
    x2 += escalaTiempo;

    if(x2 > 6){
      x2 = -1;
      estado = 2;
    }
  }

  else if(estado == 2){

    salida = senal3(x3);
    x3 += escalaTiempo;

    if(x3 > 6){
      x3 = 0;
      estado = 0;
    }
  }

  int pwm = map(salida, -50, 50, 0, 255);
  pwm = constrain(pwm,0,255);

  analogWrite(pinSalida,pwm);

  Serial.println(salida);

  delay(20);
}




----------------------------------------------------------------------------------RECEPTOR

int pinEntrada = A0;

void setup() {
  Serial.begin(9600);
}

void loop() {

  int lectura = analogRead(pinEntrada);

  Serial.println(lectura);

  delay(20);
}
