
#ifndef FUNCIONES_GRUPO_H_INCLUDED
#define FUNCIONES_GRUPO_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define EXITO 0
#define ERROR_DE_ARGUMENTOS 1
#define ERROR_DE_ARCHIVO 2
#define ERROR_DE_MEMORIA 3
#define FORMATO_BMP_INVALIDO 4

// ==================== ESTRUCTURAS LEER BMP ====================
typedef struct
{
    unsigned short tipo;                  // "BM" (0x4D42)
    unsigned int tamano_archivo;          // Tamaño total en bytes
    unsigned int reservado;               // Reservado (0 normalmente)
    unsigned int inicio_imagen;           // Byte donde empiezan los píxeles
    unsigned int tamano_cabecera;         // Tamaño de la cabecera DIB (40)
    unsigned int ancho;                   // Ancho de la imagen
    unsigned int alto;                    // Alto de la imagen
    unsigned short planos;                // Siempre 1
    unsigned short bits_por_pixel;        // 24 en nuestro caso
    unsigned int compresion;              // 0 = sin compresion
    unsigned int tamano_imagen;           // Tamaño de la seccion de píxeles
    unsigned int resolucion_horizontal;   // pixeles por metro
    unsigned int resolucion_vertical;     // pixeles por metro
    unsigned int colores_en_paleta;       // 0 = todos
    unsigned int colores_importantes;     // 0 = todos
} HeaderBMP;

typedef struct
{
    unsigned char b;
    unsigned char g;
    unsigned char r;
} Pixel;

// ==================== ESTRUCTURAS LEER ARGUMENTOS ====================
typedef struct
{
    char* nombre;
    bool conParametro;
    short valor; // inicializado en -1, se activa con 1 o de 0-100% dependiendo de si es con parametro o no
} CampoConfig;

typedef struct
{
    // Comandos simples
    CampoConfig negativo;
    CampoConfig escala_grises;
    CampoConfig espejar_horizontal;
    CampoConfig espejar_vertical;
    CampoConfig rotar_derecha;
    CampoConfig rotar_izquierda;
    CampoConfig concatenar_horizontal;
    CampoConfig concatenar_vertical;
    CampoConfig comodin;
    CampoConfig info;
    CampoConfig validar;
    CampoConfig help;
    CampoConfig verbose;
    // Comandos con parametros
    CampoConfig aumentar_contraste;
    CampoConfig reducir_contraste;
    CampoConfig tonalidad_azul;
    CampoConfig tonalidad_verde;
    CampoConfig tonalidad_roja;
    CampoConfig recortar;
    CampoConfig achicar;
    CampoConfig columnas;

    // Archivos
    char archivos[2][128];
    size_t cantidad_archivos;
} Configuracion;

#include "funciones_borgono.h"
#include "funciones_ocampo.h"
#include "funciones_quintas.h"

// ==================== HEADERS DE LEER BMP ====================
bool bmpLeerHeader(const char* nombreArchivo, HeaderBMP* h);
int bmpLeerPixeles(const char* nombreArchivo, HeaderBMP* h, Pixel*** pixeles, short verbose);
void bmpLiberarPixeles(Pixel** pixeles, int tamano);
bool bmpReservarPixeles(Pixel*** imagen, int ancho, int alto);
bool bmpEscribirPixeles(const char* nombreArchivo, Pixel** pixeles, HeaderBMP h);

// ==================== HEADERS DE LEER ARGUMENTOS Y DEMAS ====================
void inicializarConfiguracion(Configuracion* config);
int procesarImagen(int argc, char* argv[]);
bool validarConfiguracion(Configuracion* config);
bool hayComandosActivos(Configuracion* config);

int aplicarFiltros(Configuracion* config, size_t* cantArchGen);
void generarArchSal(CampoConfig filtro, const char* archOriginal, char* archSalida, char* archConcatenar);

int extraerParametro(const char* argumento);
int verificarComando(const char* argumento, const char* comando, bool conParametro);
bool procesarComando(Configuracion* config, const char* argumento);
bool esComando(const char* argumento);
bool esArchivoBMP(const char* argumento);

void mostrarHelp();
void mostrarInfo(HeaderBMP header, const char* nombreArchivo);
bool bmpValidar(const HeaderBMP* header, const int mostrarValidacion);

#endif // FUNCIONES_GRUPO_H_INCLUDED
