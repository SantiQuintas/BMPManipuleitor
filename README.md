# BMPManipuleitor

Manipulador de imágenes BMP de 24 bits desarrollado en C para **Tópicos de Programación** de la Universidad Nacional de La Matanza. El programa valida archivos BMP sin compresión, carga sus píxeles en matrices dinámicas 2D y genera una imagen independiente por cada filtro solicitado.

## Funcionalidades

- Validación de firma BMP, profundidad de 24 bits, compresión, dimensiones y lectura de archivos.
- Filtros básicos, filtros con parámetros, rotaciones y concatenaciones.
- Modo detallado con `--verbose`.
- Consulta de metadatos con `--info` y validación sin procesamiento mediante `--validar`.
- Filtro comodín de sepia y filtro adicional de columnas con tonalidades.
- Manejo de padding por fila y liberación de memoria dinámica.

## Ejecución en Code::Blocks

1. Abrir el archivo `BMPManipuleitor.cbp`.
2. Compilar el proyecto.
3. Ir a **Project > Set program's arguments...**.
4. Elegir la configuración `Debug` o `Release`.
5. Escribir los argumentos en el campo **Program arguments**.
6. Ejecutar el proyecto.

Por ejemplo, para aplicar el filtro sepia y ver el detalle de la ejecución:

```text
--verbose --comodin imagen.bmp
```

![Configuración de Program arguments en Code::Blocks](docs/images/program-arguments.png)

La aplicación muestra cada etapa del procesamiento cuando se utiliza `--verbose`.

![Ejecución detallada del filtro sepia](docs/images/ejecucion-verbose.png)

## Uso desde terminal

El ejecutable de la configuración Debug se genera en `bin/Debug/BMPManipuleitor.exe`. Desde ese directorio, un uso típico es:

```powershell
.\BMPManipuleitor.exe --negativo imagen.bmp
```

Uso general:

```text
BMPManipuleitor.exe [OPCIONES] [ARCHIVO_1.bmp] [ARCHIVO_2.bmp]
```

Los filtros comunes reciben una imagen. Las concatenaciones requieren exactamente dos imágenes. Los filtros se pueden colocar antes o después de los nombres de archivo.

## Comandos

### Filtros básicos

| Comando | Efecto |
| --- | --- |
| `--negativo` | Invierte los colores de la imagen. |
| `--escala-de-grises` | Convierte cada píxel a escala de grises. |
| `--espejar-horizontal` | Invierte la imagen de izquierda a derecha. |
| `--espejar-vertical` | Invierte la imagen de arriba hacia abajo. |
| `--rotar-derecha` | Rota la imagen 90 grados en sentido horario. |
| `--rotar-izquierda` | Rota la imagen 90 grados en sentido antihorario. |

```text
--negativo imagen.bmp
--escala-de-grises imagen.bmp
--espejar-horizontal imagen.bmp
--espejar-vertical imagen.bmp
--rotar-derecha imagen.bmp
--rotar-izquierda imagen.bmp
```

### Filtros con parámetro

Los filtros de porcentaje aceptan valores de `0` a `100`.

| Comando | Efecto |
| --- | --- |
| `--aumentar-contraste=X` | Aumenta el contraste en X%. |
| `--reducir-contraste=X` | Reduce el contraste en X%. |
| `--tonalidad-azul=X` | Aumenta la intensidad del canal azul en X%. |
| `--tonalidad-verde=X` | Aumenta la intensidad del canal verde en X%. |
| `--tonalidad-roja=X` | Aumenta la intensidad del canal rojo en X%. |
| `--recortar=X` | Conserva el X% del tamaño original desde el origen. |
| `--achicar=X` | Reescala la imagen al X% de su tamaño original. |
| `--columnas=X` | Divide la imagen en X columnas y resalta en forma alternada los canales azul, verde y rojo. |

```text
--aumentar-contraste=25 imagen.bmp
--reducir-contraste=40 imagen.bmp
--tonalidad-azul=30 imagen.bmp
--tonalidad-verde=50 imagen.bmp
--tonalidad-roja=20 imagen.bmp
--recortar=50 imagen.bmp
--achicar=75 imagen.bmp
--columnas=6 imagen.bmp
```

### Concatenaciones

| Comando | Efecto |
| --- | --- |
| `--concatenar-horizontal` | Une ambas imágenes una al lado de la otra. |
| `--concatenar-vertical` | Une ambas imágenes una sobre la otra. |

Si las imágenes difieren en tamaño, la menor se completa con un color de relleno para poder alinearlas.

```text
--concatenar-horizontal imagen1.bmp imagen2.bmp
imagen1.bmp --concatenar-vertical imagen2.bmp
```

### Utilidades

| Comando | Efecto |
| --- | --- |
| `--info` | Muestra tamaño, dimensiones, profundidad de color, compresión, offset y padding. |
| `--validar` | Valida el BMP sin aplicar filtros. |
| `--verbose` | Muestra el detalle de carga, memoria, filtros y archivos generados. |
| `--help` | Muestra la ayuda disponible desde el programa. |
| `--comodin` | Aplica el filtro sepia implementado por el grupo. |

```text
--info imagen.bmp
--validar imagen.bmp
--help
--verbose --comodin imagen.bmp
```

## Combinar filtros

Se pueden solicitar varios filtros para una misma imagen. Cada filtro se procesa una vez, incluso si el argumento se repite, y genera su propia salida.

```text
--negativo --escala-de-grises --aumentar-contraste=25 imagen.bmp
```

## Resultados de ejemplo

Las salidas se generan con el prefijo configurado por el proyecto: `GAUSS_`.

### Imagen original y negativo

<img src="docs/images/imagen-original.png" alt="Imagen BMP original" width="49%"> <img src="docs/images/negativo.png" alt="Resultado del filtro negativo" width="49%">

### Escala de grises y aumento de contraste

<img src="docs/images/escala-de-grises.png" alt="Resultado en escala de grises" width="49%"> <img src="docs/images/aumentar-contraste-25.png" alt="Resultado con contraste aumentado al 25 por ciento" width="49%">

### Filtro comodín: sepia

<img src="docs/images/comodin-sepia.png" alt="Resultado del filtro sepia" width="70%">

## Validaciones y códigos de retorno

El programa acepta únicamente BMP sin compresión y con profundidad de 24 bits. También valida la firma `BM`, dimensiones válidas, acceso a los archivos y memoria disponible.

| Código | Significado |
| ---: | --- |
| `0` | Ejecución exitosa. |
| `1` | Error de argumentos. |
| `2` | Error de archivo o permisos. |
| `3` | Error de memoria. |
| `4` | Formato BMP inválido. |

## Estructura del proyecto

```text
BMPManipuleitor/
├── main.c
├── funciones_grupo.c/.h      # Argumentos, validación, lectura y escritura BMP
├── funciones_quintas.c/.h    # Filtros básicos, sepia y columnas
├── funciones_ocampo.c/.h     # Filtros con parámetros
├── funciones_borgono.c/.h    # Rotaciones y concatenaciones
├── imagen.bmp                # Imagen de prueba
├── docs/images/              # Capturas y resultados para esta documentación
└── BMPManipuleitor.cbp       # Proyecto de Code::Blocks
```

## Autores

Grupo **Gauss**

- Gonzalo Borgonio Villafañe
- Julián Ocampo
- Santiago Quintas

