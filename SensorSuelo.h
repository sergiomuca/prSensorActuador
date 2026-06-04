#ifndef SENSOR_SUELO_H
#define SENSOR_SUELO_H

#include "ISensor.h"

class SensorSuelo : public ISensor {
  private:
    int pin;
    float ultimoValor = -999;
    float umbral = 5;

  public:
    SensorSuelo(int p) {
      pin = p;
    }

    float leer() override {
      return analogRead(pin);
    }

    const char* nombre() override {
      return "Humedad Suelo";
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