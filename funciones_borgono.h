#ifndef FUNCIONES_BORGONO_H_INCLUDED
#define FUNCIONES_BORGONO_H_INCLUDED

#include "funciones_grupo.h"

int filtroRotarD(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, short verbose);
int filtroRotarI(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, short verbose);
int filtroConcatenarH(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, Pixel** pixeles2, HeaderBMP h2, short verbose);
int filtroConcatenarV(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, Pixel** pixeles2, HeaderBMP h2, short verbose);
void rellenarColor(Pixel** pixeles, int fila_inicio, int fila_fin, int col_inicio, int col_fin, Pixel color);

#endif // FUNCIONES_BORGONO_H_INCLUDED
