#ifndef ISENSOR_H
#define ISENSOR_H

class ISensor {

  public:
    virtual float leer() = 0;
    virtual const char* nombre() = 0;
    virtual bool haCambiado() = 0;
    virtual float obtenerUltimoValor() = 0;
};

#endif