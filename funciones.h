#include <stdio.h>

//Estructuras
typedef struct Contaminante {
    char nombre[20];
} Contaminante;

typedef struct RegistroFecha {
    int dia;
    int mes;
    int anio;
    int hora;
} RegistroFecha;

typedef struct Zona {
    char nombre[20];
    Contaminante contaminantes[5];
    float datosContaminacion[5];
    float valoresTendencia[5]; // antes valoresPrediccion/valoresPendiente
} Zona;

// Declaraciones de variables globales (no definiciones)
extern Zona zonas[5];
extern Zona zonas24[5];
extern int cantidad;
extern RegistroFecha fecha;

// Prototipos de funciones
void ingresarDatos();
void menuPrediccion24hZona();
void menuReporteZona();
void mostrarReporteZonaGenerado();
float calcularIndiceAQI(int contaminante, float concentracion);
int nivelDesdeIndice(float indice);
