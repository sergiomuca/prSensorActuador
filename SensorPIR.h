#ifndef SENSOR_PIR_H
#define SENSOR_PIR_H

#include "ISensor.h"
#include <Arduino.h>

class SensorPIR : public ISensor {

  private:

    int pin;

    float ultimoValor;

  public:

    SensorPIR(int p) {

      pin = p;

      ultimoValor = 0;

      pinMode(pin, INPUT);
    }

    // ======================================
    // LEER SENSOR
    // ======================================

    float leer() override {

      ultimoValor = digitalRead(pin);

      return ultimoValor;
    }

    // ======================================
    // NOMBRE SENSOR
    // ======================================

    const char* nombre() override {

      return "Movimiento PIR";
    }

    // ======================================
    // DETECTAR CAMBIO
    // ======================================

    bool haCambiado() override {

      float nuevo = digitalRead(pin);

      bool cambiado =
          (nuevo != ultimoValor);

      ultimoValor = nuevo;

      return cambiado;
    }

    // ======================================
    // ÚLTIMO VALOR
    // ======================================

    float obtenerUltimoValor() override {

      return ultimoValor;
    }
};

#endif