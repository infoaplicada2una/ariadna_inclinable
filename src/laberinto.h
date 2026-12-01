#pragma once

#include "ofMain.h"

class Laberinto
{
public:
  // ofApp
  void setup(vector<float> radios, int anillosSimples);
  void generar(float caracter, float vueltas, float puertas);
  vector<ofPolyline> paredesDelAnillo(int k);
  bool estanConectadas(int a, int b);

private:
  //////// GRILLA /////////////////////////////////////////////////////////////////////////////////////////////////
  void armarGrilla();

  vector<float> m_radios;
  int m_anillosSimples;
  int m_ultimaFila;

  vector<int> m_cantidadPorFila;
  vector<int> m_inicioFila;
  vector<int> m_filaDe;
  vector<int> m_indiceDe;
  int m_centroId;

  //////// CÁLCULOS DE LA GRILLA /////////////////////////////////////////////////////////////////////////////////////////////////
  
	int celdaEn(int fila, int indice);
  float anguloInicio(int celda);
  float anguloFin(int celda);
  float solapamiento(int a, int b, float radio);

  //////// VECINAS /////////////////////////////////////////////////////////////////////////////////////////////////
  vector<int> vecinas(int celda);

  //////// CONEXIONES Y BUCLES /////////////////////////////////////////////////////////////////////////////////////////////////
  void abrirVueltas(float vueltas);

  vector<vector<int>> m_conexiones;  // con qué celdas está conectada cada celda

  //////// PAREDES /////////////////////////////////////////////////////////////////////////////////////////////////
  void agregarArcoConHuecos(vector<ofPolyline> &paredes, float radio, vector<float> huecos, float mediaAbertura);

  vector<float> m_aberturasSimples;  
};
