
#include "funciones_ocampo.h"

int filtroAumentarContraste(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, int porcentaje, short verbose)
{
    Pixel** pixelCopia;

    if(verbose == 1) printf("\n[INFO] Aplicando filtro: aumentar-contraste");

    if(!bmpReservarPixeles(&pixelCopia, h.ancho, h.alto))
    {
        return ERROR_DE_MEMORIA;
    }

    //Pasaje de porcentaje a factor (0% = 1.0(no cambia), 100% = 1.50 - se evita aumentar el contraste mas del 50% del original)
    float factor = 1.0 + (porcentaje / 200.0);

    for(int fila = 0; fila < h.alto; fila++)
    {
        for (int col = 0; col < h.ancho; col++)
        {
            //nuevo_valor = 128 + (valor_original - 128) * factor
            int r = (int)(128 + (pixeles[fila][col].r - 128) * factor);
            int g = (int)(128 + (pixeles[fila][col].g - 128) * factor);
            int b = (int)(128 + (pixeles[fila][col].b - 128) * factor);

            //Asegurar que los valores estén en el rango 0-255
            pixelCopia[fila][col].r = (unsigned char)(r < 0 ? 0 : (r > 255 ? 255 : r));
            pixelCopia[fila][col].g = (unsigned char)(g < 0 ? 0 : (g > 255 ? 255 : g));
            pixelCopia[fila][col].b = (unsigned char)(b < 0 ? 0 : (b > 255 ? 255 : b));
        }
    }

    if(verbose == 1) printf("\n[INFO] Guardando resultado: %s", nombreArchivo);

    if(!bmpEscribirPixeles(nombreArchivo, pixelCopia, h))
    {
        bmpLiberarPixeles(pixelCopia, h.alto);
        return ERROR_DE_ARCHIVO;
    }

    if(verbose == 1) printf("\n[INFO] Filtro aumentar-contraste completado exitosamente");

    bmpLiberarPixeles(pixelCopia, h.alto);

    return EXITO;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
int filtroReducirContraste(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, int porcentaje, short verbose)
{
    Pixel** pixelCopia;

    if(verbose == 1) printf("\n[INFO] Aplicando filtro: reducir-contraste");

    if(!bmpReservarPixeles(&pixelCopia, h.ancho, h.alto))
    {
        return ERROR_DE_MEMORIA;
    }

    //Pasaje de porcentaje a factor (0% = 1.0(no cambia), 100% = 0.50 - si se reduce el contraste mas del 50% de la imagen se vuelve practicamente gris)
    float factor = 1.0 - (porcentaje / 200.0);

    for(int fila = 0; fila < h.alto; fila++)
    {
        for (int col = 0; col < h.ancho; col++)
        {
            //nuevo_valor = 128 + (valor_original - 128) * factor
            pixelCopia[fila][col].r = (unsigned char)(128 + (pixeles[fila][col].r - 128) * factor);
            pixelCopia[fila][col].g = (unsigned char)(128 + (pixeles[fila][col].g - 128) * factor);
            pixelCopia[fila][col].b = (unsigned char)(128 + (pixeles[fila][col].b - 128) * factor);
        }
    }

    if(verbose == 1) printf("\n[INFO] Guardando resultado: %s", nombreArchivo);

    if(!bmpEscribirPixeles(nombreArchivo, pixelCopia, h))
    {
        bmpLiberarPixeles(pixelCopia, h.alto);
        return ERROR_DE_ARCHIVO;
    }

    if(verbose == 1) printf("\n[INFO] Filtro reducir-contraste completado exitosamente");

    bmpLiberarPixeles(pixelCopia, h.alto);

    return EXITO;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
int filtroTonalidad(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, int porcentaje, char* nombreFiltro, short verbose)
{
    Pixel** pixelCopia;

    char copiaNombreFiltro[48];
    strcpy(copiaNombreFiltro,nombreFiltro+2);
    char* tipo = strchr(copiaNombreFiltro,'-') + 1; //pos siguiente al -
    tipo[strlen(tipo) - 1] = '\0';

    if(verbose == 1) printf("\n[INFO] Aplicando filtro: tonalidad-%s", tipo);

    if(!bmpReservarPixeles(&pixelCopia, h.ancho, h.alto))
    {
        return ERROR_DE_MEMORIA;
    }

    //Pasaje de porcentaje a factor (0% = 1.0(no cambia), 100% = 1.50 - se evita cambiar la tonalidad mas del 50% de la imagen)
    float factor = 1.0 + (porcentaje / 200.0);

    for(int fila = 0; fila < h.alto; fila++)
    {
        for (int col = 0; col < h.ancho; col++)
        {
            if(strcmp(tipo,"azul") == 0)
            {
                pixelCopia[fila][col].r = pixeles[fila][col].r;
                pixelCopia[fila][col].g = pixeles[fila][col].g;

                //nuevo_valor = 128 + (valor_original - 128) * factor
                int b = (int)(pixeles[fila][col].b * factor);

                //Asegurar que los valores estén en el rango 0-255
                pixelCopia[fila][col].b = (unsigned char)(b < 0 ? 0 : (b > 255 ? 255 : b));
            }
            else if(strcmp(tipo,"verde") == 0)
            {
                pixelCopia[fila][col].r = pixeles[fila][col].r;
                pixelCopia[fila][col].b = pixeles[fila][col].b;

                int g = (int)(pixeles[fila][col].g * factor);

                pixelCopia[fila][col].g = (unsigned char)(g < 0 ? 0 : (g > 255 ? 255 : g));
            }
            else
            {
                pixelCopia[fila][col].b = pixeles[fila][col].b;
                pixelCopia[fila][col].g = pixeles[fila][col].g;

                int r = (int)(pixeles[fila][col].r * factor);

                pixelCopia[fila][col].r = (unsigned char)(r < 0 ? 0 : (r > 255 ? 255 : r));
            }

        }
    }

    if(verbose == 1) printf("\n[INFO] Guardando resultado: %s", nombreArchivo);

    if(!bmpEscribirPixeles(nombreArchivo, pixelCopia, h))
    {
        bmpLiberarPixeles(pixelCopia, h.alto);
        return ERROR_DE_ARCHIVO;
    }

    if(verbose == 1) printf("\n[INFO] Filtro tonalidad-%s completado exitosamente", tipo);
    bmpLiberarPixeles(pixelCopia, h.alto);

    return EXITO;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
int filtroRecortar(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, int porcentaje, short verbose)
{
    Pixel** pixelCopia;

    if(verbose == 1) printf("\n[INFO] Aplicando filtro: recortar");

    float factor = (porcentaje / 100.0);

    HeaderBMP hCopia = h;
    if(factor != 0)
    {
        hCopia.alto = h.alto * factor;
        hCopia.ancho = h.ancho * factor;
    }
    else
    {
        hCopia.alto = 1;
        hCopia.ancho = 1;
    }

    if(!bmpReservarPixeles(&pixelCopia, hCopia.ancho, hCopia.alto))
    {
        return ERROR_DE_MEMORIA;
    }

    for(int fila = 0; fila < hCopia.alto; fila++)
    {
        for(int col = 0; col < hCopia.ancho; col++)
        {
            pixelCopia[fila][col] = pixeles[fila][col];
        }
    }

    if(verbose == 1) printf("\n[INFO] Guardando resultado: %s", nombreArchivo);

    if(!bmpEscribirPixeles(nombreArchivo, pixelCopia, hCopia))
    {
        bmpLiberarPixeles(pixelCopia, hCopia.alto);
        return ERROR_DE_ARCHIVO;
    }

    if(verbose == 1) printf("\n[INFO] Filtro recortar completado exitosamente");

    bmpLiberarPixeles(pixelCopia, hCopia.alto);

    return EXITO;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
int filtroAchicar(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h, int porcentaje, short verbose)
{
    Pixel** pixelCopia;

    if(verbose == 1) printf("\n[INFO] Aplicando filtro: achicar");

    float factor = (porcentaje / 100.0);

    HeaderBMP hCopia = h;
    if(factor != 0)
    {
        hCopia.alto = h.alto * factor;
        hCopia.ancho = h.ancho * factor;
    }
    else
    {
        hCopia.alto = 1;
        hCopia.ancho = 1;
    }

    if(!bmpReservarPixeles(&pixelCopia, hCopia.ancho, hCopia.alto))
    {
        return ERROR_DE_MEMORIA;
    }

    float saltoF = (float)h.alto / hCopia.alto; // cuantos pixeles originales por pixel nuevo
    float saltoC = (float)h.ancho / hCopia.ancho;

    for(int fila = 0; fila < hCopia.alto; fila++)
    {
        for(int col = 0; col < hCopia.ancho; col++)
        {
            int fila_orig = fila * saltoF; // calcular pos en img original
            int col_orig = col * saltoC;

            if(fila_orig >= h.alto) //verificar limites
            {
                fila_orig = h.alto - 1;
            }
            if(col_orig >= h.ancho)
            {
                col_orig = h.ancho - 1;
            }

            pixelCopia[fila][col] = pixeles[fila_orig][col_orig];
        }
    }

    if(verbose == 1) printf("\n[INFO] Guardando resultado: %s", nombreArchivo);

    if(!bmpEscribirPixeles(nombreArchivo, pixelCopia, hCopia))
    {
        bmpLiberarPixeles(pixelCopia, hCopia.alto);
        return ERROR_DE_ARCHIVO;
    }

    if(verbose == 1) printf("\n[INFO] Filtro achicar completado exitosamente");
    bmpLiberarPixeles(pixelCopia, hCopia.alto);

    return EXITO;
}
