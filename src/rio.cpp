#include "rio.h"

//////// SETUP /////////////////////////////////////////////////////////////////////////////////////////////////
void Rio::setup(ofVec2f centro, float radioAfuera, float radioAdentro)
{
  m_centro = centro;
  m_sentido = 1;
  m_angulos.clear();
  m_radios.clear();

  for (int i = 0; i < 150; i++)
  {
	m_angulos.push_back(ofRandom(TWO_PI));
	m_radios.push_back(ofRandom(radioAdentro + 4, radioAfuera - 4));
  }
}

//////// UPDATE /////////////////////////////////////////////////////////////////////////////////////////////////
void Rio::update(int sentido, float velocidad)
{
  float dt = ofGetLastFrameTime();
  m_sentido = sentido;

  for (int i = 0; i < m_angulos.size(); i++)
  {
	float propia = 0.7 + 0.6 * ofNoise(i * 0.3);
	m_angulos[i] += sentido * velocidad * propia * dt;
  }
}

//////// DRAW /////////////////////////////////////////////////////////////////////////////////////////////////
void Rio::draw(ofVec2f posicionMasa, float radioLuz)
{
  ofPushStyle();
  ofSetLineWidth(2);

  for (int i = 0; i < m_angulos.size(); i++)
  {
	float a = m_angulos[i];
	float r = m_radios[i];
	ofVec2f punta = m_centro + ofVec2f(cos(a), sin(a)) * r;
	float atras = a - 0.05 * m_sentido;
	ofVec2f cola = m_centro + ofVec2f(cos(atras), sin(atras)) * r;


	float luz = ofClamp(1 - posicionMasa.distance(punta) / radioLuz, 0, 1);
	float alfa = std::max(0.12f, luz);

	ofSetColor(200, 30, 50, alfa * 255);
	ofDrawLine(cola, punta);
  }

  ofPopStyle();
}
