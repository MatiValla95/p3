#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ─── Constantes ─────────────────────────────────────────────── */
#define MAX_ZONAS       5
#define HISTORIAL_DIAS  30
#define ARCHIVO_BIN     "datos.bin"
#define ARCHIVO_TXT     "reporte.txt"

/* ─── Rangos ICA ─────────────────────────────────────────────── */
#define ICA_BUENO       50.0f
#define ICA_MODERADO   100.0f
#define ICA_DANINO     150.0f

/* ─── Estructuras ────────────────────────────────────────────── */
typedef struct {
    float pm25;
    float co2;
    float so2;
    float no2;
} DatosICA;

typedef struct {
    char    nombre[50];
    float   temperatura;
    float   viento;
    float   humedad;
    DatosICA ica;
    float   historial[HISTORIAL_DIAS];
} ZonaQuito;

/* ─── Módulo 2: Validación y limpieza ───────────────────────── */
void  limpiarCadena(char *cadena);
int   validarEntero(void);
float validarFlotante(void);

/* ─── Módulo 3: Cálculos y predicción ──────────────────────── */
float calcularICAActual(DatosICA *datos);
float calcularPromedioHistorico(float historial[HISTORIAL_DIAS]);
float predecirContaminacion(float historial[HISTORIAL_DIAS],
                            float temp, float viento, float humedad);

/* ─── Módulo 4: Alertas, recomendaciones y reporte ─────────── */
void generarAlertas(float icaActual, float icaPredicho);
void emitirRecomendaciones(float ica);
void exportarReporteTexto(ZonaQuito zonas[], int cantidad);

/* ─── Módulo 5: Persistencia binaria ────────────────────────── */
void guardarDatosBinario(ZonaQuito zonas[], int cantidad);
int  cargarDatosBinario(ZonaQuito zonas[], int capacidadMaxima);

/* ─── Módulo 6: Inicialización y menú ──────────────────────── */
void inicializarZonasPorDefecto(ZonaQuito zonas[], int *cantidad);
void imprimirEncabezado(void);
void imprimirMenu(void);
void opcionIngresarDatos(ZonaQuito zonas[], int cantidad);
void opcionVerContaminacion(ZonaQuito zonas[], int cantidad);
void opcionPrediccion(ZonaQuito zonas[], int cantidad);

#endif /* FUNCTIONS_H */