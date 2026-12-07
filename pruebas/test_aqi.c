// Pruebas del calculo del indice de calidad del aire (AQI).
// Compilar desde la carpeta del proyecto:
//   gcc -Wall -o test_aqi pruebas/test_aqi.c funciones.c -lm && ./test_aqi
#include <stdio.h>
#include <math.h>
#include "../funciones.h"

enum { PM25, PM10, NO2, SO2, CO };

static int fallos = 0;

static void verificarIndice(const char *caso, int contaminante, float concentracion, float esperado) {
    float obtenido = calcularIndiceAQI(contaminante, concentracion);
    int ok = fabsf(obtenido - esperado) <= 1.0f;
    printf("[%s] %-45s indice %.1f (esperado %.0f)\n", ok ? "OK" : "FALLA", caso, obtenido, esperado);
    if (!ok) fallos++;
}

static void verificarNivel(const char *caso, float indice, int esperado) {
    int obtenido = nivelDesdeIndice(indice);
    int ok = obtenido == esperado;
    printf("[%s] %-45s nivel %d (esperado %d)\n", ok ? "OK" : "FALLA", caso, obtenido, esperado);
    if (!ok) fallos++;
}

int main(void) {
    // Limites de la tabla de la EPA: el final de cada nivel debe dar 50, 100, 150...
    verificarIndice("PM2.5 = 9.0 ug/m3 (fin de Buena)", PM25, 9.0f, 50);
    verificarIndice("PM2.5 = 35.4 ug/m3 (fin de Moderada)", PM25, 35.4f, 100);
    verificarIndice("PM10 = 154 ug/m3 (fin de Moderada)", PM10, 154.0f, 100);
    verificarIndice("PM10 = 254 ug/m3 (fin de Grupos sensibles)", PM10, 254.0f, 150);
    // Conversion de unidades: 100 ppb de NO2 = 188.2 ug/m3, 75 ppb de SO2 = 196.5 ug/m3, 9.4 ppm de CO = 10.77 mg/m3
    verificarIndice("NO2 = 188.2 ug/m3 (100 ppb)", NO2, 188.2f, 100);
    verificarIndice("SO2 = 196.5 ug/m3 (75 ppb)", SO2, 196.5f, 100);
    verificarIndice("CO = 10.77 mg/m3 (9.4 ppm)", CO, 10.77f, 100);
    // Fuera de la escala
    verificarIndice("PM2.5 = 900 ug/m3 (fuera de escala)", PM25, 900.0f, 500);
    verificarIndice("Concentracion 0", CO, 0.0f, 0);

    // Niveles: 0 Buena, 1 Moderada, 2 Grupos sensibles, 3 Danina, 4 Muy danina, 5 Peligrosa
    verificarNivel("Indice 50", 50.0f, 0);
    verificarNivel("Indice 51", 51.0f, 1);
    verificarNivel("Indice 150", 150.0f, 2);
    verificarNivel("Indice 199", 199.0f, 3);
    verificarNivel("Indice 250", 250.0f, 4);
    verificarNivel("Indice 400", 400.0f, 5);

    printf("\n%s (%d fallos)\n", fallos == 0 ? "TODAS LAS PRUEBAS PASARON" : "HAY PRUEBAS QUE FALLARON", fallos);
    return fallos == 0 ? 0 : 1;
}
