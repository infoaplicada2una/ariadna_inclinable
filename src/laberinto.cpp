#include "laberinto.h"

//////// SETUP /////////////////////////////////////////////////////////////////////////////////////////////////
void Laberinto::setup(vector<float> radios, int anillosSimples)
{
  m_radios = radios;
  m_anillosSimples = anillosSimples;
  m_ultimaFila = m_radios.size() - 2;

  armarGrilla();
}

//////// GRILLA /////////////////////////////////////////////////////////////////////////////////////////////////

void Laberinto::armarGrilla()
{
  int total = 0;

  for (int f = m_anillosSimples; f <= m_ultimaFila; f++)
  {
	float radioMedio = (m_radios[f] + m_radios[f + 1]) / 2;
	int cantidad = round(TWO_PI * radioMedio / 50);

	m_inicioFila.push_back(total);
	m_cantidadPorFila.push_back(cantidad);

	for (int i = 0; i < cantidad; i++)
	{
	  m_filaDe.push_back(f);
	  m_indiceDe.push_back(i);
	}
	total += cantidad;
  }

  m_centroId = total;
  m_filaDe.push_back(m_ultimaFila + 1);
  m_indiceDe.push_back(0);

  m_conexiones.resize(total + 1);
}

//////// CALCULOS DE ARMADO DE GRILLA /////////////////////////////////////////////////////////////////////////////////////////////////

int Laberinto::celdaEn(int fila, int indice)
{
  int g = fila - m_anillosSimples;
  int cantidad = m_cantidadPorFila[g];
  indice = (indice % cantidad + cantidad) % cantidad;
  return m_inicioFila[g] + indice;
}


float Laberinto::anguloInicio(int celda)
{
  if (celda == m_centroId) return 0;
  int g = m_filaDe[celda] - m_anillosSimples;
  return m_indiceDe[celda] * TWO_PI / m_cantidadPorFila[g];
}


float Laberinto::anguloFin(int celda)
{
  if (celda == m_centroId) return TWO_PI;
  int g = m_filaDe[celda] - m_anillosSimples;
  return (m_indiceDe[celda] + 1) * TWO_PI / m_cantidadPorFila[g];
}


// cuánto arco comparten dos celdas de pasillos vecinos, en píxeles
float Laberinto::solapamiento(int a, int b, float radio)
{
  float desde = std::max(anguloInicio(a), anguloInicio(b));
  float hasta = std::min(anguloFin(a), anguloFin(b));
  return std::max(0.0f, hasta - desde) * radio;
}

bool Laberinto::estanConectadas(int a, int b)
{
  return ofContains(m_conexiones[a], b);
}

//////// CONEXIÓNES / GROOWING TREE /////////////////////////////////////////////////////////////////////////////////////////////////

void Laberinto::generar(float caracter, float vueltas, float puertas)
{
  for (int i = 0; i < m_conexiones.size(); i++) m_conexiones[i].clear();

  vector<bool> visitada(m_conexiones.size(), false);
  vector<int> activas;

  //laberinto crece desde abajo hacia afuera
  activas.push_back(m_centroId);
  visitada[m_centroId] = true;

  while (activas.size() > 0)
  {
	// caracter cerca de 1: elige la última (serpiente). cerca de 0: cualquiera (raíz)
	int k;
	if (ofRandom(1) < caracter) k = activas.size() - 1;
	else k = (int)ofRandom(activas.size());

	int celda = activas[k];

	// las libres, separadas en las del mismo pasillo y las de arriba o abajo
	vector<int> libres;
	vector<int> delMismoPasillo;
	for (int v : vecinas(celda))
	{
	  if (visitada[v]) continue;
	  libres.push_back(v);
	  if (m_filaDe[v] == m_filaDe[celda]) delMismoPasillo.push_back(v);
	}

	if (libres.size() == 0)
	{
	  activas.erase(activas.begin() + k);
	  continue;
	}

	int nueva;
	if (delMismoPasillo.size() > 0 && ofRandom(1) > puertas) nueva = delMismoPasillo[(int)ofRandom(delMismoPasillo.size())];
	else nueva = libres[(int)ofRandom(libres.size())];

	m_conexiones[celda].push_back(nueva);
	m_conexiones[nueva].push_back(celda);
	visitada[nueva] = true;
	activas.push_back(nueva);
  }

  abrirVueltas(vueltas);

  // los arcos simples tienen una sola abertura. el de afuera abre arriba a la izquierda
  m_aberturasSimples.clear();
  for (int a = 0; a <= m_anillosSimples; a++)
  {
	if (a == 0) m_aberturasSimples.push_back(ofDegToRad(225));
	else m_aberturasSimples.push_back(ofRandom(TWO_PI));
  }
}

//////// VUELTAS/BUCLES /////////////////////////////////////////////////////////////////////////////////////////////////
void Laberinto::abrirVueltas(float vueltas)
{
  int cantidadFilas = m_ultimaFila - m_anillosSimples + 1;

  for (int c = 0; c < m_centroId; c++)
  {
	if (m_conexiones[c].size() != 1) continue;

	float profundidad = (float)(m_filaDe[c] - m_anillosSimples + 1) / cantidadFilas;
	if (ofRandom(1) > vueltas * profundidad * profundidad) continue;

	vector<int> cerradas;
	vector<int> otrosCallejones;
	for (int v : vecinas(c))
	{
	  if (estanConectadas(c, v)) continue;
	  cerradas.push_back(v);
	  if (m_conexiones[v].size() == 1) otrosCallejones.push_back(v);
	}

	if (cerradas.size() == 0) continue;

	int otra;
	if (otrosCallejones.size() > 0) otra = otrosCallejones[(int)ofRandom(otrosCallejones.size())];
	else otra = cerradas[(int)ofRandom(cerradas.size())];

	m_conexiones[c].push_back(otra);
	m_conexiones[otra].push_back(c);
  }
}

//////// PAREDES /////////////////////////////////////////////////////////////////////////////////////////////////
vector<ofPolyline> Laberinto::paredesDelAnillo(int k)
{
  vector<ofPolyline> paredes;
  float r = m_radios[k];

  // el arco
  if (k <= m_anillosSimples)
  {
	vector<float> huecos;
	huecos.push_back(m_aberturasSimples[k]);
	agregarArcoConHuecos(paredes, r, huecos, 20 / r);
  }
  else
  {
	  vector<float> huecos;
	int g = k - 1 - m_anillosSimples;

	for (int j = 0; j < m_cantidadPorFila[g]; j++)
	{
	  int c = m_inicioFila[g] + j;
	  for (int otra : m_conexiones[c])
	  {
		if (m_filaDe[otra] != k) continue;
		float desde = std::max(anguloInicio(c), anguloInicio(otra));
		float hasta = std::min(anguloFin(c), anguloFin(otra));
		huecos.push_back((desde + hasta) / 2);
	  }
	}
	agregarArcoConHuecos(paredes, r, huecos, 16 / r);
  }

  // las paredes radiales del pasillo de abajo, si ese pasillo es parte del laberinto
  if (k >= m_anillosSimples && k <= m_ultimaFila)
  {
	int g = k - m_anillosSimples;
	float rAbajo = m_radios[k + 1];

	for (int j = 0; j < m_cantidadPorFila[g]; j++)
	{
	  int c = m_inicioFila[g] + j;
	  if (estanConectadas(c, celdaEn(k, j - 1))) continue;

	  float a = anguloInicio(c);
	  ofPolyline linea;
	  linea.addVertex(cos(a) * r, sin(a) * r);
	  linea.addVertex(cos(a) * rAbajo, sin(a) * rAbajo);
	  paredes.push_back(linea);
	}
  }

  return paredes;
}

void Laberinto::agregarArcoConHuecos(vector<ofPolyline> &paredes, float radio, vector<float> huecos, float mediaAbertura)
{
  if (huecos.size() == 0)
  {
	ofPolyline linea;
	linea.arc(glm::vec3(0, 0, 0), radio, radio, 0, 360, 120);
	paredes.push_back(linea);
	return;
  }

  sort(huecos.begin(), huecos.end());

  for (int i = 0; i < huecos.size(); i++)
  {
	float desde = huecos[i] + mediaAbertura;
	float hasta;
	if (i + 1 < huecos.size()) hasta = huecos[i + 1] - mediaAbertura;
	else hasta = huecos[0] + TWO_PI - mediaAbertura;

	if (hasta <= desde) continue;

	ofPolyline linea;
	linea.arc(glm::vec3(0, 0, 0), radio, radio, ofRadToDeg(desde), ofRadToDeg(hasta), 120);
	paredes.push_back(linea);
  }
}

vector<int> Laberinto::vecinas(int celda)
{
  vector<int> resultado;

  if (celda == m_centroId)
  {
	int g = m_ultimaFila - m_anillosSimples;
	for (int i = 0; i < m_cantidadPorFila[g]; i++) resultado.push_back(m_inicioFila[g] + i);
	return resultado;
  }

  int f = m_filaDe[celda];
  int i = m_indiceDe[celda];

  // a los costados, en el mismo pasillo
  resultado.push_back(celdaEn(f, i + 1));
  resultado.push_back(celdaEn(f, i - 1));

  if (f > m_anillosSimples)
  {
	int g = f - 1 - m_anillosSimples;
	for (int j = 0; j < m_cantidadPorFila[g]; j++)
	{
	  int otra = m_inicioFila[g] + j;
	  if (solapamiento(celda, otra, m_radios[f]) >= 36) resultado.push_back(otra);
	}
  }

  if (f < m_ultimaFila)
  {
	int g = f + 1 - m_anillosSimples;
	for (int j = 0; j < m_cantidadPorFila[g]; j++)
	{
	  int otra = m_inicioFila[g] + j;
	  if (solapamiento(celda, otra, m_radios[f + 1]) >= 36) resultado.push_back(otra);
	}
  }
  else
  {
	resultado.push_back(m_centroId);
  }

  return resultado;
}


