#pragma once

#include "ofMain.h"

// C7: el río de sangre que corre por el pasillo. es solo dibujo.
class Rio
{
public:
  void setup(ofVec2f centro, float radioAfuera, float radioAdentro);
  void update(int sentido, float velocidad);
  void draw(ofVec2f posicionMasa, float radioLuz);

private:
  ofVec2f m_centro;
  vector<float> m_angulos;
  vector<float> m_radios;   
  int m_sentido;
};
