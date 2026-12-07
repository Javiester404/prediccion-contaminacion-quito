#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "funciones.h"
// Limites de contaminacion segun la OMS
#define LIM_PM25 15
#define LIM_PM10 45
#define LIM_NO2 25
#define LIM_SO2 40
#define LIM_CO 4
#define ANO_ACTUAL 2025


void ingresarDatos() {
    int esValido = 0;
    float valorTemporal = 0;
    int zonaElegida = -1;

    // Mostrar menu de zonas
    printf("Seleccione la zona para ingresar los datos:\n");
    for (int i = 0; i < cantidad; i++) {
        printf("%d. %s\n", i + 1, zonas[i].nombre);
    }
    do {
        printf("Ingrese el numero de la zona (1-%d): ", cantidad);
        if (scanf("%d", &zonaElegida) != 1 || zonaElegida < 1 || zonaElegida > cantidad) {
            printf("Opcion invalida. Intente de nuevo.\n");
            while (getchar() != '\n');
            zonaElegida = -1;
        }
    } while (zonaElegida < 1 || zonaElegida > cantidad);
    zonaElegida -= 1; // Para usar como indice

    // Asignar el ano como constante
    fecha.anio = ANO_ACTUAL;
    printf("Ano de registro: %d\n", fecha.anio);

    // Validacion del mes
    esValido = 0;
    valorTemporal = 0;
    do {
        printf("Ingrese el mes: ");

        if (scanf("%f", &valorTemporal) != 1) {
            printf("Debe ingresar un numero. Intente de nuevo.\n");
            while (getchar() != '\n');
            continue;
        }

        if (ceilf(valorTemporal) != valorTemporal) {
            printf("Debe ingresar un numero entero. Intente de nuevo.\n");
            while (getchar() != '\n');
            continue;
        }

        fecha.mes = (int)valorTemporal;

        if (fecha.mes >= 1 && fecha.mes <= 12) {
            // Validacion especial para 2025: no permitir meses 1 a 5
            if (fecha.anio == 2025 && fecha.mes <= 5) {
                printf("No se puede realizar la validacion para meses de enero a mayo de 2025.\n");
                continue;
            }
            esValido = 1;
        } else {
            printf("Mes invalido. Debe estar entre 1 y 12.\n");
        }
    } while (esValido == 0);
    
    // Validacion del dia
    esValido = 0;
    valorTemporal = 0;
    int max_dia = 31;
    do {
        // Determinar la cantidad de días del mes
        if (fecha.mes == 2) {
            if ((fecha.anio % 4 == 0 && fecha.anio % 100 != 0) || (fecha.anio % 400 == 0)) {
                max_dia = 29;
            } else {
                max_dia = 28;
            }
        } else if (fecha.mes == 4 || fecha.mes == 6 || fecha.mes == 9 || fecha.mes == 11) {
            max_dia = 30;
        } else {
            max_dia = 31;
        }

        printf("Ingrese el dia (actual): ");
        if (scanf("%f", &valorTemporal) != 1) {
            printf("Debe ingresar un numero. Intente de nuevo.\n");
            while (getchar() != '\n');
            esValido = 0;
            continue;
        }

        if (ceilf(valorTemporal) != valorTemporal) {
            printf("Debe ingresar un numero entero. Intente de nuevo.\n");
            while (getchar() != '\n');
            esValido = 0;
            continue;
        }

        fecha.dia = (int)valorTemporal;

        if (fecha.dia >= 1 && fecha.dia <= max_dia) {
            esValido = 1;
        } else {
            printf("Dia invalido. Debe ser entre 1 y %d.\n", max_dia);
            esValido = 0;
        }
    } while (esValido == 0);

    // Validacion de la hora
    esValido = 0;
    valorTemporal = 0;

    do {
        printf("Ingrese la hora actual (0 - 23): ");

        if (scanf("%f", &valorTemporal) != 1) {
            printf("Debe ingresar un numero. Intente de nuevo.\n");
            while (getchar() != '\n');
            continue;
        }

        if (ceilf(valorTemporal) != valorTemporal) {
            printf("Debe ingresar un numero entero. Intente de nuevo.\n");
            while (getchar() != '\n');
            continue;
        }

        fecha.hora = (int)valorTemporal;

        if (fecha.hora >= 0 && fecha.hora <= 23) {
            esValido = 1;
        } else {
            printf("Hora invalida. Debe estar entre 0 y 23.\n");
        }
    } while (esValido == 0);

    printf("Fecha y hora de registro: %02d/%02d/%04d %02d:00\n",
        fecha.dia, fecha.mes, fecha.anio, fecha.hora);


    // Ingreso de datos de contaminación SOLO para la zona seleccionada
    printf("Ingrese los niveles de contaminacion para la zona: %s\n", zonas[zonaElegida].nombre);
    for (int j = 0; j < 5; j++) {
        float contaminacion;
        int esValido = 0;
        while (esValido == 0) {
            printf("Ingrese la concentracion de %s: ", zonas[zonaElegida].contaminantes[j].nombre);
            if (scanf("%f", &contaminacion) != 1) {
                printf("Nivel de concentracion invalido. Debe ser un numero flotante. Intente nuevamente:\n");
                while (getchar() != '\n');
            } else if (contaminacion < 0) {
                printf("El valor no puede ser negativo. Ingrese un valor valido:\n");
            } else {
                zonas[zonaElegida].datosContaminacion[j] = contaminacion;
                esValido = 1;
            }
        }
    }

}
struct Zona zonas[5] = {
    {"Carapungo", {{"PM2.5"}, {"PM10"}, {"NO2"}, {"SO2"}, {"CO"}}, {0}, {-0.16809, -0.277532929, 0.154716942, -0.007614, 0.01113441}},
    {"Centro", {{"PM2.5"}, {"PM10"}, {"NO2"}, {"SO2"}, {"CO"}}, {0}, {0.0554, 0.964459, -0.072728931, -0.0739445, 0.00633295}},
    {"Cotocollao", {{"PM2.5"}, {"PM10"}, {"NO2"}, {"SO2"}, {"CO"}}, {0}, {0.107786, 0.047835, 0.033273232, -0.0051026, 0.004077135}},
    {"Sangolqui", {{"PM2.5"}, {"PM10"}, {"NO2"}, {"SO2"}, {"CO"}}, {0}, {0.254448, -1.14707, 0.343161221, 0.00399695, 0.00917739}},
    {"Tumbaco", {{"PM2.5"}, {"PM10"}, {"NO2"}, {"SO2"}, {"CO"}}, {0}, {-0.0696, 0.346828, 0.243433055, 0.01567613, -0.00264876}}};

struct Zona zonas24[5] = {
    {"Carapungo", {{"PM2.5"}, {"PM10"}, {"NO2"}, {"SO2"}, {"CO"}}, {0}, {-0.002}},
    {"Centro", {{"PM2.5"}, {"PM10"}, {"NO2"}, {"SO2"}, {"CO"}}, {0}, {-0.00380303030303031}},
    {"Cotocollao", {{"PM2.5"}, {"PM10"}, {"NO2"}, {"SO2"}, {"CO"}}, {0}, {-0.004893939}},
    {"Sangolqui", {{"PM2.5"}, {"PM10"}, {"NO2"}, {"SO2"}, {"CO"}}, {0}, {0}},
    {"Tumbaco", {{"PM2.5"}, {"PM10"}, {"NO2"}, {"SO2"}, {"CO"}}, {0}, {0}}};

int cantidad = 5;
struct RegistroFecha fecha;

//Función para predicción de 24h por zona con validación de datos
void menuPrediccion24hZona() {
    int zonaSeleccionada = -1;
    printf("Seleccione la zona para mostrar la prediccion de 24h:\n");
    for (int i = 0; i < cantidad; i++) {
        printf("%d. %s\n", i + 1, zonas[i].nombre);
    }
    do {
        printf("Ingrese el numero de la zona (1-%d): ", cantidad);
        if (scanf("%d", &zonaSeleccionada) != 1 || zonaSeleccionada < 1 || zonaSeleccionada > cantidad) {
            printf("Opción invalida. Intente de nuevo.\n");
            while (getchar() != '\n');
            zonaSeleccionada = -1;
        }
    } while (zonaSeleccionada < 1 || zonaSeleccionada > cantidad);
    zonaSeleccionada -= 1;

    // Validar si se ingresaron datos para la zona seleccionada
    int datosIngresados = 0;
    for (int j = 0; j < 5; j++) {
        if (zonas[zonaSeleccionada].datosContaminacion[j] > 0) {
            datosIngresados = 1;
            break;
        }
    }
    if (!datosIngresados) {
        printf("No se han ingresado datos para la zona %s. Por favor ingrese los datos primero.\n", zonas[zonaSeleccionada].nombre);
        return;
    }

    // Calcular y mostrar predicciones solo para la zona seleccionada
    // CO
    float valor_actual = zonas[zonaSeleccionada].datosContaminacion[4];
    float tendencia = zonas[zonaSeleccionada].valoresTendencia[4];
    float suma = 0;
    for (int h = 1; h <= 24; h++) {
        float prediccion = valor_actual + tendencia * h;
        suma += prediccion;
    }
    float promedio = suma / 24.0;
    printf("\n========= PREDICCION DE LA ZONA PARA LAS PROXIMAS 24 HORAS =========\n");
    printf("Zona: %s | Prediccion CO: %.2f\n", zonas[zonaSeleccionada].nombre, promedio);

    // PM10
    valor_actual = zonas[zonaSeleccionada].datosContaminacion[1];
    tendencia = zonas[zonaSeleccionada].valoresTendencia[1];
    suma = 0;
    for (int h = 1; h <= 24; h++) {
        float prediccion = valor_actual + tendencia * h;
        suma += prediccion;
    }
    promedio = suma / 24.0;
    printf("Zona: %s | Prediccion PM10: %.2f\n", zonas[zonaSeleccionada].nombre, promedio);

    // PM2.5
    valor_actual = zonas[zonaSeleccionada].datosContaminacion[0];
    tendencia = zonas[zonaSeleccionada].valoresTendencia[0];
    suma = 0;
    for (int h = 1; h <= 24; h++) {
        float prediccion = valor_actual + tendencia * h;
        suma += prediccion;
    }
    promedio = suma / 24.0;
    printf("Zona: %s | Prediccion PM2.5: %.2f\n", zonas[zonaSeleccionada].nombre, promedio);

    // NO2
    valor_actual = zonas[zonaSeleccionada].datosContaminacion[2];
    tendencia = zonas[zonaSeleccionada].valoresTendencia[2];
    suma = 0;
    for (int h = 1; h <= 24; h++) {
        float prediccion = valor_actual + tendencia * h;
        suma += prediccion;
    }
    promedio = suma / 24.0;
    printf("Zona: %s | Prediccion NO2: %.2f\n", zonas[zonaSeleccionada].nombre, promedio);

    // SO2
    valor_actual = zonas[zonaSeleccionada].datosContaminacion[3];
    tendencia = zonas[zonaSeleccionada].valoresTendencia[3];
    suma = 0;
    for (int h = 1; h <= 24; h++) {
        float prediccion = valor_actual + tendencia * h;
        suma += prediccion;
    }
    promedio = suma / 24.0;
    printf("Zona: %s | Prediccion SO2: %.2f\n", zonas[zonaSeleccionada].nombre, promedio);
    printf("===============================================================\n");
}

// Nueva función para imprimir reporte, sugerencias y advertencias por zona seleccionada
void menuReporteZona() {
    int zonaSeleccionada = -1;
    printf("Seleccione la zona para mostrar el reporte y sugerencias:\n");
    for (int i = 0; i < cantidad; i++) {
        printf("%d. %s\n", i + 1, zonas[i].nombre);
    }
    do {
        printf("Ingrese el numero de la zona (1-%d): ", cantidad);
        if (scanf("%d", &zonaSeleccionada) != 1 || zonaSeleccionada < 1 || zonaSeleccionada > cantidad) {
            printf("Opción inválida. Intente de nuevo.\n");
            while (getchar() != '\n');
            zonaSeleccionada = -1;
        }
    } while (zonaSeleccionada < 1 || zonaSeleccionada > cantidad);
    zonaSeleccionada -= 1;

    // Validar si se ingresaron datos para la zona seleccionada
    int datosIngresados = 0;
    for (int j = 0; j < 5; j++) {
        if (zonas[zonaSeleccionada].datosContaminacion[j] > 0) {
            datosIngresados = 1;
            break;
        }
    }
    if (!datosIngresados) {
        printf("No se han ingresado datos para la zona %s. Por favor ingrese los datos primero.\n", zonas[zonaSeleccionada].nombre);
        return;
    }

    // Calcular y actualizar predicciones de 24h para la zona seleccionada
    for (int j = 0; j < 5; j++) {
        float valor_actual = zonas[zonaSeleccionada].datosContaminacion[j];
        float tendencia = zonas[zonaSeleccionada].valoresTendencia[j];
        float suma = 0;
        for (int h = 1; h <= 24; h++) {
            float prediccion = valor_actual + tendencia * h;
            suma += prediccion;
        }
        float promedio = suma / 24.0f;
        zonas24[zonaSeleccionada].datosContaminacion[j] = promedio;
    }

    // Generar el nombre de archivo para la zona
    char filename[64];
    snprintf(filename, sizeof(filename), "reporte_%s.txt", zonas[zonaSeleccionada].nombre);

    // --- Generar el reporte de la zona en un buffer ---
    char buffer[4096];
    int offset = 0;
    offset += snprintf(buffer + offset, sizeof(buffer) - offset,
        "\n================ REPORTE DE LA ZONA: %s ================\n",
        zonas[zonaSeleccionada].nombre);
    offset += snprintf(buffer + offset, sizeof(buffer) - offset,
        "%-12s | %-10s | %-15s\n", "Contaminante", "Actual", "Prediccion 24h");
    offset += snprintf(buffer + offset, sizeof(buffer) - offset,
        "-----------------------------------------------\n");
    for (int j = 0; j < 5; j++) {
        offset += snprintf(buffer + offset, sizeof(buffer) - offset,
            "%-12s | %-10.2f | %-15.2f\n",
            zonas[zonaSeleccionada].contaminantes[j].nombre,
            zonas[zonaSeleccionada].datosContaminacion[j],
            zonas24[zonaSeleccionada].datosContaminacion[j]);
    }
    // Determinar contaminante más crítico
    int idx_mayor = 0;
    float max_contaminacion = zonas[zonaSeleccionada].datosContaminacion[0];
    for (int j = 1; j < 5; j++) {
        if (zonas[zonaSeleccionada].datosContaminacion[j] > max_contaminacion) {
            max_contaminacion = zonas[zonaSeleccionada].datosContaminacion[j];
            idx_mayor = j;
        }
    }
    offset += snprintf(buffer + offset, sizeof(buffer) - offset,
        "\nContaminante mas critico: %s (%.2f) - ",
        zonas[zonaSeleccionada].contaminantes[idx_mayor].nombre,
        max_contaminacion);
    // Sugerencias y advertencias
    // Clasificacion segun los cortes del indice de calidad del aire (AQI) para PM2.5.
    // Cada nivel tiene su archivo de recomendaciones en la carpeta "recomendaciones".
    const float limites[] = {12.0f, 35.4f, 55.4f, 150.4f, 250.4f};
    const char *niveles[] = {"Buena (Verde)", "Moderada (Amarilla)", "Danina para Grupos Sensibles (Naranja)",
                             "Danina (Roja)", "Muy Danina (Morada)", "Peligrosa (Granate)"};
    const char *archivos[] = {"recomendaciones/1-buena.txt", "recomendaciones/2-moderada.txt",
                              "recomendaciones/3-danina-grupos-sensibles.txt", "recomendaciones/4-danina.txt",
                              "recomendaciones/5-muy-danina.txt", "recomendaciones/6-peligrosa.txt"};
    int nivel = 0;
    while (nivel < 5 && max_contaminacion > limites[nivel]) {
        nivel++;
    }
    offset += snprintf(buffer + offset, sizeof(buffer) - offset, "Clasificacion: %s\n\n", niveles[nivel]);
    FILE *f = fopen(archivos[nivel], "r");
    if (f) {
        char linea[256];
        while (fgets(linea, sizeof(linea), f)) {
            offset += snprintf(buffer + offset, sizeof(buffer) - offset, "%s", linea);
        }
        fclose(f);
        offset += snprintf(buffer + offset, sizeof(buffer) - offset, "\n");
    } else {
        offset += snprintf(buffer + offset, sizeof(buffer) - offset, "(No se encontro el archivo %s)\n", archivos[nivel]);
    }
    offset += snprintf(buffer + offset, sizeof(buffer) - offset, "==============================================================\n");

    // Mostrar en pantalla
    printf("%s", buffer);

    // Guardar el reporte en el archivo de la zona
    FILE *f_out = fopen(filename, "w");
    if (f_out) {
        fputs(buffer, f_out);
        fclose(f_out);
        printf("Reporte guardado en %s\n", filename);
    } else {
        printf("No se pudo escribir el archivo de reporte de la zona.\n");
    }
}

// Función para mostrar el reporte por zona ya generado
void mostrarReporteZonaGenerado() {
    int zonaSeleccionada = -1;
    printf("Seleccione la zona para mostrar el reporte ya generado:\n");
    for (int i = 0; i < cantidad; i++) {
        printf("%d. %s\n", i + 1, zonas[i].nombre);
    }
    do {
        printf("Ingrese el numero de la zona (1-%d): ", cantidad);
        if (scanf("%d", &zonaSeleccionada) != 1 || zonaSeleccionada < 1 || zonaSeleccionada > cantidad) {
            printf("Opción inválida. Intente de nuevo.\n");
            while (getchar() != '\n');
            zonaSeleccionada = -1;
        }
    } while (zonaSeleccionada < 1 || zonaSeleccionada > cantidad);
    zonaSeleccionada -= 1;

    // Generar el nombre de archivo para la zona
    char filename[64];
    snprintf(filename, sizeof(filename), "reporte_%s.txt", zonas[zonaSeleccionada].nombre);

    FILE *reporte = fopen(filename, "r");
    if (!reporte) {
        printf("No existe un reporte generado para la zona %s. Genere un reporte primero.\n", zonas[zonaSeleccionada].nombre);
        return;
    }
    char linea[512];
    while (fgets(linea, sizeof(linea), reporte)) {
        printf("%s", linea);
    }
    fclose(reporte);
}