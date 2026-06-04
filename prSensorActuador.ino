// ======================================================
// prSensoresActuadores DOMÓTICO - ARDUINO UNO
// VERSIÓN FINAL ESTABLE CON CACHE DE SENSORES
// ======================================================

#include "IActuador.h"
#include "ActLED.h"
#include "ActVentilador.h"
#include "ActServoMotor.h"
#include "ActRele.h"
#include "ActZumbador.h"
#include "PantallaLCD.h"
#include "ISensor.h"
#include "SensorClima.h"
#include "SensorSuelo.h"
#include "SensorLuz.h"
#include "SensorNivelAgua.h"
#include "SensorPIR.h"
#include "SensorPulsador.h"
#include "SensorUltrasonico.h"


// ======================================================
// CONFIG
// ======================================================
bool modoAuto = false;
bool DEBUG_SERIE = true;

// ======================================================
// DATOS SENSORES
// ======================================================
struct DatosSensores {
  float temp;
  float humAire;
  int humSuelo;
  int luz;
  int agua;
};

// ======================================================
// CACHE DE SENSORES
// ======================================================
DatosSensores cacheSensores;
unsigned long ultimaLecturaSensores = 0;
const unsigned long TIEMPO_CACHE = 2000;

// ======================================================
// PINES BOTONES P2,P3, P3, P5, P6
// ======================================================

#define BTN_ROJO      2
#define BTN_VERDE     3
#define BTN_AZUL      4
#define BTN_AMARILLO  5
#define SLIDE_SWITCH  6

// ======================================================
// LCD
// ======================================================
PantallaLCD lcd;

// ======================================================
// ACTUADORES (PINES P8,P9,P10,P11,P12,P13)
// ======================================================

ActVentilador releVentilador(8);
ActRele releRiego(9);
ActServoMotor servo(10, lcd);
ActLED led(11);

IActuador* actuadores[] = {
  &led,
  &releVentilador,
  &servo,
  &releRiego
};

const int NUM_ACTUADORES = 4;

// ======================================================
// SENSORES (PINES A0-A3). A4-A5 Pantalla LCD.
// ======================================================

SensorClima sensorClima(A0, DHT11);
SensorSuelo sensorSuelo(A1);
SensorLuz sensorLuz(A2);
SensorNivelAgua sensorAgua(A3);

// ======================================================
// TIEMPOS AUTOMÁTICOS (FÁCIL CONFIGURACIÓN)
// ======================================================

const unsigned long TIEMPO_RIEGO_AUTO       = 1800000; // 30 min
const unsigned long TIEMPO_VENTILACION_AUTO = 300000;  // 5 min
const unsigned long TIEMPO_LUZ_AUTO         = 600000;  // 10 min

// ======================================================
// TIMERS AUTO, SE INICIALIZA CON EL TIEMPO PARA ESTAR ACTIVOS A SU INICIO
// ======================================================

unsigned long ultimoRiego = TIEMPO_RIEGO_AUTO;
unsigned long ultimoVent = TIEMPO_VENTILACION_AUTO;
unsigned long ultimaLuz = TIEMPO_LUZ_AUTO;

// ======================================================
// UMBRALES SENSORES
// ======================================================

const int UMBRAL_HUMEDAD_SUELO = 25;
const int UMBRAL_AGUA = 25;
const int UMBRAL_TEMPERATURA = 30;
const int UMBRAL_HUMEDAD_AIRE = 70;
const int UMBRAL_LUZ = 25;


// ======================================================
// ESTADO BOTONES (ANTI-REPETICIÓN)
// ======================================================
bool lastR = HIGH;
bool lastV = HIGH;
bool lastA = HIGH;
bool lastAM = HIGH;
bool ultimoSwitch = HIGH;

// ======================================================
// ACTUALIZAR CACHE DE SENSORES
// ======================================================
void actualizarSensoresCache() {
  if (millis() - ultimaLecturaSensores >= TIEMPO_CACHE) {
     cacheSensores.temp = sensorClima.leerTemperatura();
     cacheSensores.humAire = sensorClima.leerHumedad();
     cacheSensores.humSuelo = map( sensorSuelo.leer(), 0, 1023, 0, 100 );
     cacheSensores.luz = map( sensorLuz.leer(), 0, 1023, 0, 100 );
     cacheSensores.agua = map( sensorAgua.leer(), 0, 1023, 0, 100);
     ultimaLecturaSensores = millis();
  }
}

// ======================================================
// DEBUG SERIE
// ======================================================

void mostrarDebugSerie() {
  static unsigned long ultimoDebug = 0;
  if ( DEBUG_SERIE && millis() - ultimoDebug >= 2000) {
    ultimoDebug = millis();
    actualizarSensoresCache();

    Serial.print(F("ModoAuto: "));
    Serial.print(modoAuto ? "SI" : "NO");

    Serial.print(F(" | Temp: "));
    Serial.print(cacheSensores.temp);

    Serial.print(F(" | HumAire: "));
    Serial.print(cacheSensores.humAire);

    Serial.print(F(" | Suelo: "));
    Serial.print(cacheSensores.humSuelo);

    Serial.print(F(" | Luz: "));
    Serial.print(cacheSensores.luz);

    Serial.print(F(" | Agua: "));
    Serial.println(cacheSensores.agua);
  }
}

// ======================================================
// MOSTRAR SENSORES
// ======================================================
void mostrarSensores() {
  actualizarSensoresCache();
  char l1[17];
  char l2[17];
  int temp = (int)cacheSensores.temp;
  int humAire = (int)cacheSensores.humAire;
  
  sprintf(
      l1,
      "T%d H%d S%d",
      temp,
      humAire,
      cacheSensores.humSuelo
  );

  sprintf(
      l2,
      "L%d A%d %s",
      cacheSensores.luz,
      cacheSensores.agua,
      modoAuto ? "AUTO" : "MAN"
  );

  lcd.mostrarTemporal(
      l1,
      l2,
      2500
  );
}


// ======================================================
// CONTROL AUTOMÁTICO
// ======================================================

void controlAutomatico() {

  actualizarSensoresCache();

  float temp = cacheSensores.temp;
  float humAire = cacheSensores.humAire;
  int humSuelo = cacheSensores.humSuelo;
  int agua = cacheSensores.agua;
  int luz = cacheSensores.luz;

 
  // ======================================
  // RIEGO AUTOMÁTICO
  // ======================================

  if ((humSuelo < UMBRAL_HUMEDAD_SUELO) && (agua > UMBRAL_AGUA) && ((millis() - ultimoRiego) > TIEMPO_RIEGO_AUTO)){
    botonVerde();
    ultimoRiego = millis();
  }

  // ======================================
  // VENTILACIÓN AUTOMÁTICA
  // ======================================

  if ((temp > UMBRAL_TEMPERATURA || humAire > UMBRAL_HUMEDAD_AIRE) && ((millis() - ultimoVent) > TIEMPO_VENTILACION_AUTO)) {
    botonRojo();
    ultimoVent = millis();
  }

  // ======================================
  // POCA LUZ
  // ======================================

  // if (DEBUG_SERIE) {
  //   Serial.print(F("Comparando luz "));
  //   Serial.print(luz);
  //   Serial.print(F(" < "));
  //   Serial.println(UMBRAL_LUZ);
  // }

  if (luz < UMBRAL_LUZ) {
    // if (DEBUG_SERIE) {
    //   Serial.println(F("AUTO -> POCA LUZ DETECTADA"));
    //   Serial.println(F("AUTO -> ACTIVANDO BOTON ROJO"));
    // }
    botonAmarillo();
    ultimaLuz = millis();
  }
}

// ======================================================
// BOTÓN ROJO
// ======================================================

void botonRojo() {

  lcd.mostrarTemporal(
      "BOTON ROJO",
      "VENTILADOR ON",
      1500
  );

  releVentilador.encender(5000);
}

// ======================================================
// BOTÓN VERDE
// ======================================================

void botonVerde() {

  lcd.mostrarTemporal(
      "BOTON VERDE",
      "RIEGO ON",
      1500
  );

  releRiego.encender(10000);
}

// ======================================================
// BOTÓN AZUL
// ======================================================

void botonAzul() {
  if (!servo.estaEncendido()) {
    lcd.mostrarTemporal("VALLA", "ABRIENDO", 1500);
    servo.encender(); 
  }
}

// ======================================================
// BOTÓN AMARILLO
// ======================================================

void botonAmarillo() {
  lcd.mostrarTemporal(
      "BOTON AMARILLO",
      "LED + SENSORES",
      1500
  );
  led.encender(10000);
  actualizarSensoresCache();
  mostrarSensores();
}

// ======================================================
// SETUP
// ======================================================

void setup() {
  if (DEBUG_SERIE) {
    Serial.begin(9600);
  }

  pinMode(BTN_ROJO, INPUT_PULLUP);
  pinMode(BTN_VERDE, INPUT_PULLUP);
  pinMode(BTN_AZUL, INPUT_PULLUP);
  pinMode(BTN_AMARILLO, INPUT_PULLUP);
  pinMode(SLIDE_SWITCH, INPUT_PULLUP);

  sensorClima.begin();
  
  ultimoSwitch = digitalRead(SLIDE_SWITCH);

  lcd.begin();
  servo.iniciar();

  lcd.mostrarTemporal(
      "SISTEMA INICIADO",
      "DEFECTO MODO MANUAL",
      1500
  );
}

// ======================================================
// LOOP
// ======================================================

void loop() {

  // ======================================
  // SWITCH AUTO/MANUAL
  // ======================================

  bool actual_switch =
      digitalRead(SLIDE_SWITCH);

  if (actual_switch != ultimoSwitch) {
    ultimoSwitch = actual_switch;
    modoAuto = (actual_switch == LOW);
    lcd.mostrarTemporal(
        "MODO",
        modoAuto ?
        "AUTOMATICO" :
        "MANUAL",
        1000
    );
    //Reset de los valores umbrales, y actuar.
    ultimoRiego = TIEMPO_RIEGO_AUTO;
    ultimoVent = TIEMPO_VENTILACION_AUTO;
    ultimaLuz = TIEMPO_LUZ_AUTO;
  }

  // ======================================
  // LECTURA BOTONES
  // ======================================

  bool r = digitalRead(BTN_ROJO);
  bool v = digitalRead(BTN_VERDE);
  bool a = digitalRead(BTN_AZUL);
  bool am = digitalRead(BTN_AMARILLO);

  // ======================================
  // DETECCIÓN FLANCO
  // ======================================

  if (r == LOW && lastR == HIGH) {
    botonRojo();
  }

  if (v == LOW && lastV == HIGH) {
    botonVerde();
  }

  if (a == LOW && lastA == HIGH) {
    botonAzul();
  }

  if (am == LOW && lastAM == HIGH) {
    botonAmarillo();
  }

  // ======================================
  // GUARDAR ESTADOS
  // ======================================

  lastR = r;
  lastV = v;
  lastA = a;
  lastAM = am;

  // ======================================
  // CONTROL AUTOMÁTICO
  // ======================================

  if (modoAuto) {
    controlAutomatico();
  }

  // ======================================
  // DEBUG SERIE
  // ======================================

  if (DEBUG_SERIE) {
    mostrarDebugSerie();
  }

  // ======================================
  // ACTUALIZAR ACTUADORES
  // ======================================

  for (int i = 0; i < NUM_ACTUADORES; i++) {
    actuadores[i]->actualizar();
  }

  // ======================================
  // LCD
  // ======================================

  lcd.actualizar();

  delay(20);
}