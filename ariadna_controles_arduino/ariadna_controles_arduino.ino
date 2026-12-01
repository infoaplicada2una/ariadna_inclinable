// controles de Ariadna_Inclinable

// jugador 1 (la masa)
const int pinX1 = A0;
const int pinY1 = A1;
const int pinBoton1 = 2;

// jugador 2 (Ariadna)
const int pinX2 = A3;
const int pinY2 = A4;
const int pinBoton2 = 3;

// la linterna (antorcha), de los dos
const int pinLuz = A2;

// cuánto tiene que moverse un analógico para que cuente como cambio
const int margen = 20;

// lo último que se mandó
int x1Anterior, y1Anterior, x2Anterior, y2Anterior, luzAnterior;
int boton1Anterior, boton2Anterior;
unsigned long ultimoEnvio = 0;

void setup()
{
  Serial.begin(115200);

  // los botones de los KY
  pinMode(pinBoton1, INPUT_PULLUP);
  pinMode(pinBoton2, INPUT_PULLUP);

  
  x1Anterior = y1Anterior = x2Anterior = y2Anterior = luzAnterior = -100;
  boton1Anterior = boton2Anterior = -1;
}

void loop()
{
  int x1 = analogRead(pinX1);
  int y1 = analogRead(pinY1);
  int boton1 = !digitalRead(pinBoton1);   
  int x2 = analogRead(pinX2);
  int y2 = analogRead(pinY2);
  int boton2 = !digitalRead(pinBoton2);
  int luz = analogRead(pinLuz);

  bool cambio = false;
  if (abs(x1 - x1Anterior) > margen) cambio = true;
  if (abs(y1 - y1Anterior) > margen) cambio = true;
  if (abs(x2 - x2Anterior) > margen) cambio = true;
  if (abs(y2 - y2Anterior) > margen) cambio = true;
  if (abs(luz - luzAnterior) > margen) cambio = true;
  if (boton1 != boton1Anterior) cambio = true;
  if (boton2 != boton2Anterior) cambio = true;

  // aunque no cambie nada, cada medio segundo manda igual
  if (millis() - ultimoEnvio > 500) cambio = true;

  if (cambio)
  {
    Serial.print(x1);
    Serial.print(",");
    Serial.print(y1);
    Serial.print(",");
    Serial.print(boton1);
    Serial.print(",");
    Serial.print(x2);
    Serial.print(",");
    Serial.print(y2);
    Serial.print(",");
    Serial.print(boton2);
    Serial.print(",");
    Serial.println(luz);

    x1Anterior = x1;
    y1Anterior = y1;
    x2Anterior = x2;
    y2Anterior = y2;
    luzAnterior = luz;
    boton1Anterior = boton1;
    boton2Anterior = boton2;
    ultimoEnvio = millis();
  }

  delay(20);
}