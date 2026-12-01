#pragma once

#include "ofMain.h"
#include "ofxBox2d.h"

// C4: pesos que ruedan por el pasillo, unos para cada lado, y se chocan entre sí
class Peso : public ofxBox2dCircle
{
public:
  void setup(ofxBox2d &box2d, float x, float y, ofVec2f centro, float radioPasillo, int sentido);
  void update();
  void draw(ofVec2f posicionMasa, float radioLuz);

private:
  ofVec2f m_centro;
  float m_radioPasillo;
  int m_sentido;

};
