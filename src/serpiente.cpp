#include "serpiente.h"

//////// SETUP /////////////////////////////////////////////////////////////////////////////////////////////////
void Serpiente::setup(ofxBox2d &box2d, float x, float y)
{
  setPhysics(0.5, 0.1, 0.5);
  ofxBox2dCircle::setup(box2d.getWorld(), x, y, 5);
  name = "serpiente";
  setData(this);

  
  body->SetGravityScale(0);
  body->SetLinearDamping(1);

  tocoLaMasa = false;
  m_pegada = false;
}

//////// UPDATE /////////////////////////////////////////////////////////////////////////////////////////////////
void Serpiente::update(ofVec2f posicionMasa)
{
  if (m_pegada) return;

  ofVec2f direccion = posicionMasa - ofVec2f(getPosition());
  direccion.normalize();
  addForce(direccion, 0.25);
}

//////// DRAW /////////////////////////////////////////////////////////////////////////////////////////////////
void Serpiente::draw(ofVec2f posicionMasa, float radioLuz)
{
  // variables de la luz. qué tan visible estan según la luz de la masa
  float distanciaMasa = posicionMasa.distance(getPosition()); // distancia a la masa
  float luzMasa = ofClamp(1 - distanciaMasa / radioLuz, 0, 1);
  float luzSerpiente = std::max(0.07f, luzMasa);
  if (m_pegada) luzSerpiente = std::max(luzSerpiente, 0.6f);

  ofSetColor(150, 190, 255, luzSerpiente * 255);
  ofDrawCircle(getPosition(), getRadius());


	if (m_pegada)
  {
	ofSetColor(150, 190, 255, std::max(0.12f, luzMasa) * 150);
	m_junta.draw();
  }
}

//////// ACCIONES /////////////////////////////////////////////////////////////////////////////////////////////////
void Serpiente::pegarse(ofxBox2d &box2d, b2Body *cuerpoMasa)
{
  m_junta.setup(box2d.getWorld(), cuerpoMasa, body, 4, 0.5, false);
  m_junta.setLength(26);
  m_pegada = true;

  b2Filter filtro;
  filtro.maskBits = 0;
  setFilterData(filtro);
}

void Serpiente::soltarse()
{
  if (m_pegada) m_junta.destroy();
  m_pegada = false;
}

bool Serpiente::estaPegada()
{
  return m_pegada;
}
