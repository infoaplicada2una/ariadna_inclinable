#include "oraculo.h"

//////// SETUP /////////////////////////////////////////////////////////////////////////////////////////////////
void Oraculo::setup()
{
  m_listo = false;
  m_pidiendo = 0;
  m_cadena = 0;
  m_intentos = 0;
  m_nuevas.assign(10, "");

  ofJson conexion = ofLoadJson("ia/connection.json");
  m_recetas = ofLoadJson("ia/recetas.json");
  m_prompt = ofBufferFromFile("ia/system-prompt.txt").getText();

 // frases fijas
  if (conexion.empty() || m_recetas["circulos"].size() != 9 || m_prompt == "")
  {
	ofLogError() << "Oráculo: faltan archivos en bin/data/ia";
	return;
  }

  m_modelo = conexion["model"].get<string>();
  m_temperatura = conexion["temperatura"].get<float>();

  ofAddListener(m_llm.response, this, &Oraculo::llegoRespuesta);
  ofAddListener(m_llm.error, this, &Oraculo::fallo);
  m_llm.setup(conexion["ollama_url"].get<string>());

  m_listo = true;
}

//////// UPDATE /////////////////////////////////////////////////////////////////////////////////////////////////
void Oraculo::update()
{
  m_llm.update();
}

void Oraculo::cerrar()
{
  m_llm.close();
  ofRemoveListener(m_llm.response, this, &Oraculo::llegoRespuesta);
  ofRemoveListener(m_llm.error, this, &Oraculo::fallo);
}

//////// PEDIDO /////////////////////////////////////////////////////////////////////////////////////////////////
void Oraculo::pedirCirculo(int zona)
{
  if (!m_listo) return;

  ofJson circulo = m_recetas["circulos"][zona - 1];
  ofJson recetas = circulo["recetas"];

  // hasta 3 recetas distintas, en orden al azar
  vector<int> orden;
  for (int i = 0; i < recetas.size(); i++) orden.push_back(i);
  ofRandomize(orden);
  int cantidad = std::min(3, (int)orden.size());

  vector<ofJson> opciones;
  for (int i = 0; i < cantidad; i++) opciones.push_back(armarOpcion(circulo, recetas[orden[i]]));

  string mensaje = "Círculo: " + circulo["circulo"].get<string>() + ". Lo que pasa: " + circulo["lugar"].get<string>() + ".\n";
  mensaje += "Opciones:\n";
  for (int i = 0; i < opciones.size(); i++)
  {
	mensaje += ofToString(i + 1) + ". \"" + opciones[i]["nucleo"].get<string>() + "\" : \"" + opciones[i]["definicion"].get<string>() + "\"\n";
  }
  mensaje += "Palabra prohibida: " + circulo["respuesta"].get<string>() + ".";

  ofJson esquema = {
	{"type", "object"},
	{"properties", {
	  {"nucleo", {{"type", "integer"}}},
	  {"superficie", {{"type", "string"}}}
	}},
	{"required", ofJson::array({"nucleo", "superficie"})}
  };

  ofJson pedido = {
	{"model", m_modelo},
	{"stream", false},
	{"format", esquema},
	{"options", {{"temperature", m_temperatura}, {"num_predict", 80}}},
	{"messages", ofJson::array({
	  {{"role", "system"}, {"content", m_prompt}},
	  {{"role", "user"}, {"content", mensaje}}
	})}
  };

  if (m_llm.chat(pedido))
  {
	m_pidiendo = zona;
	m_opciones = opciones;
	m_prohibida = circulo["respuesta"].get<string>();
	ofLog() << "Oráculo pide círculo " << zona << "\n" << mensaje;
  }
  else ofLog() << "Oráculo ocupado";
}

ofJson Oraculo::armarOpcion(ofJson circulo, ofJson receta)
{
  string mecanismo = receta["mecanismo"].get<string>();
  ofJson piezas = receta["piezas"];

  string indicador = "";
  ofJson indicadores = m_recetas["indicadores"][mecanismo];
  if (indicadores.size() > 0) indicador = indicadores[(int)ofRandom(indicadores.size())].get<string>();

  ofJson definiciones = circulo["definiciones"];
  string definicion = definiciones[(int)ofRandom(definiciones.size())].get<string>();

  string nucleo = piezas[0].get<string>();

  if (mecanismo == "charada")
  {
	if (indicador != "") nucleo += " " + indicador;
	nucleo += " " + piezas[1].get<string>();
  }
  else
  {
	if (indicador != "") nucleo += " " + indicador;
  }

  if (mecanismo == "doble") definicion = piezas[1].get<string>();

  return {{"mecanismo", mecanismo}, {"nucleo", nucleo}, {"definicion", definicion}, {"piezas", piezas}};
}

//////// RESPUESTA /////////////////////////////////////////////////////////////////////////////////////////////////
void Oraculo::llegoRespuesta(ofJson &evento)
{
  string texto = evento["body"]["message"]["content"].get<string>();

  ofJson datos = ofJson::parse(texto, nullptr, false);
  string problema = revisar(datos);

  if (problema == "")
  {
	ofJson opcion = m_opciones[datos["nucleo"].get<int>() - 1];

	string superficie = ofTrim(datos["superficie"].get<string>());
	while (superficie != "" && ofIsStringInString(".,:;", superficie.substr(superficie.size() - 1))) superficie.pop_back();

	if (superficie[0] >= 'a' && superficie[0] <= 'z') superficie[0] -= 32;

	vector<string> separadores = {": ", "; ", ", "};
	string separador = separadores[(int)ofRandom(separadores.size())];

	m_nuevas[m_pidiendo] = superficie + ", " + opcion["nucleo"].get<string>() + separador + opcion["definicion"].get<string>() + ".";
	ofLog() << "Oráculo, círculo " << m_pidiendo << " ACEPTADA (" << opcion["mecanismo"].get<string>() << "): " << m_nuevas[m_pidiendo];
  }
  else ofLog() << "Oráculo, círculo " << m_pidiendo << " RECHAZADA (" << problema << "): " << texto;

	int zona = m_pidiendo;
	m_pidiendo = 0;
	seguirCadena(zona, problema == "");
}

void Oraculo::fallo(string &mensaje)
{
  ofLogError() << "Oráculo: " << mensaje;
	int zona = m_pidiendo;
	m_pidiendo = 0;
	seguirCadena(zona, false);
}

void Oraculo::pedirDescenso()
{
  m_nuevas.assign(10, "");
  m_cadena = 1;
  m_intentos = 0;
  pedirCirculo(1);
}

void Oraculo::seguirCadena(int zonaPedida, bool acepto)
{
  if (m_cadena == 0) return;

  if (zonaPedida == m_cadena)
  {
	m_intentos++;
	if (acepto || m_intentos >= 3)
	{
	  m_cadena++;
	  m_intentos = 0;
	}
  }

  if (m_cadena > 9)
  {
	m_cadena = 0;
	ofLog() << "Oráculo: descenso completo";
	return;
  }

  pedirCirculo(m_cadena);
}

string Oraculo::frase(int zona, string fraseFija)
{
  if (zona < 1 || zona > 9 || m_nuevas[zona] == "") return fraseFija;
  return m_nuevas[zona];
}

//////// CONTRATO /////////////////////////////////////////////////////////////////////////////////////////////////

string Oraculo::revisar(ofJson datos)
{
  if (datos.is_discarded() || !datos.is_object()) return "no es JSON";
  if (datos.size() != 2) return "tiene que traer solo nucleo y superficie";

  if (!datos.contains("nucleo") || !datos["nucleo"].is_number_integer()) return "falta el número de núcleo";
  int elegido = datos["nucleo"].get<int>();
  if (elegido < 1 || elegido > m_opciones.size()) return "núcleo fuera de las opciones";

  if (!datos.contains("superficie") || !datos["superficie"].is_string()) return "falta la superficie";
  string superficie = datos["superficie"].get<string>();

  int largo = ofUTF8Length(superficie);
  if (largo < 10 || largo > 65) return "largo " + ofToString(largo);

	for (unsigned char letra : superficie)
	  {
		if (letra < 32 || letra == '{' || letra == '}') return "caracter raro";
	  }

	  if (tieneLaPalabra(superficie, m_prohibida)) return "dice la respuesta";

	  vector<string> prohibidas = {"nucleo", "superficie", "circulo", "opcion"};
	  for (auto &palabra : prohibidas)
	  {
		if (tieneLaPalabra(superficie, palabra)) return "usa \"" + palabra + "\"";
	  }

	  for (auto &opcion : m_opciones)
	  {
		if (tieneLaPalabra(superficie, opcion["nucleo"].get<string>())) return "repite un núcleo";
		for (auto &pieza : opcion["piezas"])
		{
		  if (tieneLaPalabra(superficie, pieza.get<string>())) return "usa la pieza \"" + pieza.get<string>() + "\"";
		}
	  }

	  return "";
	}
string Oraculo::limpiar(string texto)
{
  texto = ofToLower(texto);

  vector<string> con = {"á", "é", "í", "ó", "ú", "ü", "Á", "É", "Í", "Ó", "Ú"};
  vector<string> sin = {"a", "e", "i", "o", "u", "u", "a", "e", "i", "o", "u"};
  for (int i = 0; i < con.size(); i++) ofStringReplace(texto, con[i], sin[i]);

  vector<string> signos = {",", ".", ":", ";", "!", "¡", "?", "¿", "\"", "—", "-"};
  for (auto &signo : signos) ofStringReplace(texto, signo, " ");

  while (ofIsStringInString(texto, "  ")) ofStringReplace(texto, "  ", " ");

  return " " + texto + " ";
}

bool Oraculo::tieneLaPalabra(string texto, string palabra)
{
  return ofIsStringInString(limpiar(texto), limpiar(palabra));
}
