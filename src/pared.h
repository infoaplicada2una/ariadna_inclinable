#pragma once

#include "ofMain.h"
#include "ofxBox2d.h"

class Pared : public ofxBox2dEdge
{
public:
  void setup(ofxBox2d &box2d, ofVec2f centro, ofPolyline linea);
  void update(ofVec2f posicionMasa, float radioLuz, float luzAntorcha);
  void draw(ofColor color, float destello, float radioOnda);

  void setContactoMasa(bool tocada);

private:
  // Cada punto de la pared tiene su propia luz
  vector<float> m_memoria;  // resto que queda de luz.
  vector<float> m_luz;
  bool m_contactoMasa;
};
