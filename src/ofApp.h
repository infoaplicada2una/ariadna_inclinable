#pragma once

#include "ofMain.h"
#include "ofxBox2d.h"

#include "masa.h"
#include "anillo.h"
#include "laberinto.h"
#include "serpiente.h"
#include "peso.h"
#include "rio.h"
#include "oraculo.h"

class ofApp : public ofBaseApp
{

public:


  void setup();
  void update();
  void draw();

  void keyPressed(int key);
  void keyReleased(int key);
	
  void dibujarInicio();
  void reiniciar();
	
  void exit();

  void contactStart(ofxBox2dContactArgs &e);
  void contactEnd(ofxBox2dContactArgs &e);
  ofxBox2dBaseShape *conQueChocaLaMasa(ofxBox2dContactArgs &e);

  ofxBox2d box2d;

 //////// CONTROLES /////////////////////////////////////////////////////////////////////////////////////////////////

  ofVec2f movimientoJ1; // flechas
  ofVec2f movimientoJ2; // A, D, W

  bool botonJ1; // Espacio
  bool botonJ2; // P
  bool linterna;   // fotorresistencia o tecla w
	
  bool botonReinicio;
	
 ////// JUEGO CON TRANSDUCTORES ///////
  bool usarArduino;   // tecla t alterna entre arduino y teclado
  void leerArduino();
  ofSerial serial;
  bool arduinoConectado;
  string lineaArduino;   // lo que va llegando hasta el salto de línea
  int umbralLuz;         // desde cuánta luz se prende la antorcha
	   

  //////// JUGADOR 1 ///////////
  void soltarEsfuerzo();

  Masa masa;
  ofVec2f inclinacion;
  ofVec2f inclinacionObjetivo;


  bool esfuerzoAnterior;
  bool cargando;
  float carga;
  float radioLuzPropia;

 //////// JUGADOR 2 //////////////

  void actualizarAntorcha();
  void dibujarAceite();

  int giro;
  int anilloActivo;
 
  bool antorchaEncendida;
  float luzAntorcha;
  float aceite;
  float radioAntorcha;
  float radioLuz;

  bool conteniendo; // Tecla p. Sostiene el viento, el rio o las álas.

  //////// ZONAS/CÍRCULOS /////////////////////////////////////////////////////////////////////////////////////////////////
	
  // ARMADO DEL LABERINTO.

   void armarAnillos();
   int anilloDebajo();

   Laberinto laberinto;
   float caracter;
   float vueltas;
   float puertas;
	 
   vector<shared_ptr<Anillo>> anillos;

   ofVec2f centro;
   vector<float> radios;
   float atraccionCentro;
	
 // ZONAS.
  int zonaDeLaMasa();
  void cambiarDeZona();
  void aplicarZona();

  int zona;
  int zonaAnterior;

  ofVec2f inicio;  // Circulo 0
	
  float empaste;  // Circulo 3
	
  void armarAvariciaC4(); // Circulo 4
  void limpiarAvariciaC4();
  vector<shared_ptr<Peso>> pesos;
  bool avariciaArmada;

  Rio rio; // Circulo 7
  int sentidoCorriente;

  void armarFraudeC8(); // Círculo 8
  void limpiarFraudeC8();
  vector<shared_ptr<Serpiente>> serpientes;
  bool fraudeArmado;

  float batidoVientoC9 (); // Círculo 9
  void dibujarVientoC9();

  void atravesarCentro(); // Final.

  ofxBox2dCircle centroSensor;
  bool llegoAlCentro;
  bool enEpopteia;
  float tiempoEpopteia;
  ofVec2f direccionPasaje;
  float destello;
  float radioOnda;
	
	
//////// SONIDO /////////////////////////////////////////////////////////////////////////////////////////////////

   void actualizarSonido();

   ofSoundPlayer sonidoFondo;
   ofSoundPlayer sonidoAntorcha;
   ofSoundPlayer sonidoPiedra;
   float ultimoGolpe;   // cuándo sonó la última piedra, para que no suene encimada
	
   ofSoundPlayer sonidoEpopteia;
   bool yaSonoEpopteia = false;
	
//////// TEXTOS /////////////////////////////////////////////////////////////////////////////////////////////////

  void dibujarTexto();

  vector<string> titulos;
  vector<string> frases;
  vector<string> respuestas;
  vector<string> partirFrase(string frase);
  string fraseActual;
  string respuestaAnterior;
  ofTrueTypeFont fuente;
  ofTrueTypeFont fuenteFrase;
  ofTrueTypeFont fuenteTitulo;
  bool pantallaInicio;
  int zonaMasProfunda;
  int textoActual;
  float tiempoTexto;
	
Oraculo oraculo;
};
