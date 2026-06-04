#ifndef SENSOR_CLIMA_H
#define SENSOR_CLIMA_H

#include <DHT.h>
#include "ISensor.h"

class SensorClima {

  private:

    DHT dht;

    float ultimaTemperatura = -999;
    float ultimaHumedad = -999;
    float umbralTemp = 0.5;
    float umbralHum = 1.0;

  public:

    SensorClima(uint8_t pin, uint8_t tipo)
      : dht(pin, tipo) {}

    void begin() {
      dht.begin();
    }

    // ==================================================
    // TEMPERATURA
    // ==================================================

    float leerTemperatura() {
      return dht.readTemperature();
    }

    // ==================================================
    // HUMEDAD
    // ==================================================

    float leerHumedad() {
      return dht.readHumidity();
    }

    const char* nombreTemperatura() {
      return "Temperatura";
    }

    const char* nombreHumedad() {
      return "Humedad";
    }

    // ==================================================
    // CONTROL CAMBIO TEMPERATURA
    // ==================================================

    bool haCambiadoTemperatura() {
      float actual = leerTemperatura();
      if (abs(actual - ultimaTemperatura) >= umbralTemp) {
        ultimaTemperatura = actual;
        return true;
      }
      return false;
    }

    float obtenerUltimaTemperatura() {
      return ultimaTemperatura;
    }

    // ==================================================
    // CONTROL CAMBIO HUMEDAD
    // ==================================================

    bool haCambiadoHumedad() {
      float actual = leerHumedad();
      if (abs(actual - ultimaHumedad) >= umbralHum) {
        ultimaHumedad = actual;
        return true;
      }
      return false;
    }

    float obtenerUltimaHumedad() {
      return ultimaHumedad;
    }
};

#endif