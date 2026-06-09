
#include "funciones_grupo.h"


///////////////////////////// HEADERS DE BMP /////////////////////////////
bool bmpLeerHeader(const char* nombreArchivo, HeaderBMP* h)
{
    bool headerLeido = true;
    FILE* f = fopen(nombreArchivo, "rb");

    if(!f)
    {
        headerLeido = false;
        return headerLeido;
    }

    if(!fread(&h->tipo, sizeof(unsigned short), 1, f))
    {
        fclose(f); //en caso de fallar el primer fread, ya se retorna que hubo fallo al leer
        headerLeido = false;
        return headerLeido;
    }
    fread(&h->tamano_archivo, sizeof(unsigned int), 1, f);
    fread(&h->reservado, sizeof(unsigned int), 1, f);
    fread(&h->inicio_imagen, sizeof(unsigned int), 1, f);
    fread(&h->tamano_cabecera, sizeof(unsigned int), 1, f);
    fread(&h->ancho, sizeof(unsigned int), 1, f);
    fread(&h->alto, sizeof(unsigned int), 1, f);
    fread(&h->planos, sizeof(unsigned short), 1, f);
    fread(&h->bits_por_pixel, sizeof(unsigned short), 1, f);
    fread(&h->compresion, sizeof(unsigned int), 1, f);
    fread(&h->tamano_imagen, sizeof(unsigned int), 1, f);
    fread(&h->resolucion_horizontal, sizeof(unsigned int), 1, f);
    fread(&h->resolucion_vertical, sizeof(unsigned int), 1, f);
    fread(&h->colores_en_paleta, sizeof(unsigned int), 1, f);
    fread(&h->colores_importantes, sizeof(unsigned int), 1, f);

    fclose(f);
    return headerLeido;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
int bmpLeerPixeles(const char* nombreArchivo, HeaderBMP* h, Pixel*** imagen, short verbose)
{
    FILE* f = fopen(nombreArchivo, "rb");
    if(!f)
    {
        return ERROR_DE_ARCHIVO;
    }

    fseek(f, h->inicio_imagen, SEEK_SET); // byte donde empiezan los píxeles

    if(verbose == 1) printf("\n[INFO] Reservando memoria para matriz %dx%d...", h->ancho, h->alto);

    if (!bmpReservarPixeles(imagen, h->ancho, h->alto))
    {
        fclose(f);
        return ERROR_DE_MEMORIA;
    }

    if(verbose == 1) printf("\n[INFO] Memoria reservada exitosamente (%d pixeles)", h->ancho * h->alto);

    if(verbose == 1) printf("\n[INFO] Leyendo datos de imagen...");

    int padding = (4 - ((h->ancho * 3) % 4)) % 4; // calculo padding

    for (int fila = 0; fila < h->alto; fila++) // lee pixeles fila por fila
    {
        for (int col = 0; col < h->ancho; col++)
        {
            if(!fread(&((*imagen)[fila][col]), sizeof(Pixel), 1, f))
            {
                fclose(f);
                return ERROR_DE_ARCHIVO;
            }
        }
        fseek(f, padding, SEEK_CUR); // salta el padding
    }

    if(verbose == 1) printf("\n[INFO] Datos cargados correctamente");

    fclose(f);
    return EXITO;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
void bmpLiberarPixeles(Pixel** pixeles, int tamano)
{
    if(!pixeles)
    {
        return;
    }

    for (int i = 0; i < tamano; i++)
    {
        free(pixeles[i]);
    }
    free(pixeles);
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
bool bmpReservarPixeles(Pixel*** imagen, int ancho, int alto)
{
    bool imagenReservada = true;

    *imagen = malloc(alto * sizeof(Pixel*));

    if (!(*imagen))
    {
        imagenReservada = false;
    }

    int i = 0;

    while(i < alto && imagenReservada)
    {
        (*imagen)[i] = malloc(ancho * sizeof(Pixel));
        if (!(*imagen)[i])
        {
            bmpLiberarPixeles(*imagen, i);
            imagenReservada = false;
        }
        i++;
    }

    return imagenReservada;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
bool bmpEscribirPixeles(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h)
{
    FILE *f = fopen(nombreArchivo, "wb");
    if (!f)
    {
        perror("Error al crear archivo de salida");
        return false;
    }

    // calculo de padding
    int bytesPorFila = h.ancho * 3;

    int paddingPorFila = bytesPorFila % 4;  // cuantos bytes faltan para ser multiplo de 4

    if (paddingPorFila > 0)
    {
        paddingPorFila = 4 - paddingPorFila;  // Bytes que necesitamos agregar
    }

    int bytesTotalesPorFila = bytesPorFila + paddingPorFila;

    // actualizo tamaños en el header
    h.tamano_archivo = h.inicio_imagen + bytesTotalesPorFila * h.alto;
    h.tamano_imagen = bytesTotalesPorFila * h.alto;
    h.inicio_imagen=54;
    h.tamano_cabecera=40;





    // escribir header
    if(!fwrite(&h.tipo, sizeof(unsigned short), 1, f))
    {
        fclose(f);
        return false;
    }
    fwrite(&h.tamano_archivo, sizeof(unsigned int), 1, f);
    fwrite(&h.reservado, sizeof(unsigned int), 1, f);
    fwrite(&h.inicio_imagen, sizeof(unsigned int), 1, f);
    fwrite(&h.tamano_cabecera, sizeof(unsigned int), 1, f);
    fwrite(&h.ancho, sizeof(unsigned int), 1, f);
    fwrite(&h.alto, sizeof(unsigned int), 1, f);
    fwrite(&h.planos, sizeof(unsigned short), 1, f);
    fwrite(&h.bits_por_pixel, sizeof(unsigned short), 1, f);
    fwrite(&h.compresion, sizeof(unsigned int), 1, f);
    fwrite(&h.tamano_imagen, sizeof(unsigned int), 1, f);
    fwrite(&h.resolucion_horizontal, sizeof(unsigned int), 1, f);
    fwrite(&h.resolucion_vertical, sizeof(unsigned int), 1, f);
    fwrite(&h.colores_en_paleta, sizeof(unsigned int), 1, f);
    fwrite(&h.colores_importantes, sizeof(unsigned int), 1, f);

    // escribo el resto de pixeles
    unsigned char paddingBytes[3] = {0, 0, 0};   // bytes de relleno en caso de haber padding

    for(int fila = 0; fila < h.alto; fila++)
    {
        if(fwrite(pixeles[fila], sizeof(Pixel), h.ancho, f) != h.ancho)
        {
            fclose(f);
            return false;
        }

        if(paddingPorFila > 0)
        {
            if(fwrite(paddingBytes, 1, paddingPorFila, f) != paddingPorFila)
            {
                fclose(f);
                return false;
            }
        }
    }

    fclose(f);
    return true;
}
///////////////////////////// HEADERS PARA PROCESAR ARGUMENTOS /////////////////////////////
void inicializarConfiguracion(Configuracion* config)
{
    // inicializo campos de bmp
    config->cantidad_archivos = 0;

    for (int i = 0; i < 2; i++)
    {
        config->archivos[i][0] = '\0';  // inicializo en strings vacios para evitar cualquier problema
    }

    // inicializar nombres de comandos
    config->negativo.nombre = "--negativo";
    config->escala_grises.nombre = "--escala-de-grises";
    config->espejar_horizontal.nombre = "--espejar-horizontal";
    config->espejar_vertical.nombre = "--espejar-vertical";
    config->rotar_derecha.nombre = "--rotar-derecha";
    config->rotar_izquierda.nombre = "--rotar-izquierda";
    config->concatenar_horizontal.nombre = "--concatenar-horizontal";
    config->concatenar_vertical.nombre = "--concatenar-vertical";
    config->comodin.nombre = "--comodin";
    config->info.nombre = "--info";
    config->validar.nombre = "--validar";
    config->help.nombre = "--help";
    config->verbose.nombre = "--verbose";
    config->aumentar_contraste.nombre = "--aumentar-contraste=";
    config->reducir_contraste.nombre = "--reducir-contraste=";
    config->tonalidad_azul.nombre = "--tonalidad-azul=";
    config->tonalidad_verde.nombre = "--tonalidad-verde=";
    config->tonalidad_roja.nombre = "--tonalidad-roja=";
    config->recortar.nombre = "--recortar=";
    config->achicar.nombre = "--achicar=";
    config->columnas.nombre = "--columnas=";

    // inicializar tipos
    config->negativo.conParametro = false;
    config->escala_grises.conParametro = false;
    config->espejar_horizontal.conParametro = false;
    config->espejar_vertical.conParametro = false;
    config->rotar_derecha.conParametro = false;
    config->rotar_izquierda.conParametro = false;
    config->concatenar_horizontal.conParametro = false;
    config->concatenar_vertical.conParametro = false;
    config->comodin.conParametro = false;
    config->info.conParametro = false;
    config->validar.conParametro = false;
    config->help.conParametro = false;
    config->verbose.conParametro = false;
    config->aumentar_contraste.conParametro = true;
    config->reducir_contraste.conParametro = true;
    config->tonalidad_azul.conParametro = true;
    config->tonalidad_verde.conParametro = true;
    config->tonalidad_roja.conParametro = true;
    config->recortar.conParametro = true;
    config->achicar.conParametro = true;
    config->columnas.conParametro = true;

    // inicializar valores de comandos
    config->negativo.valor = -1;
    config->info.valor = -1;
    config->validar.valor = -1;
    config->help.valor = -1;
    config->verbose.valor = -1;
    config->escala_grises.valor = -1;
    config->espejar_horizontal.valor = -1;
    config->espejar_vertical.valor = -1;
    config->rotar_derecha.valor = -1;
    config->rotar_izquierda.valor = -1;
    config->concatenar_horizontal.valor = -1;
    config->concatenar_vertical.valor = -1;
    config->comodin.valor = -1;
    config->aumentar_contraste.valor = -1;
    config->reducir_contraste.valor = -1;
    config->tonalidad_azul.valor = -1;
    config->tonalidad_verde.valor = -1;
    config->tonalidad_roja.valor = -1;
    config->recortar.valor = -1;
    config->achicar.valor = -1;
    config->columnas.valor = -1;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
int procesarImagen(int argc, char* argv[])
{
    if(argc < 2)
    {
        printf("\n[INFO] ERROR: Se requiere al menos un argumento BMP\n");
        mostrarHelp();
        return ERROR_DE_ARGUMENTOS;
    }

    Configuracion config;
    inicializarConfiguracion(&config);

    int i = 1;
    bool errorCantidadArchivos = false;

    while(i < argc && !errorCantidadArchivos)
    {
        if(esComando(argv[i]))
        {
            if(!procesarComando(&config, argv[i]))
            {
                printf("\n[INFO] ERROR: argumento [%s] invalido. Continuando...", argv[i]);
            }
        }
        else if(esArchivoBMP(argv[i]))
        {
            if(config.cantidad_archivos < 2)
            {
                strcpy(config.archivos[config.cantidad_archivos], argv[i]);
                config.cantidad_archivos++;
            }
            else
            {
                errorCantidadArchivos = true; //hubo error con los argumentos, superaron max de .bmp
            }
        }
        else
        {
            printf("\n[INFO] ERROR: argumento [%s] invalido. Continuando...", argv[i]);
        }
        i++;
    }

    if(errorCantidadArchivos || !validarConfiguracion(&config))
    {
        if(errorCantidadArchivos) printf("\n[INFO] ERROR: Maximo 2 archivos BMP. Mostrando ayuda...\n");
        mostrarHelp();
        return ERROR_DE_ARGUMENTOS;
    }

    if(config.help.valor == 1) //help tiene prioridad, se muestra por su cuenta y finaliza
    {
        mostrarHelp();
        return EXITO;
    }

    if(config.verbose.valor == 1)
    {
        printf("\n[INFO] Iniciando bmpmanipuleitor...");
        printf("\n[INFO] Argumentos detectados:");
        for(i = 1; i < argc; i++)
        {
            printf(" %s", argv[i]);
        }
    }

    size_t cantArchGen = 0;

    int resultado = aplicarFiltros(&config, &cantArchGen);

    if(config.verbose.valor == 1 && cantArchGen)
    {
        (cantArchGen > 1) ? printf("\n[INFO] Proceso finalizado - %zu archivos generados\n", cantArchGen) : printf("\n[INFO] Proceso finalizado - %zu archivo generado\n", cantArchGen);
    }

    puts("\n\n");

    return resultado;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
bool validarConfiguracion(Configuracion* config)
{
    bool configValida = true;

    if (config->cantidad_archivos == 0 && config->help.valor == -1) //revisa que help no este activo para no mostrarlo 2 veces
    {
        printf("\n[INFO] ERROR: Se requiere al menos un archivo BMP. Mostrando ayuda...\n");
        configValida = false;
    }
    else if(!hayComandosActivos(config) && config->help.valor == -1)
    {
        printf("\n[INFO] ERROR: Se requiere al menos un comando distinto de --verbose si se carga un BMP. Mostrando ayuda...\n");
        configValida = false;
    }
    else if (config->cantidad_archivos == 2 &&
             config->concatenar_horizontal.valor == -1 &&
             config->concatenar_vertical.valor == -1)
    {
        printf("\n[INFO] ERROR: 2 archivos detectados pero sin comando de concatenacion. Mostrando ayuda...\n");
        configValida = false;
    }
    else if ((config->concatenar_horizontal.valor != -1 || config->concatenar_vertical.valor != -1) && config->cantidad_archivos != 2)
    {
        printf("\n[INFO] ERROR: Comandos de concatenacion requieren exactamente 2 archivos. Mostrando ayuda...\n");
        configValida = false;
    }
    return configValida;  // indica que puede continuar con aplicarFiltros
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
bool hayComandosActivos(Configuracion* config)
{
    // verificar si hay al menos un filtro que no sea help o verbose)
    return (config->negativo.valor != -1 ||
            config->escala_grises.valor != -1 ||
            config->espejar_horizontal.valor != -1 ||
            config->espejar_vertical.valor != -1 ||
            config->rotar_derecha.valor != -1 ||
            config->rotar_izquierda.valor != -1 ||
            config->concatenar_horizontal.valor != -1 ||
            config->concatenar_vertical.valor != -1 ||
            config->comodin.valor != -1 ||
            config->aumentar_contraste.valor != -1 ||
            config->reducir_contraste.valor != -1 ||
            config->tonalidad_azul.valor != -1 ||
            config->tonalidad_verde.valor != -1 ||
            config->tonalidad_roja.valor != -1 ||
            config->recortar.valor != -1 ||
            config->achicar.valor != -1 ||
            config->info.valor != -1 ||
            config->validar.valor != -1)||
            config->columnas.valor != -1;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
int aplicarFiltros(Configuracion* config, size_t* cantArchGen)
{

    HeaderBMP header;

    if(config->verbose.valor == 1) printf("\n[INFO] Cargando archivo: %s",config->archivos[0]);

    if(!bmpLeerHeader(config->archivos[0],&header))
    {
        if(config->verbose.valor == 1) printf("\n[INFO] Error: no se pudo leer el archivo %s. Finalizando...\n", config->archivos[0]);
        return ERROR_DE_ARCHIVO;
    }

    if(config->verbose.valor == 1) printf("\n[INFO] Validando header BMP...");

    if(!bmpValidar(&header, config->validar.valor))
    {
        // si validar ya estaba activo, no mostrar el error de vuelta con verbose, se muestra en bmpValidar
        if(config->verbose.valor == 1 && config->validar.valor != 1) printf("\n[INFO] Error: el archivo %s no es valido. Finalizando...\n", config->archivos[0]);
        return FORMATO_BMP_INVALIDO;
    }

    if(config->verbose.valor == 1) printf("\n[INFO] Archivo valido - Dimensiones: %dx%d, Tamanio: %d bytes", header.ancho, header.alto, header.tamano_archivo);

    if(config->info.valor == 1 && config->verbose.valor != 1) //para evitar que muestren info ambos a la vez
    {
        mostrarInfo(header,config->archivos[0]);
    }

    Pixel** pixeles;
    int retorno;

    retorno = bmpLeerPixeles(config->archivos[0], &header, &pixeles, config->verbose.valor);
    if(retorno == ERROR_DE_ARCHIVO)
    {
        printf("\n[INFO] Error al leer el archivo. Finalizando...");
        bmpLiberarPixeles(pixeles, header.alto);
        return ERROR_DE_ARCHIVO;
    }
    else if(retorno == ERROR_DE_MEMORIA)
    {
        printf("\n[INFO] Error al reservar memoria. Finalizando...");
        bmpLiberarPixeles(pixeles, header.alto);
        return ERROR_DE_MEMORIA;
    }

    char archSalida[128]; //para los nombres de archivos de salida

    if(config->cantidad_archivos == 2)
    {
        HeaderBMP header2;

        if(config->verbose.valor == 1) printf("\n[INFO] Cargando archivo: %s",config->archivos[1]);

        if(!bmpLeerHeader(config->archivos[1], &header2))
        {
            if(config->verbose.valor == 1) printf("\n[INFO] Error: no se pudo leer el archivo %s. Finalizando...\n", config->archivos[1]);
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_ARCHIVO;
        }

        if(config->verbose.valor == 1) printf("\n[INFO] Validando header BMP...");

        if(!bmpValidar(&header2, config->validar.valor))
        {
            if(config->verbose.valor == 1) printf("\n[INFO] Error: el archivo %s no es valido. Finalizando...\n", config->archivos[1]);
            bmpLiberarPixeles(pixeles, header.alto);
            return FORMATO_BMP_INVALIDO;
        }

        if(config->verbose.valor == 1) printf("\n[INFO] Archivo valido - Dimensiones: %dx%d, Tamanio: %d bytes", header.ancho, header.alto, header.tamano_archivo);

        Pixel** pixeles2;

        retorno = bmpLeerPixeles(config->archivos[1], &header2, &pixeles2, config->verbose.valor);
        if(retorno == ERROR_DE_ARCHIVO)
        {
            printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_ARCHIVO;
        }
        else if(retorno == ERROR_DE_MEMORIA)
        {
            printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_MEMORIA;
        }


        if(config->concatenar_horizontal.valor == 1)
        {
            generarArchSal(config->concatenar_horizontal, config->archivos[0], archSalida, config->archivos[1]);

            retorno = filtroConcatenarH(archSalida, pixeles, header, pixeles2, header2, config->verbose.valor);

            if(retorno == ERROR_DE_ARCHIVO)
            {
                printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
                bmpLiberarPixeles(pixeles, header.alto);
                return ERROR_DE_ARCHIVO;
            }
            else if(retorno == ERROR_DE_MEMORIA)
            {
                printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
                bmpLiberarPixeles(pixeles, header.alto);
                return ERROR_DE_MEMORIA;
            }
            (*cantArchGen)++;
        }

        if(config->concatenar_vertical.valor == 1)
        {
            generarArchSal(config->concatenar_vertical, config->archivos[0], archSalida, config->archivos[1]);

            retorno = filtroConcatenarV(archSalida, pixeles, header, pixeles2, header2, config->verbose.valor);

            if(retorno == ERROR_DE_ARCHIVO)
            {
                printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
                bmpLiberarPixeles(pixeles, header.alto);
                bmpLiberarPixeles(pixeles2, header2.alto);
                return ERROR_DE_ARCHIVO;
            }
            else if(retorno == ERROR_DE_MEMORIA)
            {
                printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
                bmpLiberarPixeles(pixeles, header.alto);
                bmpLiberarPixeles(pixeles2, header2.alto);
                return ERROR_DE_MEMORIA;
            }
            (*cantArchGen)++;
        }
        bmpLiberarPixeles(pixeles, header.alto);
        bmpLiberarPixeles(pixeles2, header2.alto);
    }

    if(config->negativo.valor == 1)
    {
        generarArchSal(config->negativo, config->archivos[0], archSalida, "nulo");

        retorno = filtroNegativo(archSalida, pixeles, header, config->verbose.valor);

        if(retorno == ERROR_DE_ARCHIVO)
        {
            printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_ARCHIVO;
        }
        else if(retorno == ERROR_DE_MEMORIA)
        {
            printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_MEMORIA;
        }
        (*cantArchGen)++;
    }
    if(config->escala_grises.valor == 1)
    {
        generarArchSal(config->escala_grises, config->archivos[0], archSalida, "nulo");

        retorno = filtroEscalaGrises(archSalida, pixeles, header, config->verbose.valor);

        if(retorno == ERROR_DE_ARCHIVO)
        {
            printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_ARCHIVO;
        }
        else if(retorno == ERROR_DE_MEMORIA)
        {
            printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_MEMORIA;
        }
        (*cantArchGen)++;
    }
    if(config->espejar_horizontal.valor == 1)
    {
        generarArchSal(config->espejar_horizontal, config->archivos[0], archSalida, "nulo");

        retorno = filtroEspejarH(archSalida, pixeles, header, config->verbose.valor);

        if(retorno == ERROR_DE_ARCHIVO)
        {
            printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_ARCHIVO;
        }
        else if(retorno == ERROR_DE_MEMORIA)
        {
            printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_MEMORIA;
        }
        (*cantArchGen)++;
    }
    if(config->espejar_vertical.valor == 1)
    {
        generarArchSal(config->espejar_vertical, config->archivos[0], archSalida, "nulo");

        retorno = filtroEspejarV(archSalida, pixeles, header, config->verbose.valor);

        if(retorno == ERROR_DE_ARCHIVO)
        {
            printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_ARCHIVO;
        }
        else if(retorno == ERROR_DE_MEMORIA)
        {
            printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_MEMORIA;
        }
        (*cantArchGen)++;
    }
    if(config->rotar_derecha.valor == 1)
    {
        generarArchSal(config->rotar_derecha, config->archivos[0], archSalida, "nulo");

        retorno = filtroRotarD(archSalida, pixeles, header, config->verbose.valor);

        if(retorno == ERROR_DE_ARCHIVO)
        {
            printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_ARCHIVO;
        }
        else if(retorno == ERROR_DE_MEMORIA)
        {
            printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_MEMORIA;
        }
        (*cantArchGen)++;
    }
    if(config->rotar_izquierda.valor == 1)
    {
        generarArchSal(config->rotar_izquierda, config->archivos[0], archSalida, "nulo");

        retorno = filtroRotarI(archSalida, pixeles, header, config->verbose.valor);

        if(retorno == ERROR_DE_ARCHIVO)
        {
            printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_ARCHIVO;
        }
        else if(retorno == ERROR_DE_MEMORIA)
        {
            printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_MEMORIA;
        }
        (*cantArchGen)++;
    }
    if(config->aumentar_contraste.valor != -1)
    {
        generarArchSal(config->aumentar_contraste, config->archivos[0], archSalida, "nulo");

        retorno = filtroAumentarContraste(archSalida, pixeles, header, config->aumentar_contraste.valor, config->verbose.valor);

        if(retorno == ERROR_DE_ARCHIVO)
        {
            printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_ARCHIVO;
        }
        else if(retorno == ERROR_DE_MEMORIA)
        {
            printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_MEMORIA;
        }
        (*cantArchGen)++;
    }
    if(config->reducir_contraste.valor != -1)
    {
        generarArchSal(config->reducir_contraste, config->archivos[0], archSalida, "nulo");

        retorno = filtroReducirContraste(archSalida, pixeles, header, config->reducir_contraste.valor, config->verbose.valor);

        if(retorno == ERROR_DE_ARCHIVO)
        {
            printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_ARCHIVO;
        }
        else if(retorno == ERROR_DE_MEMORIA)
        {
            printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_MEMORIA;
        }
        (*cantArchGen)++;
    }
    if(config->tonalidad_azul.valor != -1)
    {
        generarArchSal(config->tonalidad_azul, config->archivos[0], archSalida, "nulo");

        retorno = filtroTonalidad(archSalida, pixeles, header, config->tonalidad_azul.valor, config->tonalidad_azul.nombre, config->verbose.valor);

        if(retorno == ERROR_DE_ARCHIVO)
        {
            printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_ARCHIVO;
        }
        else if(retorno == ERROR_DE_MEMORIA)
        {
            printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_MEMORIA;
        }
        (*cantArchGen)++;
    }
    if(config->tonalidad_verde.valor != -1)
    {
        generarArchSal(config->tonalidad_verde, config->archivos[0], archSalida, "nulo");

        retorno = filtroTonalidad(archSalida, pixeles, header, config->tonalidad_verde.valor, config->tonalidad_verde.nombre, config->verbose.valor);

        if(retorno == ERROR_DE_ARCHIVO)
        {
            printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_ARCHIVO;
        }
        else if(retorno == ERROR_DE_MEMORIA)
        {
            printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_MEMORIA;
        }
        (*cantArchGen)++;
    }
    if(config->tonalidad_roja.valor != -1)
    {
        generarArchSal(config->tonalidad_roja, config->archivos[0], archSalida, "nulo");

        retorno = filtroTonalidad(archSalida, pixeles, header, config->tonalidad_roja.valor, config->tonalidad_roja.nombre, config->verbose.valor);

        if(retorno == ERROR_DE_ARCHIVO)
        {
            printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_ARCHIVO;
        }
        else if(retorno == ERROR_DE_MEMORIA)
        {
            printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_MEMORIA;
        }
        (*cantArchGen)++;
    }
    if(config->recortar.valor != -1)
    {
        generarArchSal(config->recortar, config->archivos[0], archSalida, "nulo");

        retorno = filtroRecortar(archSalida, pixeles, header, config->recortar.valor, config->verbose.valor);

        if(retorno == ERROR_DE_ARCHIVO)
        {
            printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_ARCHIVO;
        }
        else if(retorno == ERROR_DE_MEMORIA)
        {
            printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_MEMORIA;
        }
        (*cantArchGen)++;
    }
    if(config->achicar.valor != -1)
    {
        generarArchSal(config->achicar, config->archivos[0], archSalida, "nulo");

        retorno = filtroAchicar(archSalida, pixeles, header, config->achicar.valor, config->verbose.valor);

        if(retorno == ERROR_DE_ARCHIVO)
        {
            printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_ARCHIVO;
        }
        else if(retorno == ERROR_DE_MEMORIA)
        {
            printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_MEMORIA;
        }
        (*cantArchGen)++;
    }
    if(config->comodin.valor != -1)
    {
        generarArchSal(config->comodin, config->archivos[0], archSalida, "nulo");

        retorno = filtroComodin(archSalida, pixeles, header, config->verbose.valor);

        if(retorno == ERROR_DE_ARCHIVO)
        {
            printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_ARCHIVO;
        }
        else if(retorno == ERROR_DE_MEMORIA)
        {
            printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
            bmpLiberarPixeles(pixeles, header.alto);
            return ERROR_DE_MEMORIA;
        }
        (*cantArchGen)++;
    }
    if(config->columnas.valor != -1)
    {
        if(config->columnas.valor>= 3 && config->columnas.valor<=10)
        {
            generarArchSal(config->columnas, config->archivos[0], archSalida, "nulo");

            retorno = filtroColumnas(archSalida, pixeles, header, config->columnas.valor, config->verbose.valor);

            if(retorno == ERROR_DE_ARCHIVO)
            {
                printf("\n[INFO] Error al leer el archivo. Finalizando...\n");
                bmpLiberarPixeles(pixeles, header.alto);
                return ERROR_DE_ARCHIVO;
            }
            else if(retorno == ERROR_DE_MEMORIA)
            {
                printf("\n[INFO] Error al reservar memoria. Finalizando...\n");
                bmpLiberarPixeles(pixeles, header.alto);
                return ERROR_DE_MEMORIA;
            }
            (*cantArchGen)++;
        }
        else
        {
            printf("\nError: El parametro de columnas-tonalidad debe estar entre 3 y 10");
        }

    }

    if(config->verbose.valor == 1) printf("\n[INFO] Liberando memoria...");

    bmpLiberarPixeles(pixeles,header.alto);

    return EXITO;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
void generarArchSal(CampoConfig filtro, const char* archOriginal, char* archSalida, char* archConcatenar)
{
    char* nombreFiltro = filtro.nombre + 2;  // omite "--"

    char nombreFiltroLimpio[64] = {0};

    strcpy(nombreFiltroLimpio, nombreFiltro);

    if(nombreFiltroLimpio[strlen(nombreFiltro) - 1] == '=') // si termina en '=', eliminarlo
    {
        nombreFiltroLimpio[strlen(nombreFiltro) - 1] = '\0';
    }

    if(filtro.conParametro)
    {
        snprintf(archSalida, 128, "46737706_%s-%d_%s", nombreFiltroLimpio, filtro.valor, archOriginal);
    }
    else if(strcmp(archConcatenar, "nulo") != 0)
    {
        snprintf(archSalida, 128, "46737706_%s_%s_%s", nombreFiltroLimpio, archOriginal, archConcatenar);
    }
    else
    {
        snprintf(archSalida, 128, "46737706_%s_%s", nombreFiltroLimpio, archOriginal);
    }
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
int extraerParametro(const char* argumento)
{
    char* numero = strchr(argumento, '=') + 1;
    if(*numero == '\0')
    {
        return -1;  // no hay nada después del '='
    }

    int i = 0;
    while(*(numero + i) != '\0') // verificar que todos los caracteres sean dígitos
    {
        if(!isdigit(*(numero + i)))
        {
            return -1;
        }
        i++;
    }

    int valor = atoi(numero);
    return (valor >= 0 && valor <= 100) ? valor : -1;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
int verificarComando(const char* argumento, const char* comando, bool conParametro)
{
    if(conParametro)
    {
        if(strncmp(argumento, comando, strlen(comando)) == 0)
        {
            return extraerParametro(argumento);
        }
        return -1;
    }
    else
    {
        return (strcmp(argumento, comando) == 0) ? 1 : -1;
    }
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
bool procesarComando(Configuracion* config, const char* argumento)
{
    CampoConfig* comandos[] =
    {
        // comandos simples
        &config->negativo, &config->escala_grises, &config->espejar_horizontal,
        &config->espejar_vertical, &config->rotar_derecha, &config->rotar_izquierda,
        &config->concatenar_horizontal, &config->concatenar_vertical, &config->comodin,
        &config->info, &config->validar, &config->help, &config->verbose,

        // comandos con parametros
        &config->aumentar_contraste, &config->reducir_contraste, &config->tonalidad_azul,
        &config->tonalidad_verde, &config->tonalidad_roja, &config->recortar, &config->achicar,&config->columnas
    };

    size_t totComandos = sizeof(comandos) / sizeof(comandos[0]);
    bool comandoEncontrado = false;
    int i = 0;

    while(i < totComandos && !comandoEncontrado)
    {
        int resultado = verificarComando(argumento, comandos[i]->nombre, comandos[i]->conParametro);

        if(resultado != -1)
        {
            comandos[i]->valor = resultado;
            comandoEncontrado = true;  //se encontro el argumento correctamente
        }
        i++;
    }

    return comandoEncontrado;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
bool esComando(const char* argumento)
{
    return strncmp(argumento, "--", 2) == 0;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
bool esArchivoBMP(const char* argumento)
{
    int len = strlen(argumento);
    return len > 4 && strcmp(argumento + len - 4, ".bmp") == 0;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
void mostrarHelp()
{
    printf("\nBMPMANIPULEITOR - Manipulador de imagenes BMP 24 bits");
    printf("\n\nGRUPO: Gauss\nIntegrantes:");
    printf("\n1. 46645738 - Borgonio Villafanie, Gonzalo\n2. 45826062 - Ocampo, Julian\n3. 46737706 - Quintas, Santiago");

    printf("\n\nUso: bmpmanipuleitor.exe [OPCIONES] [ARCHIVOS]");
    printf("\n\nEJEMPLOS:");
    printf("\n  bmpmanipuleitor.exe --negativo foto.bmp");
    printf("\n  bmpmanipuleitor.exe --info imagen.bmp --validar");
    printf("\n  bmpmanipuleitor.exe foto.bmp --escala-de-grises --aumentar-contraste=25");

    printf("\n\nFILTROS:");
    printf("\n  --comodin (aplica filtro de sepia al bmp ingresado)\n");
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
void mostrarInfo(HeaderBMP header, const char* nombreArchivo)
{
    printf("\nArchivo: %s\n", nombreArchivo);
    printf("\nTamano del archivo: %u bytes", header.tamano_archivo);
    printf("\nDimensiones: %dx%d pixeles", header.ancho, header.alto);
    printf("\nProfundidad de color: %u bits", header.bits_por_pixel);
    if(header.compresion == 0) printf("\nCompresion: No comprimido");
    printf("\nOffset de datos: %u bytes", header.inicio_imagen);

    int padding = (4 - ((header.ancho * 3) % 4)) % 4;

    unsigned int tamanoImagenCalculado = header.tamano_imagen;

    if(header.compresion == 0 && header.tamano_imagen == 0)
    {
        tamanoImagenCalculado = (header.ancho * 3 + padding) * header.alto;
    }

    printf("\nTamano de imagen: %u bytes", tamanoImagenCalculado);
    printf("\nPadding por fila: %d bytes", padding);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////
bool bmpValidar(const HeaderBMP* header, const int mostrarValidacion)
{
    if(mostrarValidacion == -1)
    {
        if(header->tipo != 0x4D42)   //"BM" en little-endian
        {
            return false;
        }
        if(header->compresion != 0)
        {
            return false;
        }
        if(header->bits_por_pixel != 24)
        {
            return false;
        }
        if(header->ancho < 1 || header->alto < 1)
        {
            return false;
        }
        return true;
    }
    else
    {
        printf("\n[INFO] Validando imagen.bmp...");
        if(header->tipo != 0x4D42)
        {
            printf("\n[INFO] ERROR: no es un BMP valido (firma BM faltante). Finalizando...\n");
            return false;
        }
        printf("\n[INFO] Signature BMP valido.");
        if(header->compresion != 0)
        {
            printf("\n[INFO] ERROR: el archivo esta comprimido.Finalizando...\n");
            return false;
        }
        printf("\n[INFO] Compresion: No comprimido.");
        if(header->bits_por_pixel != 24)
        {
            printf("\n[INFO] ERROR: profundidad de color incorrecta (%hu bits, esperado 24 bits).Finalizando...\n",header->bits_por_pixel);
            return false;
        }
        printf("\n[INFO] Profundidad de 24 bits confirmada.");

        if(header->ancho < 1 || header->alto < 1)
        {
            printf("\n[INFO] ERROR: dimensiones minimas no cumplidas (%dx%d, minimo 1x1).Finalizando...\n", header->ancho, header->alto);
            return false;
        }
        printf("\n[INFO] Dimensiones: %dx%d (validas)", header->ancho, header->alto);

        printf("\n[INFO] ARCHIVO VALIDO - Listo para procesar");
        return true;
    }
}
