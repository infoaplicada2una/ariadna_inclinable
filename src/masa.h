#pragma once

#include "ofMain.h"
#include "ofxBox2d.h"

class Masa : public ofxBox2dCircle
{
public:
  void setup(ofxBox2d &box2d, float x, float y);
  void draw();

  void actualizarRastro();
  void dibujarRastro();
  void borrarRastro();
	
  void cambiarEsperanza(float cantidad);
  void recuperarHasta(float tope, float cantidad);

private:
  float m_esperanza;
  vector<ofVec2f> m_rastro;
};
