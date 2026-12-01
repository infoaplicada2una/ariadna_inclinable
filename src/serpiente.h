#pragma once

#include "ofMain.h"
#include "ofxBox2d.h"

// C8: puntitos que persiguen a la masa y, al tocarla, se le pegan con un joint
class Serpiente : public ofxBox2dCircle
{
public:
  void setup(ofxBox2d &box2d, float x, float y);
  void update(ofVec2f posicionMasa);
  void draw(ofVec2f posicionMasa, float radioLuz);

  void pegarse(ofxBox2d &box2d, b2Body *cuerpoMasa);
  void soltarse();
  bool estaPegada();

 //contacto 
  bool tocoLaMasa;

private:
  ofxBox2dJoint m_junta;
  bool m_pegada;
};
