#ifndef SENSOR_NIVEL_AGUA_H
#define SENSOR_NIVEL_AGUA_H

#include "ISensor.h"

class SensorNivelAgua : public ISensor {
  private:
    int pin;
    float ultimoValor = -999;
    float umbral = 30;

  public:

    SensorNivelAgua(int p) {
      pin = p;
    }

    float leer() override {
      return analogRead(pin);
    }

    const char* nombre() override {
      return "Nivel Agua";
    }

    bool haCambiado() override {
      float actual = leer();
      if (abs(actual - ultimoValor) >= umbral) {
        ultimoValor = actual;
        return true;
      }

      return false;
    }

    float obtenerUltimoValor() override {
      return ultimoValor;
    }
};

#endif