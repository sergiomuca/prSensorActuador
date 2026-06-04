#ifndef ACT_LED_H
#define ACT_LED_H

#include "IActuador.h"

class ActLED : public IActuador {
  private:
    int pin;
    bool estado = false;
    unsigned long inicio = 0;
    unsigned long duracion = 0;

  public:
    ActLED(int p) {
      pin = p;
      pinMode(pin, OUTPUT);
      apagar();
    }

    void encender(unsigned long d) {
      if (!estado) {
        digitalWrite(pin, HIGH);
        estado = true;
        inicio = millis();
        duracion = d;
      }
    }

    void apagar() {
      digitalWrite(pin, LOW);
      estado = false;
    }

    void actualizar() {
      if (estado && millis() - inicio >= duracion) {
        apagar();
      }
    }

    bool estaEncendido() {
      return estado;
    }
};

#endif