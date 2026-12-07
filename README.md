# Predicción de contaminación del aire en Quito

Programa de consola en **C** para monitorear y predecir la calidad del aire en cinco zonas de Quito: **Carapungo, Centro, Cotocollao, Sangolquí y Tumbaco**. Para cada zona trabaja con cinco contaminantes (**PM2.5, PM10, NO2, SO2 y CO**). Con las mediciones actuales y la tendencia de cada contaminante estima los niveles de las próximas 24 horas. Después clasifica la calidad del aire y genera un reporte con recomendaciones para la población.

Proyecto final de Programación (2025).

## Qué hace

1. **Registrar mediciones**: se elige una zona, se ingresa la fecha, la hora y la concentración de cada contaminante. Todo se valida: mes válido, días según el mes (incluye años bisiestos), hora entre 0 y 23, números enteros donde corresponde y concentraciones no negativas.
2. **Predecir las próximas 24 horas**: para cada contaminante calcula `actual + tendencia × h` para cada hora `h` de 1 a 24 y promedia los resultados. La tendencia de cada zona y contaminante está precargada en el código.
3. **Generar el reporte de la zona**: tabla con el valor actual y la predicción, el contaminante más crítico, su clasificación y las recomendaciones del nivel correspondiente. El reporte se muestra en pantalla y se guarda en `reporte_<Zona>.txt`.
4. **Consultar un reporte ya generado** desde el archivo.

### Clasificación

Cada contaminante se mide en su propia unidad y tiene su propia escala de riesgo, así que comparar las concentraciones entre sí no sirve. El programa calcula el **índice de calidad del aire (AQI)** de cada contaminante con la tabla de la EPA de EE. UU. (actualización de 2024): ubica la concentración dentro de su nivel e interpola linealmente para obtener un índice entre 0 y 500. El **contaminante más crítico** es el de mayor índice, y ese índice define el nivel.

Las concentraciones se ingresan en las unidades que publica la red de monitoreo de Quito. Antes de compararlas con la tabla, NO2 y SO2 se pasan a ppb y el CO a ppm (a 25 °C y 1 atm).

| Contaminante | Unidad de entrada | Conversión | Fin de "Buena" | Fin de "Moderada" | Fin de "Dañina para grupos sensibles" |
|---|---|---|---|---|---|
| PM2.5 | µg/m³ | — | 9,0 µg/m³ | 35,4 µg/m³ | 55,4 µg/m³ |
| PM10 | µg/m³ | — | 54 µg/m³ | 154 µg/m³ | 254 µg/m³ |
| NO2 | µg/m³ | × 0,5314 → ppb | 53 ppb | 100 ppb | 360 ppb |
| SO2 | µg/m³ | × 0,3816 → ppb | 35 ppb | 75 ppb | 185 ppb |
| CO | mg/m³ | × 0,8729 → ppm | 4,4 ppm | 9,4 ppm | 12,4 ppm |

El nivel sale del índice. El texto de cada nivel está en la carpeta [`recomendaciones/`](recomendaciones/):

| Índice AQI | Nivel | Recomendaciones |
|---|---|---|
| 0 – 50 | Buena (Verde) | [1-buena.txt](recomendaciones/1-buena.txt) |
| 51 – 100 | Moderada (Amarilla) | [2-moderada.txt](recomendaciones/2-moderada.txt) |
| 101 – 150 | Dañina para grupos sensibles (Naranja) | [3-danina-grupos-sensibles.txt](recomendaciones/3-danina-grupos-sensibles.txt) |
| 151 – 200 | Dañina (Roja) | [4-danina.txt](recomendaciones/4-danina.txt) |
| 201 – 300 | Muy dañina (Morada) | [5-muy-danina.txt](recomendaciones/5-muy-danina.txt) |
| más de 300 | Peligrosa (Granate) | [6-peligrosa.txt](recomendaciones/6-peligrosa.txt) |

## Ejemplo

Zona Centro, 15/07/2025 a las 08:00, con PM2.5 = 18 µg/m³, PM10 = 30 µg/m³, NO2 = 20 µg/m³, SO2 = 3 µg/m³ y CO = 0,7 mg/m³. PM10 tiene el número más alto, pero PM2.5 tiene el mayor índice: 18 µg/m³ de PM2.5 ya supera el límite de "Buena" (9,0), mientras que 30 µg/m³ de PM10 está lejos del suyo (54).

```
================ REPORTE DE LA ZONA: Centro ================
Contaminante | Unidad  | Actual     | Prediccion 24h  | Indice AQI
--------------------------------------------------------------------
PM2.5        | ug/m3   | 18.00      | 18.69           | 67
PM10         | ug/m3   | 30.00      | 42.06           | 28
NO2          | ug/m3   | 20.00      | 19.09           | 10
SO2          | ug/m3   | 3.00       | 2.08            | 2
CO           | mg/m3   | 0.70       | 0.78            | 7

Contaminante mas critico: PM2.5 (18.00 ug/m3, indice AQI 67) - Clasificacion: Moderada (Amarilla)

CALIDAD DEL AIRE MODERADA.
La calidad del aire es aceptable, pero algunos contaminantes pueden ser un
problema para personas muy sensibles.
...
```

La sesión completa está en [`ejemplos/sesion-ejemplo.txt`](ejemplos/sesion-ejemplo.txt).

## Datos

La carpeta [`datos/`](datos/) contiene las mediciones **horarias de enero a junio de 2025** de las cinco estaciones, un archivo CSV por contaminante (unas 3.600 a 4.300 filas cada uno). Se usaron como base del análisis de tendencias.

Fuentes:
- [Secretaría de Ambiente de Quito – Calidad del aire](https://aireambiente.quito.gob.ec/)
- [AQICN – Quito](https://aqicn.org/map/quito/)
- [OMS – Calidad del aire ambiente y salud](https://www.who.int/es/news-room/fact-sheets/detail/ambient-(outdoor)-air-quality-and-health)

## Conceptos de C aplicados

- Cálculo del índice AQI con tablas `static const` e interpolación lineal.
- `struct` anidados (`Zona` contiene arreglos de `Contaminante`, mediciones y tendencias) y una estructura `RegistroFecha`.
- Arreglos de estructuras globales compartidos entre archivos con `extern`.
- Separación en módulos: `main.c` (menú), `funciones.c` (lógica) y `funciones.h` (estructuras y prototipos).
- Validación robusta de la entrada con `scanf`, limpieza del búfer y comprobación de enteros con `ceilf`.
- Archivos: lectura de las recomendaciones con `fgets` y escritura de reportes con `fopen` y `fputs`.
- Construcción segura del reporte en un búfer con `snprintf`.

## Cómo ejecutarlo

```bash
gcc -Wall -o contaminacion main.c funciones.c -lm
./contaminacion
```

Hay que ejecutarlo desde la carpeta del proyecto para que encuentre `recomendaciones/`. Compila sin advertencias con `-Wall -Wextra`.

### Pruebas

[`pruebas/test_aqi.c`](pruebas/test_aqi.c) comprueba el cálculo del índice con valores de la tabla de la EPA (límites de cada nivel, conversión de unidades y valores fuera de escala):

```bash
gcc -Wall -o test_aqi pruebas/test_aqi.c funciones.c -lm
./test_aqi
```

## Limitaciones y mejoras posibles

- El índice usa la medición horaria de cada contaminante. La EPA define cada escala sobre un período distinto (24 horas para PM2.5 y PM10, 8 horas para CO, 1 hora para NO2 y SO2), así que el resultado es una aproximación del índice oficial.
- Las tendencias son valores fijos en el código; se podrían calcular al iniciar el programa con una regresión lineal sobre los CSV de `datos/`.
- Las mediciones que se ingresan solo viven en memoria; se podrían agregar a los CSV históricos.

## Tecnologías

C · GCC · Archivos de texto y CSV
