#ifndef IACTUADOR_H
#define IACTUADOR_H

class IActuador {
  public:
    virtual void encender(unsigned long duracion) = 0;
    virtual void apagar() = 0;
    virtual void actualizar() = 0;
    virtual bool estaEncendido() = 0;
};

#endif