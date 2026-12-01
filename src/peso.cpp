#include "peso.h"

//////// SETUP /////////////////////////////////////////////////////////////////////////////////////////////////
void Peso::setup(ofxBox2d &box2d, float x, float y, ofVec2f centro, float radioPasillo, int sentido)
{
  setPhysics(1.2, 0.3, 0.2);
  ofxBox2dCircle::setup(box2d.getWorld(), x, y, 13);
  name = "peso";
  setData(this);

  body->SetGravityScale(0);
  body->SetLinearDamping(1);

  m_centro = centro;
  m_radioPasillo = radioPasillo;
  m_sentido = sentido;
}

//////// UPDATE /////////////////////////////////////////////////////////////////////////////////////////////////
void Peso::update()
{
  ofVec2f desdeCentro = ofVec2f(getPosition()) - m_centro; // flecha del centro al peso.
  float distancia = desdeCentro.length();
  desdeCentro.normalize();

  ofVec2f direcciónVuelta (-desdeCentro.y, desdeCentro.x);
  addForce(direcciónVuelta * m_sentido, 2);

  addForce(-desdeCentro, (distancia - m_radioPasillo) * 0.05);
}

//////// DRAW /////////////////////////////////////////////////////////////////////////////////////////////////
void Peso::draw(ofVec2f posicionMasa, float radioLuz)
{
  float distancia = posicionMasa.distance(getPosition());
  float luz = ofClamp(1 - distancia / radioLuz, 0, 1);

  
  ofColor blanco(255, 255, 255);
  ofColor naranja(255, 190, 130);
  ofColor color = blanco.getLerped(naranja, luz);
  float alfa = std::max(0.07f, luz);

  ofSetColor(color, alfa * 255);
  ofDrawCircle(getPosition(), getRadius());
}
