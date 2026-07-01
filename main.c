#include "functions.h"

int main(void) {
    ZonaQuito zonas[MAX_ZONAS];
    int numZonas = 0;
    int opcion;

    imprimirEncabezado();

    /* Intentar cargar datos persistidos; si no existen, usar defaults */
    numZonas = cargarDatosBinario(zonas, MAX_ZONAS);
    if (numZonas > 0) {
        printf("\n+---------------------------------------------------------------+\n");
        printf("| Datos cargados desde %s (%d zonas).\n", ARCHIVO_BIN, numZonas);
        printf("+---------------------------------------------------------------+\n");
    } else {
        printf("\n+---------------------------------------------------------------+\n");
        printf("| Archivo de datos no encontrado. "
               "Inicializando con valores por defecto...\n");
        printf("+---------------------------------------------------------------+\n");
        inicializarZonasPorDefecto(zonas, &numZonas);
    }

    printf("\n+---------------------------------------------------------------+\n");
    printf("| Estado inicial de las zonas                                   |\n");
    printf("+---------------------------------------------------------------+\n");
    opcionVerContaminacion(zonas, numZonas);

    do {
        imprimirMenu();
        opcion = validarEnteroEnRango(1, 6, "opcion del menu");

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
                opcionPanoramaHistorial30Dias(zonas, numZonas);
                break;

            case 6:
                guardarDatosBinario(zonas, numZonas);
                printf("\n+-----------------------------------------------------------------+\n");
                printf("| Gracias por confiar en Eco Technology Systems. Hasta luego.     |\n");
                printf("+-----------------------------------------------------------------+\n\n");
                break;

        }
    } while (opcion != 6);

    return 0;
}