#ifndef SENSOR_PULSADOR_H
#define SENSOR_PULSADOR_H

#include <Arduino.h>
#include "ISensor.h"

class SensorPulsador : public ISensor {

  private:
    uint8_t pin;
    bool ultimoEstado;
    bool cambio = false;

  public:

    SensorPulsador(uint8_t pinEntrada) {
      pin = pinEntrada;

      pinMode(pin, INPUT_PULLUP);

      ultimoEstado = digitalRead(pin);
    }

    float leer() override {

      bool estadoActual = digitalRead(pin);

      cambio = (estadoActual != ultimoEstado);

      ultimoEstado = estadoActual;

      // LOW = pulsado
      return (estadoActual == LOW) ? 1.0 : 0.0;
    }

    const char* nombre() override {
      return "Pulsador";
    }

    bool haCambiado() override {
      return cambio;
    }

    float obtenerUltimoValor() override {
      return (ultimoEstado == LOW) ? 1.0 : 0.0;
    }
};

#endif