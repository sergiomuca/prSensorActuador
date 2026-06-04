#ifndef PANTALLA_LCD_H
#define PANTALLA_LCD_H

#include <LiquidCrystal_I2C.h>
#include <Arduino.h>

// Estructura para almacenar los datos de cada mensaje
struct Mensaje {
  char linea1[17]; // 16 caracteres + terminador nulo '\0'
  char linea2[17];
  unsigned long duracion;
};

class PantallaLCD {
  private:
    LiquidCrystal_I2C lcd;

    // Control del mensaje actual
    unsigned long inicio = 0;
    unsigned long duracionActual = 0;
    bool activo = false;

    // Configuración de la cola (Máximo 2 mensajes en espera)
    static const uint8_t MAX_COLA = 2;
    Mensaje cola[MAX_COLA];
    uint8_t frente = 0;
    uint8_t final = 0;
    uint8_t elementosEnCola = 0;

  public:
    PantallaLCD() : lcd(0x27, 16, 2) {}

    void begin() {
      lcd.init();
      lcd.backlight();
      lcd.clear();
    }

    // Muestra texto fijo de inmediato
    void mostrar(const char* l1, const char* l2) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(l1);
      lcd.setCursor(0, 1);
      lcd.print(l2);
    }

    // Añade un mensaje temporal a la pantalla o a la cola si está ocupada
    void mostrarTemporal(const char* l1, const char* l2, unsigned long d) {
      if (!activo) {
        // Si la pantalla está libre, lo mostramos ya
        exhibir(l1, l2, d);
      } else {
        // Si está ocupada, intentamos guardarlo en la cola de espera
        if (elementosEnCola < MAX_COLA) {
          // Copiamos los textos de forma segura para no perder los datos
          strncpy(cola[final].linea1, l1, 16);
          cola[final].linea1[16] = '\0';
          strncpy(cola[final].linea2, l2, 16);
          cola[final].linea2[16] = '\0';
          cola[final].duracion = d;

          // Avanzamos el índice final de la cola circular
          final = (final + 1) % MAX_COLA;
          elementosEnCola++;
        }
        // Si la cola está llena, el mensaje simplemente se descarta (protección de memoria)
      }
    }

    // Gestiona los tiempos y procesa la cola de espera
    void actualizar() {
      if (activo && (millis() - inicio >= duracionActual)) {
        // El mensaje actual ha caducado. ¿Hay algo más en la cola?
        if (elementosEnCola > 0) {
          // Sacamos el siguiente mensaje de la cola
          Mensaje siguiente = cola[frente];
          frente = (frente + 1) % MAX_COLA;
          elementosEnCola--;

          // Lo mostramos
          exhibir(siguiente.linea1, siguiente.linea2, siguiente.duracion);
        } else {
          // Si no hay mensajes pendientes, limpiamos la pantalla por completo
          lcd.clear();
          activo = false;
        }
      }
    }

    // Nos dice si la pantalla está ocupada mostrando una notificación (actual o en cola)
    bool estaOcupada() {
      return activo;
    }

  private:
    // Helper interno para renderizar físicamente el mensaje en el hardware
    void exhibir(const char* l1, const char* l2, unsigned long d) {
      mostrar(l1, l2);
      inicio = millis();
      duracionActual = d;
      activo = true;
    }
};

#endif