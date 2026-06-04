#ifndef SENSOR_ULTRASONICO_H
#define SENSOR_ULTRASONICO_H

#include "ISensor.h"
#include <Arduino.h>

// ======================================================
// TIPOS DE SENSOR ULTRASÓNICO
// ======================================================

#define HC_SR04    1
#define JSN_SR04T  2

class SensorUltrasonico : public ISensor {

  private:

    uint8_t pinTrig;
    uint8_t pinEcho;

    uint8_t tipo;

    float ultimoValor;

    float umbralCambio;

  public:

    // ======================================
    // CONSTRUCTOR
    // ======================================

    SensorUltrasonico(
        uint8_t trig,
        uint8_t echo,
        uint8_t tipoSensor,
        float umbral = 2.0
    ) {

      pinTrig = trig;
      pinEcho = echo;

      tipo = tipoSensor;

      umbralCambio = umbral;

      ultimoValor = -1;

      pinMode(pinTrig, OUTPUT);

      pinMode(pinEcho, INPUT);
    }

    // ======================================
    // LEER DISTANCIA
    // ======================================

    float leer() override {

      digitalWrite(pinTrig, LOW);
      delayMicroseconds(2);

      digitalWrite(pinTrig, HIGH);
      delayMicroseconds(10);

      digitalWrite(pinTrig, LOW);

      long duracion =
          pulseIn(pinEcho, HIGH, 30000);

      float distancia =
          duracion * 0.0343 / 2.0;

      // ======================================
      // AJUSTES SEGÚN SENSOR
      // ======================================

      switch (tipo) {

        case HC_SR04:
          // sin corrección
          break;

        case JSN_SR04T:
          // pequeño ajuste ejemplo
          distancia *= 0.98;
          break;
      }

      ultimoValor = distancia;

      return distancia;
    }

    // ======================================
    // NOMBRE SENSOR
    // ======================================

    const char* nombre() override {

      switch (tipo) {

        case HC_SR04:
          return "HC-SR04";

        case JSN_SR04T:
          return "JSN-SR04T";

        default:
          return "Ultrasonico";
      }
    }

    // ======================================
    // DETECTAR CAMBIO
    // ======================================

    bool haCambiado() override {

      float anterior = ultimoValor;

      float nuevo = leer();

      return abs(nuevo - anterior)
             >= umbralCambio;
    }

    // ======================================
    // ÚLTIMO VALOR
    // ======================================

    float obtenerUltimoValor() override {

      return ultimoValor;
    }
};

#endif