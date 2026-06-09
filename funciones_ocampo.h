#ifndef FUNCIONES_OCAMPO_H_INCLUDED
#define FUNCIONES_OCAMPO_H_INCLUDED

#include "funciones_grupo.h"

int filtroAumentarContraste(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, int porcentaje, short verbose);
int filtroReducirContraste(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, int porcentaje, short verbose);
int filtroTonalidad(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, int porcentaje, char* nombreFiltro, short verbose);
int filtroRecortar(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, int porcentaje, short verbose);
int filtroAchicar(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, int porcentaje, short verbose);

#endif // FUNCIONES_OCAMPO_H_INCLUDED
