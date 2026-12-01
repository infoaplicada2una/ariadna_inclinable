#include "ofApp.h"

//////// SETUP /////////////////////////////////////////////////////////////////////////////////////////////////

void ofApp::setup()
{
  ofSetFrameRate(60);
  ofSetBackgroundColor(0);

  box2d.init();
  box2d.setFPS(60);
  box2d.setGravity(0, 0);
  box2d.createBounds();
  box2d.enableEvents();

  ofAddListener(box2d.contactStartEvents, this, &ofApp::contactStart);
  ofAddListener(box2d.contactEndEvents, this, &ofApp::contactEnd);

  //// LABERINTO
  centro.set(ofGetWidth() / 2, ofGetHeight() / 2);

  float radioMayor = ofGetHeight() / 2 - 30;
  float radioMenor = 64;
  float separacion = (radioMayor - radioMenor) / 9;
  for (int i = 0; i < 10; i++) radios.push_back(radioMayor - i * separacion);

  caracter = 0.95;
  vueltas = 0.3;
  puertas = 0.1;

  laberinto.setup(radios, 2);
  laberinto.generar(caracter, vueltas, puertas);
  armarAnillos();

  // ZONAS/CIRCULOS
	zona = 0;
	zonaAnterior = 0;
	empaste = 0;
	avariciaArmada = false;

	rio.setup(centro, radios[6], radios[7]);
	sentidoCorriente = 1;

	fraudeArmado = false;

	centroSensor.setup(box2d.getWorld(), centro.x, centro.y, 30, true);
	centroSensor.name = "centro";
	centroSensor.setData(&centroSensor);

	llegoAlCentro = false;
	enEpopteia = false;
	tiempoEpopteia = 0;
	destello = 0;
	radioOnda = 0;

  atraccionCentro = 0.6;

  // CONTROLES
	movimientoJ1.set(0, 0);
	botonJ1 = false;
	
	movimientoJ2.set(0, 0);
	botonJ2 = false;
	linterna = false;
	
	botonReinicio = false;
	
 // ARDUINO
	arduinoConectado = false;
	for (auto &dispositivo : serial.getDeviceList())
	{
	  string nombre = dispositivo.getDeviceName();
	  if (ofIsStringInString(nombre, "usbmodem") || ofIsStringInString(nombre, "usbserial"))
	  {
		arduinoConectado = serial.setup(dispositivo.getDevicePath(), 115200);
		break;
	  }
	}
	usarArduino = arduinoConectado;
	lineaArduino = "";
	umbralLuz = -1;
	

  // JUGADOR 1
  inicio = centro + ofVec2f(cos(ofDegToRad(225)), sin(ofDegToRad(225))) * (radioMayor + 20);
  masa.setup(box2d, inicio.x, inicio.y);

  inclinacion.set(0, 0);
  inclinacionObjetivo.set(0, 0);
  esfuerzoAnterior = false;
  cargando = false;
  carga = 0;
  radioLuzPropia = 18;

  // JUGADOR 2
  giro = 0;
  anilloActivo = 0;
  antorchaEncendida = false;
  luzAntorcha = 0;
  aceite = 1;
  radioAntorcha = 110;
  radioLuz = radioLuzPropia;
  conteniendo = false;

  // SONIDO
  sonidoFondo.load("sonidos/fondo_montaje.wav");
  sonidoFondo.setLoop(true);
  sonidoFondo.setVolume(0.6);
  sonidoFondo.play();

  sonidoAntorcha.load("sonidos/antorcha.m4a");
  sonidoAntorcha.setLoop(true);
  sonidoAntorcha.setVolume(0);   // arranca callada, sube con la luz
  sonidoAntorcha.play();

  sonidoPiedra.load("sonidos/piedra_laberinto.wav");
  sonidoPiedra.setMultiPlay(true);   // puede sonar otra vez antes de terminar
  ultimoGolpe = 0;
	
	
  sonidoEpopteia.load("sonidos/epopteia.wav");
  sonidoEpopteia.setLoop(false);
  sonidoEpopteia.setVolume(0.8);

  // CRÍPTICOS
  titulos = {"", "limbo", "lujuria", "gula", "avaricia", "ira", "herejía", "violencia", "fraude", "traición", ""};
  frases = {"",
	"Dentro de tu desesperación, algo aguarda.",
	"Los ostentosos esconden lo que calma mi viento.",
	"Si, sin ti, me revuelco en los barros: he de porfiar.",
	"En las espesuras he de batallar desde adentro.",
	"Descocido zurcir las prendas, cruzar las manos.",
	"Se esconde lo que arde en lo que mal fabulamos.",
	"Tiresia revuelto: aguanta mi río.",
	"tras arar, y con todo revuelto, tira de lo que se te cuelga.",
	"En mi hielo, Talos revuelto: dejá ir.",
	""};
  respuestas = {"", "espera", "sostén", "insistí", "peso", "cruzado", "quema", "resistí", "cargá", "soltá", ""};

  ofTrueTypeFontSettings ajustes("fuente/spacemono-regular.ttf", 16);
  ajustes.antialiased = true;
  ajustes.addRanges(ofAlphabet::Latin);
  fuente.load(ajustes);

  ofTrueTypeFontSettings ajustesFrase("fuente/spacemono-regular.ttf", 18);
  ajustesFrase.antialiased = true;
  ajustesFrase.addRanges(ofAlphabet::Latin);
  fuenteFrase.load(ajustesFrase);

  ofTrueTypeFontSettings ajustesTitulo("fuente/spacemono-regular.ttf", 48);
  ajustesTitulo.antialiased = true;
  ajustesTitulo.addRanges(ofAlphabet::Latin);
  fuenteTitulo.load(ajustesTitulo);

  zonaMasProfunda = 0;
  textoActual = -1;
  tiempoTexto = 0;
  respuestaAnterior = "";

  pantallaInicio = true;
	
	// CRIPTICOS LLM
	oraculo.setup();
	oraculo.pedirDescenso();
}

//////// UPDATE /////////////////////////////////////////////////////////////////////////////////////////////////
void ofApp::update()
{
  float dt = ofGetLastFrameTime();

  if (pantallaInicio)
  {
	leerArduino();
	if (botonJ1)
	{
	  pantallaInicio = false;
	  esfuerzoAnterior = true;
	}
	oraculo.update();
	return;
  }

// Controles
  leerArduino();
  ofVec2f inclina = movimientoJ1;
  ofVec2f guia = movimientoJ2;
  bool esfuerzo = botonJ1;
  bool sostiene = botonJ2;
  if (zona == 5) // Ojo. Se invierten los controles de los jugadores!!!
  {
	inclina = movimientoJ2;
	guia = movimientoJ1;
	esfuerzo = botonJ2;
	sostiene = botonJ1;
  }
  inclinacionObjetivo = inclina;

  giro = 0;
  if (guia.x > 0.5) giro = 1;
  if (guia.x < -0.5) giro = -1;
  antorchaEncendida = linterna;
  conteniendo = sostiene;

  // Jugador 1
  if (esfuerzo && !esfuerzoAnterior)
  {
	cargando = true;
	carga = 0;
  }
  if (cargando) carga = std::min(1.0f, carga + dt / 1.5f);   // se llena en un segundo y medio
  if (!esfuerzo && esfuerzoAnterior && cargando) soltarEsfuerzo();
  esfuerzoAnterior = esfuerzo;

  // simulación de la inclinación que se daría en el juego.
  inclinacion.x = ofLerp(inclinacion.x, inclinacionObjetivo.x, 0.05);
  inclinacion.y = ofLerp(inclinacion.y, inclinacionObjetivo.y, 0.05);
  if (enEpopteia) box2d.setGravity(0, 0);
  else box2d.setGravity(inclinacion.x * 10, inclinacion.y * 10);

  // FINAL
  if (llegoAlCentro)
  {
	llegoAlCentro = false;
	enEpopteia = true;
	tiempoEpopteia = 3;
	radioOnda = 0;
	sonidoEpopteia.play();

	respuestaAnterior = respuestas[9];
	fraseActual = "";
	textoActual = 9;
	tiempoTexto = 0;
  }

  if (enEpopteia)
  {
	radioOnda += dt * (radios[0] + 60) / 1.5;
	destello = 1;

	tiempoEpopteia -= dt;
	if (tiempoEpopteia <= 0)
	{
	  enEpopteia = false;
	  atravesarCentro();
	}
  }
  else
  {
	destello = std::max(0.0f, destello - 0.004f);
  }
	
  ofSoundUpdate();
	
  if (botonReinicio)
	  {
		reiniciar();
		pantallaInicio = true;
		return;
	  }

  // Zonas, detección y física
  zona = zonaDeLaMasa();
  if (zona != zonaAnterior) cambiarDeZona();
  aplicarZona();

  anilloActivo = anilloDebajo();
  for (int i = 0; i < anillos.size(); i++)
  {
	if (i == anilloActivo && aceite > 0) anillos[i]->girar(giro * 1.5);
	else anillos[i]->girar(0);
  }

  actualizarAntorcha();
  actualizarSonido();

  if (zona == 4 && !avariciaArmada) armarAvariciaC4();
  if (zona == 8 && !fraudeArmado) armarFraudeC8();

  box2d.update();

  for (auto &serpiente : serpientes)
  {
	if (serpiente->tocoLaMasa && !serpiente->estaPegada()) serpiente->pegarse(box2d, masa.body);
	serpiente->update(masa.getPosition());
  }

  for (auto &peso : pesos) peso->update();

  if (conteniendo) rio.update(sentidoCorriente, 0.3);
  else rio.update(sentidoCorriente, 1.4);

  masa.actualizarRastro();

  for (auto &anillo : anillos) anillo->update(masa.getPosition(), radioLuz, luzAntorcha);

  tiempoTexto += dt;
	
	// Crípticos LLM
	oraculo.update();
}

//////// DRAW /////////////////////////////////////////////////////////////////////////////////////////////////
void ofApp::draw()
{
  if (pantallaInicio)
  {
	dibujarInicio();
	return;
  }

  for (int i = 0; i < anillos.size(); i++) anillos[i]->draw(i == anilloActivo, destello, radioOnda);

  masa.dibujarRastro();
  rio.draw(masa.getPosition(), radioLuz);
  dibujarVientoC9();

  for (auto &peso : pesos) peso->draw(masa.getPosition(), radioLuz);
  for (auto &serpiente : serpientes) serpiente->draw(masa.getPosition(), radioLuz);

  masa.draw();
  if (cargando && carga > 0.15)
  {
	ofPushStyle();
	ofNoFill();
	ofSetColor(255, 200, 220, 80 + carga * 175);
	ofDrawCircle(masa.getPosition(), masa.getRadius() + 4 + carga * 14);
	ofPopStyle();
  }

  dibujarAceite();
  dibujarTexto();
}

//////// LABERINTO /////////////////////////////////////////////////////////////////////////////////////////

void ofApp::armarAnillos()
{
  for (auto &anillo : anillos) anillo->destroy();
  anillos.clear();

  for (int k = 0; k < radios.size(); k++)
  {
	anillos.push_back(make_shared<Anillo>());
	anillos.back()->setup(box2d, centro, radios[k], laberinto.paredesDelAnillo(k));
  }
}

int ofApp::anilloDebajo()
{
  float distancia = ofDist(masa.getPosition().x, masa.getPosition().y, centro.x, centro.y);

  for (int i = 0; i < anillos.size(); i++)
  {
	if (anillos[i]->getRadio() < distancia) return i;
  }

  return -1;
}

//////// JUEGO ////////////////////////////////////////////////////////////////////////////////////
// ZONAS/CIRCULOS
int ofApp::zonaDeLaMasa()
{
  float distancia = ofDist(masa.getPosition().x, masa.getPosition().y, centro.x, centro.y);

  int arcosAfuera = 0;
  for (int i = 0; i < radios.size(); i++)
  {
	if (radios[i] < distancia) arcosAfuera++;
  }

  return radios.size() - arcosAfuera;
}

void ofApp::cambiarDeZona()
{
  zonaAnterior = zona;

  float profundidad = ofClamp((zona - 1) / 8.0, 0, 1);
  float peso = 1 + profundidad * 2;

  masa.setDensity(peso);
  masa.body->ResetMassData();
  masa.body->SetGravityScale(1 / sqrt(peso));

  // al entrar a la gula, el barro la atrapa entera
  if (zona == 3) empaste = 1;

  if (zona > zonaMasProfunda)
  {
	zonaMasProfunda = zona;
	if (titulos[zona] != "")
	{
	  respuestaAnterior = respuestas[zona - 1];
	  textoActual = zona;
	  tiempoTexto = 0;
	  fraseActual = oraculo.frase(zona, frases[zona]);
	}
  }
}

void ofApp::aplicarZona()
{
  float amortiguacion = 0.6;
  float friccion = 0.3;
  float dt = ofGetLastFrameTime();

  if (zona == 1) masa.cambiarEsperanza(-dt / 20);

  if (zona == 2)
  {
	masa.recuperarHasta(0.4, dt / 15);
	float t = ofGetElapsedTimef();
	float angulo = ofNoise(t * 0.1) * TWO_PI * 2;
	float rafaga = ofNoise(t * 0.7 + 50);
	float fuerza = (0.6 + rafaga) * 6;
	if (conteniendo) fuerza *= 0.2;
	masa.addForce(ofVec2f(cos(angulo), sin(angulo)), fuerza);
  }

  // C3.Gula
  if (zona == 3)
  {
	empaste = std::min(1.0f, empaste + dt * 0.4f);
	amortiguacion = ofLerp(0.6, 30, empaste);

	friccion = 0;
  }

  // C5.Ira
  if (zona == 5) amortiguacion = 1.5;

  // C7.Violencia
  if (zona == 7)
  {
	ofVec2f desdeCentro = ofVec2f(masa.getPosition()) - centro;
	desdeCentro.normalize();
	ofVec2f corriente(-desdeCentro.y, desdeCentro.x);

	float fuerza = 7;
	if (conteniendo) fuerza = 1.5;
	masa.addForce(corriente * sentidoCorriente, fuerza);
  }

  // C8
  if (zona >= 8) masa.recuperarHasta(1, dt / 10);

  // C9.traición
  if (zona == 9)
  {
	amortiguacion = 0;
	friccion = 0;

	ofVec2f haciaAfuera = ofVec2f(masa.getPosition()) - centro;
	haciaAfuera.normalize();

	float fuerza = batidoVientoC9() * 9;
	if (conteniendo) fuerza *= 0.25;
	masa.addForce(haciaAfuera, fuerza);
  }

 // Epopteia
  float tiron = atraccionCentro;
  if (enEpopteia)
  {
	amortiguacion = 3;
	tiron = 1.5;
  }

  masa.body->SetLinearDamping(amortiguacion);
  masa.setFriction(friccion);

  ofVec2f haciaAdentro = centro - masa.getPosition();
  haciaAdentro.normalize();
  masa.addForce(haciaAdentro, tiron);
}
 // C4.
void ofApp::armarAvariciaC4()
{
  avariciaArmada = true;

  float radioPasillo = (radios[3] + radios[4]) / 2;
  int cantidad = 30;

  for (int i = 0; i < cantidad; i++)
  {
	float angulo = i * TWO_PI / cantidad + ofRandom(-0.1, 0.1);
	ofVec2f posicion = centro + ofVec2f(cos(angulo), sin(angulo)) * radioPasillo;

	// que no aparezca encima de la masa
	if (posicion.distance(masa.getPosition()) < 40) continue;

	int sentido = 1;
	if (i % 2 == 1) sentido = -1;

	pesos.push_back(make_shared<Peso>());
	pesos.back()->setup(box2d, posicion.x, posicion.y, centro, radioPasillo, sentido);
  }
}

void ofApp::limpiarAvariciaC4()
{
  pesos.clear();
  avariciaArmada = false;
}

//C.8 Fraude
void ofApp::armarFraudeC8()
{
  fraudeArmado = true;

  float radioAfuera = radios[7];
  float radioAdentro = radios[8];
  ofVec2f haciaMasa = masa.getPosition() - centro;
  float anguloMasa = atan2(haciaMasa.y, haciaMasa.x);

  for (int i = 0; i < 30; i++)
  {
	// del otro lado del pasillo, para que la persigan y no aparezcan encima
	float angulo = anguloMasa + PI + ofRandom(-2, 2);
	float radio = ofRandom(radioAdentro + 8, radioAfuera - 8);

	serpientes.push_back(make_shared<Serpiente>());
	serpientes.back()->setup(box2d, centro.x + cos(angulo) * radio, centro.y + sin(angulo) * radio);
  }
}

void ofApp::limpiarFraudeC8()
{
  for (auto &serpiente : serpientes) serpiente->soltarse();
  serpientes.clear();
  fraudeArmado = false;
}

//C9.
float ofApp::batidoVientoC9()
{
  float periodo = 2.5;   // una batida cada dos segundos y medio
  float duracion = 0.4;  // la parte del período en que bate (el resto es calma)

  float fase = fmod(ofGetElapsedTimef(), periodo) / periodo;
  if (fase > duracion) return 0;
  return sin(fase / duracion * PI);
}

void ofApp::dibujarVientoC9()
{
  float batido = batidoVientoC9 ();
  if (batido <= 0) return;

  float fase = fmod(ofGetElapsedTimef(), 2.5) / 2.5 / 0.4;
  float radio = ofLerp(radios[9], radios[8], fase);

  float distancia = abs(ofVec2f(masa.getPosition()).distance(centro) - radio);
  float luz = ofClamp(1 - distancia / radioLuz, 0, 1);

  ofPushStyle();
  ofNoFill();
  ofSetLineWidth(2);
  ofSetColor(200, 225, 255, batido * std::max(0.12f, luz) * 200);
  ofDrawCircle(centro, radio);
  ofPopStyle();
}

// EPOPTEIA
void ofApp::atravesarCentro()
{
  limpiarFraudeC8();
  limpiarAvariciaC4();
  laberinto.generar(caracter, vueltas, puertas);
  armarAnillos();
  oraculo.pedirDescenso();
	

  ofVec2f salida = centro + direccionPasaje * (radios[0] + 15);
  masa.setPosition(salida.x, salida.y);
  masa.setVelocity(0, 0);
  masa.borrarRastro();

  if (ofRandom(1) < 0.5) sentidoCorriente = 1;
  else sentidoCorriente = -1;

  zonaMasProfunda = 0;
  textoActual = -1;
  respuestaAnterior = "";

  destello = 0;
  radioOnda = 0;
}

void ofApp::reiniciar()
{
  limpiarFraudeC8();
  limpiarAvariciaC4();
  laberinto.generar(caracter, vueltas, puertas);
  armarAnillos();
  masa.setPosition(inicio.x, inicio.y);
  masa.setVelocity(0, 0);
  masa.borrarRastro();
  zonaMasProfunda = 0;
  textoActual = -1;
  respuestaAnterior = "";
  aceite = 1;
  oraculo.pedirDescenso();

  masa.cambiarEsperanza(1);
  umbralLuz = -1;
  cargando = false;
  carga = 0;
  enEpopteia = false;
  sonidoEpopteia.stop();
  destello = 0;
  radioOnda = 0;
}
void ofApp::dibujarInicio()
{
	vector<string> lineas = {
	  "Jugador 1, la masa: la palanca inclina el laberinto. Hundila, cargá y soltá para empujar.",
	  "Jugador 2, Ariadna: la palanca gira el anillo de abajo. Hundila para sostener.",
	  "La linterna enciende la antorcha. Alumbrar y girar gastan el mismo aceite.",
	  "Bajen juntos hasta el centro. Susana les habla en cada círculo."
	};

  ofPushStyle();

  string titulo = "Ariadna Inclinable";
  ofSetColor(255, 200, 220);
  fuenteTitulo.drawString(titulo, centro.x - fuenteTitulo.stringWidth(titulo) / 2, ofGetHeight() * 0.3);

  float alto = fuente.getLineHeight() * 1.6;
  ofSetColor(255, 255, 255, 200);
  for (int i = 0; i < lineas.size(); i++)
  {
	fuente.drawString(lineas[i], centro.x - fuente.stringWidth(lineas[i]) / 2, ofGetHeight() * 0.45 + i * alto);
  }

  string empezar = "hundí la palanca de la masa para empezar";
  ofSetColor(255, 200, 220, 120 + 100 * sin(ofGetElapsedTimef() * 3));
  fuente.drawString(empezar, centro.x - fuente.stringWidth(empezar) / 2, ofGetHeight() * 0.8);

  ofPopStyle();
}

void ofApp::exit()
{
	oraculo.cerrar();
}


///////// CONTROLES  /////////////////////////////////////////////////////////////////////////////////////////////////
void ofApp::keyPressed(int key)
{
  // JUGADOR 1
  if (key == OF_KEY_LEFT) movimientoJ1.x = -1;
  if (key == OF_KEY_RIGHT) movimientoJ1.x = 1;
  if (key == OF_KEY_UP) movimientoJ1.y = -1;
  if (key == OF_KEY_DOWN) movimientoJ1.y = 1;
  if (key == ' ') botonJ1 = true;

  // JUGADOR 2
  if (key == 'a') movimientoJ2.x = -1;
  if (key == 'd') movimientoJ2.x = 1;
  if (key == 'w') linterna = true;
  if (key == 'p') botonJ2 = true;

  // DEBUGS
  if (key == 'v')
  {
	destello = 1;
	radioOnda = 5000;
  }

  if (key == 'g') reiniciar();

  if (key == 'r')
  {
	reiniciar();
	pantallaInicio = true;
  }
	
  if (key == 'l') umbralLuz = -1;
	
	if (key == 't' && arduinoConectado)
	{
	  usarArduino = !usarArduino;
	  movimientoJ1.set(0, 0);
	  movimientoJ2.set(0, 0);
	  botonJ1 = false;
	  botonJ2 = false;
	}
	
	if (key == 'o') oraculo.pedirDescenso();
}

void ofApp::keyReleased(int key)
{
  if (key == OF_KEY_LEFT || key == OF_KEY_RIGHT) movimientoJ1.x = 0;
  if (key == OF_KEY_UP || key == OF_KEY_DOWN) movimientoJ1.y = 0;
  if (key == ' ') botonJ1 = false;

  if (key == 'a' || key == 'd') movimientoJ2.x = 0;
  if (key == 'w') linterna = false;
  if (key == 'p') botonJ2 = false;
}

//////// CONTROL CON ARDUINO /////////
void ofApp::leerArduino()
{
  if (!arduinoConectado) return;

  while (serial.available() > 0)
  {
	char letra = serial.readByte();
	if (letra != '\n')
	{
	  lineaArduino += letra;
	  continue;
	}

	// llegó una línea entera: x1,y1,sw1,x2,y2,sw2,luz
	vector<string> datos = ofSplitString(lineaArduino, ",");
	lineaArduino = "";
	  if (datos.size() < 7) continue;
	  if (!usarArduino) continue;

	  float sensibilidadJ1 = 0.5;
	  float sensibilidadJ2 = 0.03;

	// jugador 1
	float x1 = ofMap(ofToInt(datos[0]), 0, 1023, -1, 1);
	float y1 = ofMap(ofToInt(datos[1]), 0, 1023, -1, 1);
	x1 = (x1 > sensibilidadJ1) ? 1 : (x1 < -sensibilidadJ1) ? -1 : 0;
	y1 = (y1 > sensibilidadJ1) ? 1 : (y1 < -sensibilidadJ1) ? -1 : 0;
	movimientoJ1.set(x1, y1);
	botonJ1 = datos[2] == "1";

	// jugador 2:
	float x2 = ofMap(ofToInt(datos[3]), 0, 1023, -1, 1);
	float y2 = ofMap(ofToInt(datos[4]), 0, 1023, -1, 1);
	x2 = (x2 > sensibilidadJ2) ? 1 : (x2 < -sensibilidadJ2) ? -1 : 0;
	y2 = (y2 > sensibilidadJ2) ? 1 : (y2 < -sensibilidadJ2) ? -1 : 0;
	movimientoJ2.set(x2, y2);
	botonJ2 = datos[5] == "1";

	
	int luz = ofToInt(datos[6]);
	if (umbralLuz < 0) umbralLuz = luz + 100;
	linterna = luz > umbralLuz;
	  
	botonReinicio = datos.size() > 7 && datos[7] == "1";
  }
}


//////// JUGADOR 1 //////

void ofApp::soltarEsfuerzo()
{
  ofVec2f direccion = inclinacionObjetivo;
  if (direccion.length() < 0.1) direccion = centro - masa.getPosition();
  direccion.normalize();
  masa.addImpulseForce(masa.getPosition(), direccion * (0.6 + carga * 5.4));

  // 3. gula: cada esfuerzo despega un poco del barro
  if (zona == 3) empaste = std::max(0.0f, empaste - 0.25f);

  cargando = false;
  carga = 0;
}



//////// JUGADOR 2 /////////

void ofApp::actualizarAntorcha()
{
  float dt = ofGetLastFrameTime();

  if (antorchaEncendida && aceite > 0)
  {
	luzAntorcha = ofLerp(luzAntorcha, 1, 0.08);
	aceite -= dt / 6;   // solo alumbrando dura unos 6 segundos
  }
  else
  {
	luzAntorcha = ofLerp(luzAntorcha, 0, 0.05);
  }

  if (giro != 0 && aceite > 0) aceite -= dt / 8;   // solo girando dura unos 8 segundos

  // si se apretó hasta vaciarlo, no se recarga hasta soltar todo
  if (!antorchaEncendida && giro == 0) aceite += dt / 12;   // se llena en unos 12 segundos

  aceite = ofClamp(aceite, 0, 1);

  radioLuz = radioLuzPropia + luzAntorcha * radioAntorcha;
}

void ofApp::dibujarAceite()
{
  float ancho = 6;
  float alto = 260;
  // al costado derecho del laberinto, no del borde de la pantalla
  float x = centro.x + radios[0] + 200;
  float y = (ofGetHeight() - alto) / 7;

  ofPushStyle();

  // el contorno, apenas visible
  ofNoFill();
  ofSetColor(255, 255, 255, 70);
  ofDrawRectangle(x, y, ancho, alto);


  ofFill();
  if (zona == 5) ofSetColor(255, 200, 220, 90 + 165 * luzAntorcha);
  else ofSetColor(150, 190, 255, 90 + 165 * luzAntorcha);
  ofDrawRectangle(x, y + alto * (1 - aceite), ancho, alto * aceite);

  ofPopStyle();
}

///////// CONTACTOS /////////////////////////////////////////////////////////////////////////////////////////////////

void ofApp::contactStart(ofxBox2dContactArgs &e)
{
  ofxBox2dBaseShape *otro = conQueChocaLaMasa(e);
  if (otro == NULL) return;

  if (otro->name == "pared")
  {
	((Pared *)otro)->setContactoMasa(true);
	  // la piedra suena según el golpe: si apenas roza, no suena
		  float golpe = ofVec2f(masa.getVelocity()).length();
		  if (golpe > 0.5 && ofGetElapsedTimef() - ultimoGolpe > 0.1)
		  {
			sonidoPiedra.setVolume(ofClamp(golpe / 8, 0.1, 1));
			sonidoPiedra.setSpeed(ofRandom(0.85, 1.15));   // cada golpe un poco distinto
			sonidoPiedra.play();
			ultimoGolpe = ofGetElapsedTimef();
		  }

	// 6. herejía: tocar quema y se pierde aceite
	if (zona == 6)
	{
	  aceite = std::max(0.0f, aceite - 0.15f);
	  masa.cambiarEsperanza(-0.1);
	}
  }

  if (otro->name == "serpiente") ((Serpiente *)otro)->tocoLaMasa = true;

  if (otro->name == "centro" && !enEpopteia)
  {
	llegoAlCentro = true;
	direccionPasaje = masa.getVelocity();
	if (direccionPasaje.length() < 0.01) direccionPasaje.set(1, 0);
	direccionPasaje.normalize();
  }
}

void ofApp::contactEnd(ofxBox2dContactArgs &e)
{
  ofxBox2dBaseShape *otro = conQueChocaLaMasa(e);
  if (otro == NULL) return;

  if (otro->name == "pared") ((Pared *)otro)->setContactoMasa(false);
}

ofxBox2dBaseShape *ofApp::conQueChocaLaMasa(ofxBox2dContactArgs &e)
{
  if (e.a == NULL || e.b == NULL) return NULL;

  ofxBox2dBaseShape *objeto_a = (ofxBox2dBaseShape *)e.a->GetBody()->GetUserData();
  ofxBox2dBaseShape *objeto_b = (ofxBox2dBaseShape *)e.b->GetBody()->GetUserData();

  // los bordes de la pantalla no tienen datos
  if (objeto_a == NULL || objeto_b == NULL) return NULL;

  if (objeto_a->name == "masa") return objeto_b;
  if (objeto_b->name == "masa") return objeto_a;

  return NULL;
}

//////// SONIDO /////////////////////////////////////////////////////////////////////////////////////////////////

void ofApp::actualizarSonido()
{
  ofSoundUpdate();

  // la antorcha suena tanto como alumbra
  sonidoAntorcha.setVolume(luzAntorcha * 0.8);

  // el fondo se vuelve más lento y grave a medida que se baja, de a poco
  float profundidad = ofClamp(zona / 10.0, 0, 1);
  float velocidadFondo = ofLerp(1.0, 0.8, profundidad);
  sonidoFondo.setSpeed(ofLerp(sonidoFondo.getSpeed(), velocidadFondo, 0.02));
}


//////// CRÍPTICOS /////////////////////////////////////////////////////////////////////////////////////////////////

void ofApp::dibujarTexto()
{
  if (textoActual < 0) return;

  string titulo = titulos[textoActual];
  string frase = fraseActual;
  float borde = centro.x - radios[0] - 40;
  float y = (ofGetHeight() - 260) / 7 + 18;

  float opacidadFraseCentro = ofClamp(tiempoTexto / 1, 0, 1) * ofClamp((6.5 - tiempoTexto) / 0.5, 0, 1);
  float opacidadFraseCostado = ofClamp((tiempoTexto - 6.5) / 1, 0, 1);

  ofPushStyle();

  if (fuente.isLoaded())
  {
	float anchoTitulo = fuente.stringWidth(titulo);
	float medioTitulo = borde - anchoTitulo / 2;

	ofSetColor(255, 255, 255, ofClamp(tiempoTexto / 1, 0, 1) * 200);
	fuente.drawString(titulo, borde - anchoTitulo, y);

	vector<string> renglones = partirFrase(frase);
	float alto = fuenteFrase.getLineHeight();

	float anchoMayor = 0;
	for (auto &renglon : renglones) anchoMayor = std::max(anchoMayor, fuenteFrase.stringWidth(renglon));

	float escala = std::min(16.0f / 22, (medioTitulo - 20) * 2 / anchoMayor);

	if (respuestaAnterior != "")
	{
	  float anchoRespuesta = fuenteFrase.stringWidth(respuestaAnterior);
	  ofSetColor(79, 143, 95, ofClamp(tiempoTexto / 1, 0, 1) * (1 - opacidadFraseCostado) * 190);
	  ofPushMatrix();
	  ofTranslate(medioTitulo - anchoRespuesta * escala / 2, y + 30);
	  ofScale(escala, escala);
	  fuenteFrase.drawString(respuestaAnterior, 0, 0);
	  ofPopMatrix();
	}

	if (frase != "")
	{
	  ofSetColor(255, 255, 255, opacidadFraseCentro * 180);
	  for (int i = 0; i < renglones.size(); i++)
	  {
		float ancho = fuenteFrase.stringWidth(renglones[i]);
		fuenteFrase.drawString(renglones[i], centro.x - ancho / 2, ofGetHeight() / 2 + i * alto);
	  }

	  ofSetColor(255, 255, 255, opacidadFraseCostado * 110);
	  for (int i = 0; i < renglones.size(); i++)
	  {
		float ancho = fuenteFrase.stringWidth(renglones[i]);
		ofPushMatrix();
		ofTranslate(medioTitulo - ancho * escala / 2, y + 30 + i * alto * escala);
		ofScale(escala, escala);
		fuenteFrase.drawString(renglones[i], 0, 0);
		ofPopMatrix();
	  }
	}
  }
  else
  {
	float medioTitulo = borde - titulo.size() * 4;

	ofSetColor(255, 255, 255, ofClamp(tiempoTexto / 1, 0, 1) * 200);
	ofDrawBitmapString(titulo, borde - titulo.size() * 8, y);

	ofSetColor(255, 200, 220, ofClamp(tiempoTexto / 1, 0, 1) * (1 - opacidadFraseCostado) * 220);
	ofDrawBitmapString(respuestaAnterior, medioTitulo - respuestaAnterior.size() * 4, y + 24);

	ofSetColor(255, 255, 255, opacidadFraseCentro * 230);
	ofDrawBitmapString(frase, centro.x - frase.size() * 4, ofGetHeight() / 2);

	ofSetColor(255, 255, 255, opacidadFraseCostado * 110);
	ofDrawBitmapString(frase, medioTitulo - frase.size() * 4, y + 24);
  }

  ofPopStyle();
}

vector<string> ofApp::partirFrase(string frase)
{
  if (fuenteFrase.stringWidth(frase) < ofGetWidth() * 0.8) return {frase};

  int medio = frase.size() / 2;
  int corte = -1;
  for (int i = 0; i < frase.size(); i++)
  {
	if (frase[i] == ' ' && (corte < 0 || abs(i - medio) < abs(corte - medio))) corte = i;
  }
  if (corte < 0) return {frase};

  return {frase.substr(0, corte), frase.substr(corte + 1)};
}
