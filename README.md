# Predicción de contaminación del aire en Quito

Programa de consola en **C** para monitorear y predecir la calidad del aire en cinco zonas de Quito: **Carapungo, Centro, Cotocollao, Sangolquí y Tumbaco**. Para cada zona trabaja con cinco contaminantes (**PM2.5, PM10, NO2, SO2 y CO**). Con las mediciones actuales y la tendencia de cada contaminante estima los niveles de las próximas 24 horas. Después clasifica la calidad del aire y genera un reporte con recomendaciones para la población.

Proyecto final de Programación (2025).

## Qué hace

1. **Registrar mediciones**: se elige una zona, se ingresa la fecha, la hora y la concentración de cada contaminante. Todo se valida: mes válido, días según el mes (incluye años bisiestos), hora entre 0 y 23, números enteros donde corresponde y concentraciones no negativas.
2. **Predecir las próximas 24 horas**: para cada contaminante calcula `actual + tendencia × h` para cada hora `h` de 1 a 24 y promedia los resultados. La tendencia de cada zona y contaminante está precargada en el código.
3. **Generar el reporte de la zona**: tabla con el valor actual y la predicción, el contaminante más crítico, su clasificación y las recomendaciones del nivel correspondiente. El reporte se muestra en pantalla y se guarda en `reporte_<Zona>.txt`.
4. **Consultar un reporte ya generado** desde el archivo.

### Clasificación

Usa los cortes del índice de calidad del aire (AQI) para PM2.5. El texto de cada nivel está en la carpeta [`recomendaciones/`](recomendaciones/):

| Concentración | Nivel | Recomendaciones |
|---|---|---|
| 0 – 12 | Buena (Verde) | [1-buena.txt](recomendaciones/1-buena.txt) |
| 12,1 – 35,4 | Moderada (Amarilla) | [2-moderada.txt](recomendaciones/2-moderada.txt) |
| 35,5 – 55,4 | Dañina para grupos sensibles (Naranja) | [3-danina-grupos-sensibles.txt](recomendaciones/3-danina-grupos-sensibles.txt) |
| 55,5 – 150,4 | Dañina (Roja) | [4-danina.txt](recomendaciones/4-danina.txt) |
| 150,5 – 250,4 | Muy dañina (Morada) | [5-muy-danina.txt](recomendaciones/5-muy-danina.txt) |
| más de 250,4 | Peligrosa (Granate) | [6-peligrosa.txt](recomendaciones/6-peligrosa.txt) |

## Ejemplo

Zona Centro, 15/07/2025 a las 08:00, con PM2.5 = 18, PM10 = 30, NO2 = 20, SO2 = 3 y CO = 0,7:

```
================ REPORTE DE LA ZONA: Centro ================
Contaminante | Actual     | Prediccion 24h
-----------------------------------------------
PM2.5        | 18.00      | 18.69
PM10         | 30.00      | 42.06
NO2          | 20.00      | 19.09
SO2          | 3.00       | 2.08
CO           | 0.70       | 0.78

Contaminante mas critico: PM10 (30.00) - Clasificacion: Moderada (Amarilla)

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

## Limitaciones y mejoras posibles

- La clasificación toma el contaminante con **el valor numérico más alto** y lo compara con los cortes de PM2.5. Como los contaminantes se miden en unidades y escalas distintas (el CO, por ejemplo, en mg/m³), lo correcto sería calcular el índice de cada contaminante con su propia tabla y quedarse con el peor.
- Las tendencias son valores fijos en el código; se podrían calcular al iniciar el programa con una regresión lineal sobre los CSV de `datos/`.
- Las mediciones que se ingresan solo viven en memoria; se podrían agregar a los CSV históricos.

## Tecnologías

C · GCC · Archivos de texto y CSV
