#include "masa.h"

//*************************************************************************
void Masa::setup(ofxBox2d &box2d, float x, float y)
{
  setPhysics(1, 0.2, 0.3);
  ofxBox2dCircle::setup(box2d.getWorld(), x, y, 10);
  name = "masa";
  setData(this);

  m_esperanza = 1;
}

//////// DRAW /////////////////////////////////////////////////////////////////////////////////////////////////
void Masa::draw()
{
  ofColor rosa(255, 200, 220);
  ofColor gris(110, 110, 120);
	
 //Color esperanza
  ofSetColor(gris.getLerped(rosa, m_esperanza));
  ofDrawCircle(getPosition(), getRadius());
}

//////// ACCIONES /////////////////////////////////////////////////////////////////////////////////////////////////

void Masa::dibujarRastro()
{
  ofMesh trazo;
  trazo.setMode(OF_PRIMITIVE_LINE_STRIP);

  for (int i = 0; i < m_rastro.size(); i++)
  {
	float edad = (float)i / m_rastro.size();
	trazo.addVertex(glm::vec3(m_rastro[i].x, m_rastro[i].y, 0));
	trazo.addColor(ofColor(255, 200, 220, 15 + edad * 60));
  }

  ofPushStyle();
  ofSetLineWidth(3);
  trazo.draw();
  ofPopStyle();
}

void Masa::actualizarRastro()
{
  ofVec2f posicion = getPosition();

  if (m_rastro.size() == 0 || m_rastro.back().distance(posicion) > 4)
  {
	m_rastro.push_back(posicion);
  }
  if (m_rastro.size() > 3000) m_rastro.erase(m_rastro.begin());
}

void Masa::borrarRastro()
{
  m_rastro.clear();
}

void Masa::cambiarEsperanza(float cantidad)
{
  m_esperanza = ofClamp(m_esperanza + cantidad, 0, 1);
}

void Masa::recuperarHasta(float tope, float cantidad)
{
  if (m_esperanza < tope) m_esperanza = std::min(tope, m_esperanza + cantidad);
}
