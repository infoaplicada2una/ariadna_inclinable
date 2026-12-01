#pragma once

#include "ofMain.h"
#include "ofxBox2d.h"
#include "pared.h"

// Anillo toma el vector de líneas de laberinto, agrupa las líneas, las convierte en paredes y les asigna una velocidad para poder moverlas. 
class Anillo
{
public:
  void setup(ofxBox2d &box2d, ofVec2f centro, float radio, vector<ofPolyline> paredes);
  void update(ofVec2f posicionMasa, float radioLuz, float luzAntorcha);
  void girar(float velocidad);
  void draw(bool activo, float destello, float radioOnda);
  void destroy();
  float getRadio();

private:
  vector<shared_ptr<Pared>> m_paredes;
  float m_radio;
};
