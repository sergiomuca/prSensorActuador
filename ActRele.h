#ifndef ACT_RELE_H
#define ACT_RELE_H

#include "IActuador.h"

class ActRele : public IActuador {
  private:
    int pin;
    bool estado = false;
    unsigned long inicio = 0;
    unsigned long duracion = 0;

  public:
    ActRele(int p) {
      pin = p;
      pinMode(pin, OUTPUT);
      apagar(); // estado inicial seguro
    }

    void encender(unsigned long d) {
      if (!estado) {
        digitalWrite(pin, HIGH); // relé activo en LOW
        estado = true;
        inicio = millis();
        duracion = d;
      }
    }

    void apagar() {
      digitalWrite(pin, LOW); // desactivar relé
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