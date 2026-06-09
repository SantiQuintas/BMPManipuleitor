
#include "funciones_quintas.h"

int filtroNegativo(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, short verbose)
{
    Pixel** pixelCopia;

    if(verbose == 1) printf("\n[INFO] Aplicando filtro: negativo");

    if(!bmpReservarPixeles(&pixelCopia, h.ancho, h.alto))
    {
        return ERROR_DE_MEMORIA;
    }

    for(int fila = 0; fila < h.alto; fila++)
    {
        for (int col = 0; col < h.ancho; col++)
        {
            pixelCopia[fila][col].r = (unsigned char)(255 - pixeles[fila][col].r);
            pixelCopia[fila][col].g = (unsigned char)(255 - pixeles[fila][col].g);
            pixelCopia[fila][col].b = (unsigned char)(255 - pixeles[fila][col].b);
        }
    }

    if(verbose == 1) printf("\n[INFO] Guardando resultado: %s", nombreArchivo);

    if(!bmpEscribirPixeles(nombreArchivo, pixelCopia, h))
    {
        bmpLiberarPixeles(pixelCopia, h.alto);
        return ERROR_DE_ARCHIVO;
    }

    if(verbose == 1) printf("\n[INFO] Filtro negativo completado exitosamente");

    bmpLiberarPixeles(pixelCopia, h.alto);

    return EXITO;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
int filtroEscalaGrises(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, short verbose)
{
    Pixel** pixelCopia;

    if(verbose == 1) printf("\n[INFO] Aplicando filtro: escala-de-grises");

    if(!bmpReservarPixeles(&pixelCopia, h.ancho, h.alto))
    {
        return ERROR_DE_MEMORIA;
    }

    for (int fila = 0; fila < h.alto; fila++)
    {
        for (int col = 0; col < h.ancho; col++)
        {
            // valor con tono gris = 0.299R + 0.587G + 0.114B
            unsigned char gris = (unsigned char)(
                                     0.299 * pixeles[fila][col].r +
                                     0.587 * pixeles[fila][col].g +
                                     0.114 * pixeles[fila][col].b
                                 );

            pixelCopia[fila][col].r = gris;
            pixelCopia[fila][col].g = gris;
            pixelCopia[fila][col].b = gris;
        }
    }

    if(verbose == 1) printf("\n[INFO] Guardando resultado: %s", nombreArchivo);

    if(!bmpEscribirPixeles(nombreArchivo, pixelCopia, h))
    {
        bmpLiberarPixeles(pixelCopia, h.alto);
        return ERROR_DE_ARCHIVO;
    }

    if(verbose == 1) printf("\n[INFO] Filtro escala-de-grises completado exitosamente");

    bmpLiberarPixeles(pixelCopia, h.alto);

    return EXITO;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
int filtroEspejarH(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, short verbose)
{
    Pixel** pixelCopia;

    if(verbose == 1) printf("\n[INFO] Aplicando filtro: espejar-horizontal");

    if(!bmpReservarPixeles(&pixelCopia, h.ancho, h.alto))
    {
        return ERROR_DE_MEMORIA;
    }

    for (int fila = 0; fila < h.alto; fila++)
    {
        for (int col = 0; col < h.ancho; col++)
        {
            int col_espejada = h.ancho - col - 1;

            pixelCopia[fila][col] = pixeles[fila][col_espejada];
        }
    }

    if(verbose == 1) printf("\n[INFO] Guardando resultado: %s", nombreArchivo);

    if(!bmpEscribirPixeles(nombreArchivo, pixelCopia, h))
    {
        bmpLiberarPixeles(pixelCopia, h.alto);
        return ERROR_DE_ARCHIVO;
    }

    if(verbose == 1) printf("\n[INFO] Filtro espejar-horizontal completado exitosamente");

    bmpLiberarPixeles(pixelCopia, h.alto);

    return EXITO;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
int filtroEspejarV(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, short verbose)
{
    Pixel** pixelCopia;

    if(verbose == 1) printf("\n[INFO] Aplicando filtro: espejar-vertical");

    if(!bmpReservarPixeles(&pixelCopia, h.ancho, h.alto))
    {
        return ERROR_DE_MEMORIA;
    }

    for (int fila = 0; fila < h.alto; fila++)
    {
        for (int col = 0; col < h.ancho; col++)
        {
            int fil_espejada = h.alto - fila - 1;

            pixelCopia[fila][col].r = pixeles[fil_espejada][col].r;
            pixelCopia[fila][col].g = pixeles[fil_espejada][col].g;
            pixelCopia[fila][col].b = pixeles[fil_espejada][col].b;
        }
    }

    if(verbose == 1) printf("\n[INFO] Guardando resultado: %s", nombreArchivo);

    if(!bmpEscribirPixeles(nombreArchivo, pixelCopia, h))
    {
        bmpLiberarPixeles(pixelCopia, h.alto);
        return ERROR_DE_ARCHIVO;
    }

    if(verbose == 1) printf("\n[INFO] Filtro espejar-vertical completado exitosamente");

    bmpLiberarPixeles(pixelCopia, h.alto);

    return EXITO;
}

int filtroComodin(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, short verbose)
{
    Pixel** pixelCopia;

    if(verbose == 1) printf("\n[INFO] Aplicando filtro: comodin");

    if(!bmpReservarPixeles(&pixelCopia, h.ancho, h.alto))
    {
        return ERROR_DE_MEMORIA;
    }

    for(int fila = 0; fila < h.alto; fila++)
    {
        for(int col = 0; col < h.ancho; col++)
        {
            int rSepia = (pixeles[fila][col].r * 393 + pixeles[fila][col].g * 769 + pixeles[fila][col].b * 189) / 1000;
            int gSepia = (pixeles[fila][col].r * 349 + pixeles[fila][col].g * 686 + pixeles[fila][col].b * 168) / 1000;
            int bSepia = (pixeles[fila][col].r * 272 + pixeles[fila][col].g * 534 + pixeles[fila][col].b * 131) / 1000;

            pixelCopia[fila][col].r = (rSepia > 255) ? 255 : rSepia;
            pixelCopia[fila][col].g = (gSepia > 255) ? 255 : gSepia;
            pixelCopia[fila][col].b = (bSepia > 255) ? 255 : bSepia;
        }
    }

    if(verbose == 1) printf("\n[INFO] Guardando resultado: %s", nombreArchivo);

    if(!bmpEscribirPixeles(nombreArchivo, pixelCopia, h))
    {
        bmpLiberarPixeles(pixelCopia, h.alto);
        return ERROR_DE_ARCHIVO;
    }

    if(verbose == 1) printf("\n[INFO] Filtro comodin completado exitosamente");

    bmpLiberarPixeles(pixelCopia, h.alto);

    return EXITO;
}

int filtroColumnas(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, int numCol, short verbose)
{
    Pixel** pixelCopia;


    if(verbose == 1) printf("\n[INFO] Aplicando filtro: columnas-tonalidad");

    if(!bmpReservarPixeles(&pixelCopia, h.ancho, h.alto))
    {
        return ERROR_DE_MEMORIA;
    }

    int espacioColumna = h.ancho/numCol;
    int sobrantes = h.ancho%numCol;
    int anterior = 0;
    int color;
    int i=1;

    float factor = 1.0 + (50/ 200.0);

    while (i<numCol+1)
    {
        if(i==numCol)
            espacioColumna+=sobrantes;
        for(int col=anterior; col<anterior+espacioColumna; col++)
        {

            for(int fila=0; fila<h.alto; fila++)
            {


                color= i%3;

                if(color==0) //Azul
                {
                    pixelCopia[fila][col].r = pixeles[fila][col].r;
                    pixelCopia[fila][col].g = pixeles[fila][col].g;

                    //nuevo_valor = 128 + (valor_original - 128) * factor
                    int b = (int)(pixeles[fila][col].b * factor);

                    //Asegurar que los valores estén en el rango 0-255
                    pixelCopia[fila][col].b = (unsigned char)(b < 0 ? 0 : (b > 255 ? 255 : b));


                }
                if(color==1) //Verde
                {
                    pixelCopia[fila][col].r = pixeles[fila][col].r;
                    pixelCopia[fila][col].b = pixeles[fila][col].b;

                    int g = (int)(pixeles[fila][col].g * factor);

                    pixelCopia[fila][col].g = (unsigned char)(g < 0 ? 0 : (g > 255 ? 255 : g));
                }
                if(color==2) //Rojo
                {

                    pixelCopia[fila][col].b = pixeles[fila][col].b;
                    pixelCopia[fila][col].g = pixeles[fila][col].g;

                    int r = (int)(pixeles[fila][col].r * factor);

                    pixelCopia[fila][col].r = (unsigned char)(r < 0 ? 0 : (r > 255 ? 255 : r));

                }

            }
        }
        anterior+=espacioColumna;
        i++;
    }

    if(verbose == 1) printf("\n[INFO] Guardando resultado: %s", nombreArchivo);

    if(!bmpEscribirPixeles(nombreArchivo, pixelCopia, h))
    {
        bmpLiberarPixeles(pixelCopia, h.alto);
        return ERROR_DE_ARCHIVO;
    }

    if(verbose == 1) printf("\n[INFO] Filtro columnas-tonalidad completado exitosamente");
    bmpLiberarPixeles(pixelCopia, h.alto);


    return EXITO;

}
