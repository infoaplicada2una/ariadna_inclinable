#include "pared.h"

//////// SETUP /////////////////////////////////////////////////////////////////////////////////////////////////
void Pared::setup(ofxBox2d &box2d, ofVec2f centro, ofPolyline linea)
{
  addVertexes(linea);
  setPhysics(0, 0, 0.3);
  create(box2d.getWorld());

  setPosition(centro.x, centro.y);


  body->SetType(b2_kinematicBody);// cinemático: no le afecta la gravedad a las paredes pero pueden girar y empujar a la masa

  name = "pared";
  setData(this);

  m_memoria.assign(size(), 0);
  m_luz.assign(size(), 0);
  m_contactoMasa = false;
}

//////// UPDATE /////////////////////////////////////////////////////////////////////////////////////////////////
void Pared::update(ofVec2f posicionMasa, float radioLuz, float luzAntorcha)
{
  ofVec2f posicion = getPosition();
  float angulo = ofDegToRad(getRotation());
  vector<ofDefaultVertexType> &puntos = getVertices();

  float brilloContacto = 0.25 + 0.75 * luzAntorcha; // a oscuras el tacto apenas deja brillo. con la antorcha, lo tocado queda encendido

  for (int i = 0; i < puntos.size(); i++)
  {
	// el punto en la pantalla: girado según el anillo y movido al centro
	float x = puntos[i].x * cos(angulo) - puntos[i].y * sin(angulo);
	float y = puntos[i].x * sin(angulo) + puntos[i].y * cos(angulo);
	float distanciaMasa = ofDist(posicion.x + x, posicion.y + y, posicionMasa.x, posicionMasa.y);

	// mientras la masa la toca, solo los puntos muy cercanos quedan marcados
	if (m_contactoMasa && distanciaMasa < 25) m_memoria[i] = std::max(m_memoria[i], brilloContacto);
	else m_memoria[i] = std::max(0.0f, m_memoria[i] - 0.003f);

	float luzMasa = ofClamp(1 - distanciaMasa / radioLuz, 0, 1);

	m_luz[i] = std::max(m_memoria[i], luzMasa);
  }
}

//////// DRAW /////////////////////////////////////////////////////////////////////////////////////////////////
void Pared::draw(ofColor color, float destello, float radioOnda)
{
  ofMesh trazo;
  trazo.setMode(OF_PRIMITIVE_LINE_STRIP);

  vector<ofDefaultVertexType> &puntos = getVertices();
  for (int i = 0; i < puntos.size(); i++)
  {
	float distanciaAlCentro = glm::length(glm::vec2(puntos[i].x, puntos[i].y));
	float luzEpopteia = destello * ofClamp((radioOnda - distanciaAlCentro) / 40, 0, 1);
	float alfa = std::max(m_luz[i], luzEpopteia);
	trazo.addVertex(puntos[i]);
	trazo.addColor(ofColor(color, alfa * 255));
  }

  ofPushMatrix();
  ofTranslate(getPosition());
  ofRotateDeg(getRotation());
  trazo.draw();
  ofPopMatrix();
}

//////// DETECCIÓN  /////////////////////////////////////////////////////////////////////////////////////////////////
void Pared::setContactoMasa(bool tocada)
{
  m_contactoMasa = tocada;
}
