#include "anillo.h"

//////// SETUP /////////////////////////////////////////////////////////////////////////////////////////////////
void Anillo::setup(ofxBox2d &box2d, ofVec2f centro, float radio, vector<ofPolyline> paredes)
{
  m_radio = radio;

  for (int i = 0; i < paredes.size(); i++)
  {
	m_paredes.push_back(make_shared<Pared>());
	m_paredes.back()->setup(box2d, centro, paredes[i]);
  }
}

//////// UPDATE /////////////////////////////////////////////////////////////////////////////////////////////////
void Anillo::update(ofVec2f posicionMasa, float radioLuz, float luzAntorcha)
{
  for (auto &pared : m_paredes) pared->update(posicionMasa, radioLuz, luzAntorcha);
}

//////// DRAW /////////////////////////////////////////////////////////////////////////////////////////////////
void Anillo::draw(bool activo, float destello, float radioOnda)
{
  ofColor color;
  if (activo) color.set(255, 150, 190);
  else color.set(255, 225, 235);

  ofPushStyle();
  ofSetLineWidth(2);
  for (auto &pared : m_paredes) pared->draw(color, destello, radioOnda);
  ofPopStyle();
}

//////// ACCIONES /////////////////////////////////////////////////////////////////////////////////////////////////
void Anillo::girar(float velocidad)
{
  for (auto &pared : m_paredes) pared->body->SetAngularVelocity(velocidad);
}

float Anillo::getRadio()
{
  return m_radio;
}

void Anillo::destroy()
{
  for (auto &pared : m_paredes) pared->destroy();
  m_paredes.clear();
}
