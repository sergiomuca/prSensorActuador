#ifndef ACTSERVOMOTOR_H
#define ACTSERVOMOTOR_H

#include <Arduino.h>
#include <Servo.h>
#include "IActuador.h"
#include "PantallaLCD.h"

class ActServoMotor : public IActuador {
  private:
    Servo miServo;
    uint8_t pin;
    bool vallaAbierta;
    unsigned long tiempoValla;
    unsigned long duracionAbierta;
    unsigned long tiempoPorDefecto; // <- Guardamos el tiempo estándar aquí
    
    PantallaLCD& lcd; 

  public:
    // Agregamos 'tiempoDefault' al final del constructor (por ejemplo, 5000 ms)
    ActServoMotor(uint8_t pin, PantallaLCD& lcdObjeto, unsigned long tiempoDefault = 5000) 
      : pin(pin), lcd(lcdObjeto), tiempoPorDefecto(tiempoDefault) {
      vallaAbierta = false;
      tiempoValla = 0;
      duracionAbierta = 0;
    }

    void iniciar() {
      miServo.attach(pin);
      miServo.write(0); 
    }

    // Sobrecargamos el método encender de la interfaz IActuador
    void encender(unsigned long duracion) override {
      duracionAbierta = duracion;
      tiempoValla = millis();
      vallaAbierta = true;
      
      miServo.write(90); 
      lcd.mostrarTemporal("VALLA", "ABIERTA", 1500);
    }

    // NUEVO MÉTODO: Permite abrir la valla usando el tiempo por defecto de la clase
    void encender() {
      encender(tiempoPorDefecto); 
    }

    void apagar() override {
      miServo.write(0); 
      vallaAbierta = false;
      lcd.mostrarTemporal("VALLA", "CERRANDO", 1500);
    }

    void actualizar() override {
      if (vallaAbierta && (millis() - tiempoValla >= duracionAbierta)) {
        apagar(); 
      }
    }

    bool estaEncendido() override {
      return vallaAbierta;
    }

    void write(int angulo) {
      miServo.write(angulo);
    }
};

#endif