#ifndef FUNCIONES_QUINTAS_H_INCLUDED
#define FUNCIONES_QUINTAS_H_INCLUDED

#include "funciones_grupo.h"

int filtroNegativo(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, short verbose);
int filtroEscalaGrises(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, short verbose);
int filtroEspejarH(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, short verbose);
int filtroEspejarV(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, short verbose);
int filtroComodin(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, short verbose);
int filtroColumnas(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, int numColumnas, short verbose);

#endif // FUNCIONES_QUINTAS_H_INCLUDED
