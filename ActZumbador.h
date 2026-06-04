#ifndef ACTZUMBADOR_H
#define ACTZUMBADOR_H

#include <Arduino.h>
#include <avr/pgmspace.h>
#include "IActuador.h"

// Frecuencias de notas musicales necesarias
#define NOTE_D4  294
#define NOTE_G4  392
#define NOTE_A4  440
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_E5  659
#define NOTE_G5  784
#define NOTE_D5  587
#define REST     0

#define ZUMBADOR_ACTIVO  1
#define ZUMBADOR_PASIVO  2

#define MELODIA_DING_DONG     1
#define MELODIA_STAR_WARS     2
#define MELODIA_MARIO         3

class ActZumbador : public IActuador {

  private:
    uint8_t pin;
    uint8_t tipo;
    bool encendido;
    unsigned long tiempoInicio;
    unsigned long duracionActiva;
    int frecuencia;

    bool reproduciendoMelodia;
    const uint16_t* notas;
    const uint16_t* tiempos;
    int totalNotas;
    int notaActual;
    unsigned long ultimoCambio;

  public:
    ActZumbador(uint8_t pin, uint8_t tipo, int frecuencia = 1000) {
      this->pin = pin;
      this->tipo = tipo;
      this->frecuencia = frecuencia;
      encendido = reproduciendoMelodia = false;
      pinMode(pin, OUTPUT);
    }

    void encender(unsigned long duracion) override {
      reproduciendoMelodia = false; 
      duracionActiva = duracion;
      tiempoInicio = millis();
      encendido = true;

      if (tipo == ZUMBADOR_ACTIVO) digitalWrite(pin, HIGH);
      else tone(pin, frecuencia);
    }

    void encenderFrecuencia(unsigned long duracion, int freq) {
      frecuencia = freq;
      encender(duracion);
    }

    void apagar() override {
      if (tipo == ZUMBADOR_ACTIVO) digitalWrite(pin, LOW);
      else noTone(pin);
      encendido = reproduciendoMelodia = false;
    }

    void reproducirMelodia(uint8_t melodia) {
      static const uint16_t dingDongNotas[] PROGMEM = {800, 1200};
      static const uint16_t dingDongTiempos[] PROGMEM = {200, 350};

      static const uint16_t starWarsNotas[] PROGMEM = {NOTE_D4, NOTE_D4, NOTE_D4, NOTE_G4, NOTE_D5, NOTE_C5, NOTE_B4, NOTE_A4, NOTE_G5, NOTE_D5};
      static const uint16_t starWarsTiempos[] PROGMEM = {150, 150, 150, 600, 600, 150, 150, 150, 600, 300};

      static const uint16_t marioNotas[] PROGMEM = {NOTE_E5, NOTE_E5, REST, NOTE_E5, REST, NOTE_C5, NOTE_E5, REST, NOTE_G5, REST};
      static const uint16_t marioTiempos[] PROGMEM = {100, 100, 100, 100, 100, 100, 100, 100, 100, 300};

      encendido = false;

      switch (melodia) {
        case MELODIA_DING_DONG:
          notas = dingDongNotas; tiempos = dingDongTiempos; totalNotas = 2;
          break;
        case MELODIA_STAR_WARS:
          notas = starWarsNotas; tiempos = starWarsTiempos; totalNotas = 10;
          break;
        case MELODIA_MARIO:
          notas = marioNotas; tiempos = marioTiempos; totalNotas = 10;
          break;
        default:
          return;
      }

      notaActual = 0;
      reproduciendoMelodia = true;
      ultimoCambio = millis();
      ejecutarNotaActual();
    }

    void actualizar() override {
      unsigned long tiempoActual = millis();

      if (encendido && (tiempoActual - tiempoInicio >= duracionActiva)) {
        apagar();
      }

      if (!reproduciendoMelodia) return;

      uint16_t tiempoNota = pgm_read_word(&(tiempos[notaActual]));

      if (tiempoActual - ultimoCambio >= tiempoNota) {
        ultimoCambio = tiempoActual;
        notaActual++;

        if (notaActual >= totalNotas) {
          reproduciendoMelodia = false;
          if (tipo == ZUMBADOR_PASIVO) noTone(pin);
          digitalWrite(pin, LOW);
        } else {
          ejecutarNotaActual();
        }
      }
    }

    bool estaEncendido() override { return encendido || reproduciendoMelodia; }
    bool estaReproduciendoMelodia() { return reproduciendoMelodia; }

  private:
    void ejecutarNotaActual() {
      uint16_t notaFrecuencia = pgm_read_word(&(notas[notaActual]));

      if (tipo == ZUMBADOR_PASIVO) {
        if (notaFrecuencia == REST) noTone(pin);
        else tone(pin, notaFrecuencia);
      } else {
        digitalWrite(pin, (notaFrecuencia == REST) ? LOW : HIGH);
      }
    }
};

#endif