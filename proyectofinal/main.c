#include "functions.h"

/* ═══════════════════════════════════════════════════════════════
   FUNCIÓN PRINCIPAL
   ═══════════════════════════════════════════════════════════════ */
int main(void) {
    ZonaQuito zonas[MAX_ZONAS];
    int numZonas = 0;
    int opcion;

    imprimirEncabezado();

    /* Intentar cargar datos persistidos; si no existen, usar defaults */
    numZonas = cargarDatosBinario(zonas, MAX_ZONAS);
    if (numZonas > 0) {
        printf("\n  Datos cargados desde %s (%d zonas).\n",
               ARCHIVO_BIN, numZonas);
    } else {
        printf("\n  Archivo de datos no encontrado. "
               "Inicializando con valores por defecto...\n");
        inicializarZonasPorDefecto(zonas, &numZonas);
    }

    do {
        imprimirMenu();
        opcion = validarEntero();

        switch (opcion) {
            case 1:
                opcionIngresarDatos(zonas, numZonas);
                break;

            case 2:
                opcionVerContaminacion(zonas, numZonas);
                break;

            case 3:
                opcionPrediccion(zonas, numZonas);
                break;

            case 4:
                exportarReporteTexto(zonas, numZonas);
                break;

            case 5:
                guardarDatosBinario(zonas, numZonas);
                printf("\nHasta luego.\n\n");
                break;

            default:
                printf("  Opcion no valida. Intente de nuevo.\n");
                break;
        }
    } while (opcion != 5);

    return 0;
}