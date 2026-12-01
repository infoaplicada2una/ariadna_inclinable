#pragma once

#include "ofMain.h"
#include "ofxLocalAI.h"

class Oraculo
{
public:
	void setup();
	void update();
	void cerrar();

	void pedirCirculo(int zona);
	void pedirDescenso();
	string frase(int zona, string fraseFija);

private:
	void llegoRespuesta(ofJson &evento);
	void fallo(string &mensaje);
	void seguirCadena(int zonaPedida, bool acepto);

	ofJson armarOpcion(ofJson circulo, ofJson receta);

	// contrato
	string revisar(ofJson datos);
	string limpiar(string texto);
	bool tieneLaPalabra(string texto, string palabra);

	ofxLocalAI m_llm;
	bool m_listo;

	string m_modelo;
	float m_temperatura;
	string m_prompt;
	ofJson m_recetas;

	int m_pidiendo;
	int m_cadena;
	int m_intentos;
	vector<ofJson> m_opciones;
	string m_prohibida;
	vector<string> m_nuevas;
};
