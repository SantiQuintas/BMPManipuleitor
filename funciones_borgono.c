
#include "funciones_borgono.h"

int filtroRotarD(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, short verbose)
{
    Pixel** pixelRotado;

    if(verbose == 1) printf("\n[INFO] Aplicando filtro: rotar-derecha");

    if(!bmpReservarPixeles(&pixelRotado, h.alto, h.ancho))
    {
        return ERROR_DE_MEMORIA;
    }

    for(int fila = 0; fila < h.alto; fila++)
    {
        for(int col = 0; col < h.ancho; col++)
        {
            int nueva_fila = h.ancho - col - 1;
            int nueva_col = fila;

            pixelRotado[nueva_fila][nueva_col] = pixeles[fila][col];
        }
    }

    HeaderBMP hRotado = h;
    hRotado.ancho = h.alto;
    hRotado.alto = h.ancho;

    if(verbose == 1) printf("\n[INFO] Guardando resultado: %s", nombreArchivo);

    if(!bmpEscribirPixeles(nombreArchivo, pixelRotado, hRotado))
    {
        bmpLiberarPixeles(pixelRotado, hRotado.alto);
        return ERROR_DE_ARCHIVO;
    }

    if(verbose == 1) printf("\n[INFO] Filtro rotar-derecha completado exitosamente");

    bmpLiberarPixeles(pixelRotado, hRotado.alto);

    return EXITO;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
int filtroRotarI(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, short verbose)
{
    Pixel** pixelRotado;

    if(verbose == 1) printf("\n[INFO] Aplicando filtro: rotar-izquierda");

    if(!bmpReservarPixeles(&pixelRotado, h.alto, h.ancho))
    {
        return ERROR_DE_MEMORIA;
    }

    for (int fila = 0; fila < h.alto; fila++)
    {
        for (int col = 0; col < h.ancho; col++)
        {
            int nueva_fila = col;
            int nueva_col = h.alto - fila - 1;

            pixelRotado[nueva_fila][nueva_col] = pixeles[fila][col];
        }
    }

    HeaderBMP hRotado = h;
    hRotado.ancho = h.alto;
    hRotado.alto = h.ancho;

    if(verbose == 1) printf("\n[INFO] Guardando resultado: %s", nombreArchivo);

    if(!bmpEscribirPixeles(nombreArchivo, pixelRotado, hRotado))
    {
        bmpLiberarPixeles(pixelRotado, hRotado.alto);
        return ERROR_DE_ARCHIVO;
    }

    if(verbose == 1) printf("\n[INFO] Filtro rotar-izquierda completado exitosamente");

    bmpLiberarPixeles(pixelRotado, hRotado.alto);

    return EXITO;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
int filtroConcatenarH(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, Pixel** pixeles2, HeaderBMP h2, short verbose)
{
    Pixel** pixelConcat;

    if(verbose == 1) printf("\n[INFO] Aplicando filtro: concatenar-horizontal");

    int fila_inicio_bmp1;
    int fila_inicio_bmp2;

    HeaderBMP hConcat = h;
    hConcat.ancho = h.ancho + h2.ancho;

    if(h.alto >= h2.alto)
    {
        hConcat.alto = h.alto;
        fila_inicio_bmp1 = 0;
        fila_inicio_bmp2 = (h.alto / 2) - (h2.alto / 2);
    }
    else
    {
        hConcat.alto = h2.alto;
        fila_inicio_bmp1 = (h2.alto / 2) - (h.alto / 2);
        fila_inicio_bmp2 = 0;
    }

    if(!bmpReservarPixeles(&pixelConcat, hConcat.ancho, hConcat.alto))
    {
        return ERROR_DE_MEMORIA;
    }

    Pixel colorRelleno = {238, 153, 68};  // celeste

    /////// PRIMERA IMAGEN:
    if(h2.alto > h.alto)
    {
        rellenarColor(pixelConcat, 0, fila_inicio_bmp1, 0, h.ancho, colorRelleno);
        rellenarColor(pixelConcat, h.alto + fila_inicio_bmp1, hConcat.alto, 0, h.ancho, colorRelleno);
    }

    for(int fila = fila_inicio_bmp1; fila < h.alto + fila_inicio_bmp1; fila++)
    {
        for(int col = 0; col < h.ancho; col++)
        {
            pixelConcat[fila][col] = pixeles[fila - fila_inicio_bmp1][col];
        }
    }

    /////// SEGUNDA IMAGEN:
    if(h.alto > h2.alto)
    {
        rellenarColor(pixelConcat, 0, fila_inicio_bmp2, h.ancho, hConcat.ancho, colorRelleno);
        rellenarColor(pixelConcat, h2.alto + fila_inicio_bmp2, hConcat.alto, h.ancho, hConcat.ancho, colorRelleno);
    }

    for(int fila = fila_inicio_bmp2; fila < h2.alto + fila_inicio_bmp2; fila++)
    {
        for(int col = h.ancho; col < hConcat.ancho; col++)
        {
            pixelConcat[fila][col] = pixeles2[fila - fila_inicio_bmp2][col - h.ancho];
        }
    }

    if(verbose == 1) printf("\n[INFO] Guardando resultado: %s", nombreArchivo);

    if(!bmpEscribirPixeles(nombreArchivo, pixelConcat, hConcat))
    {
        bmpLiberarPixeles(pixelConcat, hConcat.alto);
        return ERROR_DE_ARCHIVO;
    }

    if(verbose == 1) printf("\n[INFO] Filtro concatenar-horizontal completado exitosamente");

    bmpLiberarPixeles(pixelConcat, hConcat.alto);

    return EXITO;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
int filtroConcatenarV(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, Pixel** pixeles2, HeaderBMP h2, short verbose)
{
    Pixel** pixelConcat;

    if(verbose == 1) printf("\n[INFO] Aplicando filtro: concatenar-vertical");

    int col_inicio_bmp1;
    int col_inicio_bmp2;

    HeaderBMP hConcat = h;
    hConcat.alto = h.alto + h2.alto;

    if(h.ancho >= h2.ancho)
    {
        hConcat.ancho = h.ancho;
        col_inicio_bmp1 = 0;
        col_inicio_bmp2 = (h.ancho - h2.ancho) / 2;
    }
    else
    {
        hConcat.ancho = h2.ancho;
        col_inicio_bmp1 = (h2.ancho - h.ancho) / 2;
        col_inicio_bmp2 = 0;
    }

    if(!bmpReservarPixeles(&pixelConcat, hConcat.ancho, hConcat.alto))
    {
        return ERROR_DE_MEMORIA;
    }

    Pixel colorRelleno = {238, 153, 68};

    /////// PRIMERA IMAGEN (ARRIBA):
    if(h.ancho < hConcat.ancho)
    {
        rellenarColor(pixelConcat, 0, h.alto, 0, col_inicio_bmp1, colorRelleno);
        rellenarColor(pixelConcat, 0, h.alto, col_inicio_bmp1 + h.ancho, hConcat.ancho, colorRelleno);
    }

    for(int fila = 0; fila < h.alto; fila++)
    {
        for(int col = 0; col < h.ancho; col++)
        {
            pixelConcat[fila][col + col_inicio_bmp1] = pixeles[fila][col];
        }
    }

    /////// SEGUNDA IMAGEN (ABAJO):
    if(h2.ancho < hConcat.ancho)
    {
        rellenarColor(pixelConcat, h.alto, hConcat.alto, 0, col_inicio_bmp2, colorRelleno);
        rellenarColor(pixelConcat, h.alto, hConcat.alto, col_inicio_bmp2 + h2.ancho, hConcat.ancho, colorRelleno);
    }

    for(int fila = 0; fila < h2.alto; fila++)
    {
        for(int col = 0; col < h2.ancho; col++)
        {
            pixelConcat[fila + h.alto][col + col_inicio_bmp2] = pixeles2[fila][col];
        }
    }

    if(verbose == 1) printf("\n[INFO] Guardando resultado: %s", nombreArchivo);

    if(!bmpEscribirPixeles(nombreArchivo, pixelConcat, hConcat))
    {
        bmpLiberarPixeles(pixelConcat, hConcat.alto);
        return ERROR_DE_ARCHIVO;
    }

    if(verbose == 1) printf("\n[INFO] Filtro concatenar-vertical completado exitosamente");

    bmpLiberarPixeles(pixelConcat, hConcat.alto);

    return EXITO;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
void rellenarColor(Pixel** pixeles, int fila_inicio, int fila_fin, int col_inicio, int col_fin, Pixel color)
{
    for(int fila = fila_inicio; fila < fila_fin; fila++)
    {
        for(int col = col_inicio; col < col_fin; col++)
        {
            pixeles[fila][col] = color;
        }
    }
}
