#ifndef SENSOR_LUZ_H
#define SENSOR_LUZ_H

#include "ISensor.h"

class SensorLuz : public ISensor {
  private:
    int pin;
    float ultimoValor = -999;
    float umbral = 50;

  public:
    SensorLuz(int p) {
      pin = p;
    }

    float leer() override {
      return analogRead(pin);
    }

    const char* nombre() override {
      return "Luz";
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