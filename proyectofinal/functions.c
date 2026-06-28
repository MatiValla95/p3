#include "functions.h"

/* ═══════════════════════════════════════════════════════════════
   MÓDULO 2 — Validación y limpieza
   ═══════════════════════════════════════════════════════════════ */

/**
 * Elimina el '\n' que deja fgets al final de la cadena.
 */
void limpiarCadena(char *cadena) {
    cadena[strcspn(cadena, "\n")] = '\0';
}

/**
 * Lee un entero del teclado. Repite la solicitud si la entrada
 * no es válida y limpia el buffer en cada intento fallido.
 */
int validarEntero(void) {
    int valor;
    while (scanf("%d", &valor) != 1) {
        printf("  Entrada invalida. Ingrese un numero entero: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n'); /* consumir el '\n' restante */
    return valor;
}

/**
 * Lee un flotante del teclado con la misma lógica de validación.
 */
float validarFlotante(void) {
    float valor;
    while (scanf("%f", &valor) != 1) {
        printf("  Entrada invalida. Ingrese un numero decimal: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');
    return valor;
}


/* ═══════════════════════════════════════════════════════════════
   MÓDULO 3 — Cálculos y predicción
   ═══════════════════════════════════════════════════════════════ */

/**
 * Calcula el Índice de Calidad del Aire a partir de los cuatro
 * contaminantes principales. Se da mayor peso al PM2.5 (0.5) por
 * ser el contaminante más crítico en zonas urbanas como Quito.
 *
 *   ICA = PM2.5*0.5 + SO2*0.2 + NO2*0.2 + CO2*0.1
 */
float calcularICAActual(DatosICA *datos) {
    return datos->pm25 * 0.5f
         + datos->so2  * 0.2f
         + datos->no2  * 0.2f
         + datos->co2  * 0.1f;
}

/**
 * Devuelve el promedio aritmético del historial de 30 días.
 */
float calcularPromedioHistorico(float historial[HISTORIAL_DIAS]) {
    float suma = 0.0f;
    int i;
    for (i = 0; i < HISTORIAL_DIAS; i++) {
        suma += historial[i];
    }
    return suma / HISTORIAL_DIAS;
}

/**
 * Predicción a 24 horas usando promedio ponderado:
 *   - Días 0–24 : peso 1.0
 *   - Días 25–29: peso 2.0  (más recientes, más representativos)
 *
 * Factor climático: si el viento es inferior a 10 km/h las
 * partículas se dispersan menos → multiplicador > 1.
 *   factor = 1.0 + (10 - viento) * 0.02   cuando viento < 10
 *   factor = 1.0                           en caso contrario
 */
float predecirContaminacion(float historial[HISTORIAL_DIAS],
                            float temp, float viento, float humedad) {
    float suma   = 0.0f;
    float pesos  = 0.0f;
    float peso;
    int i;

    (void)temp;     /* temperatura reservada para extensiones futuras */
    (void)humedad;  /* humedad  reservada para extensiones futuras    */

    for (i = 0; i < HISTORIAL_DIAS; i++) {
        peso   = (i >= 25) ? 2.0f : 1.0f;
        suma  += historial[i] * peso;
        pesos += peso;
    }

    float prediccion = suma / pesos;

    /* Aplicar factor de retención por viento bajo */
    if (viento < 10.0f) {
        float factor = 1.0f + (10.0f - viento) * 0.02f;
        prediccion *= factor;
    }

    return prediccion;
}


/* ═══════════════════════════════════════════════════════════════
   MÓDULO 4 — Alertas, recomendaciones y reporte
   ═══════════════════════════════════════════════════════════════ */

/**
 * Compara el ICA actual y el predicho con los límites establecidos
 * e imprime alertas preventivas cuando corresponde.
 */
void generarAlertas(float icaActual, float icaPredicho) {
    printf("\n   SISTEMA DE ALERTAS \n");

    /* Estado actual */
    if (icaActual <= ICA_BUENO) {
        printf("    Estado actual  : BUENO      (ICA = %.1f)          \n", icaActual);
    } else if (icaActual <= ICA_MODERADO) {
        printf("    Estado actual  : MODERADO   (ICA = %.1f)          \n", icaActual);
    } else if (icaActual <= ICA_DANINO) {
        printf("    Estado actual  : DANINO     (ICA = %.1f)        \n", icaActual);
    } else {
        printf("    Estado actual  : MUY DANINO (ICA = %.1f)       \n", icaActual);
    }

    /* Predicción */
    if (icaPredicho <= ICA_BUENO) {
        printf("    Prediccion 24h : BUENO      (ICA = %.1f)          \n", icaPredicho);
    } else if (icaPredicho <= ICA_MODERADO) {
        printf("    Prediccion 24h : MODERADO   (ICA = %.1f)          \n", icaPredicho);
    } else if (icaPredicho <= ICA_DANINO) {
        printf("    Prediccion 24h : DANINO     (ICA = %.1f)        \n", icaPredicho);
        printf("    ALERTA PREVENTIVA: se espera calidad dañina.       \n");
    } else {
        printf("    Prediccion 24h : MUY DANINO (ICA = %.1f)       \n", icaPredicho);
        printf("    ALERTA CRITICA: activar protocolos de emergencia.  \n");
    }

}

/**
 * Sugiere medidas de mitigación según el nivel del ICA.
 */
void emitirRecomendaciones(float ica) {
    printf("\n   RECOMENDACIONES \n");

    if (ica <= ICA_BUENO) {
        printf("    Calidad del aire saludable.                      \n");
        printf("    Actividades al aire libre sin restricciones.      \n");
    } else if (ica <= ICA_MODERADO) {
        printf("    Grupos sensibles deben limitar esfuerzo fisico.  \n");
        printf("    Monitorear niveles durante el dia.               \n");
    } else if (ica <= ICA_DANINO) {
        printf("    Aplicar medidas de Pico y Placa ampliadas.      \n");
        printf("    Suspender actividades deportivas al aire libre.  \n");
        printf("    Revision de normativas a industrias de la zona.  \n");
    } else {
        printf("  EMERGENCIA AMBIENTAL                            \n");
        printf("    Suspension inmediata de actividades externas.   \n");
        printf("    Restriccion vehicular total en la zona.         \n");
        printf("    Notificar a autoridades sanitarias (MSP/AME).   \n");
    }

}

/**
 * Genera un archivo de texto legible con el estado de cada zona.
 */
void exportarReporteTexto(ZonaQuito zonas[], int cantidad) {
    FILE *archivo = fopen(ARCHIVO_TXT, "w");
    if (archivo == NULL) {
        printf("  ERROR: No se pudo crear el archivo %s\n", ARCHIVO_TXT);
        return;
    }

    fprintf(archivo, "========================================================\n");
    fprintf(archivo, "  REPORTE DE CALIDAD DEL AIRE — QUITO, ECUADOR\n");
    fprintf(archivo, "  Sistema Integral de Gestion y Prediccion (SIGP-C)\n");
    fprintf(archivo, "========================================================\n\n");

    int i;
    for (i = 0; i < cantidad; i++) {
        ZonaQuito *z = &zonas[i];
        float icaActual   = calcularICAActual(&z->ica);
        float promHist    = calcularPromedioHistorico(z->historial);
        float prediccion  = predecirContaminacion(z->historial,
                                z->temperatura, z->viento, z->humedad);

        fprintf(archivo, "Zona: %s\n", z->nombre);
        fprintf(archivo, "  Temperatura : %.1f °C\n", z->temperatura);
        fprintf(archivo, "  Viento      : %.1f km/h\n", z->viento);
        fprintf(archivo, "  Humedad     : %.1f %%\n",  z->humedad);
        fprintf(archivo, "  Contaminantes actuales:\n");
        fprintf(archivo, "    PM2.5 = %.2f  |  CO2 = %.2f\n",
                z->ica.pm25, z->ica.co2);
        fprintf(archivo, "    SO2   = %.2f  |  NO2 = %.2f\n",
                z->ica.so2,  z->ica.no2);
        fprintf(archivo, "  ICA actual      : %.2f\n", icaActual);
        fprintf(archivo, "  Promedio 30 dias: %.2f\n", promHist);
        fprintf(archivo, "  Prediccion 24h  : %.2f\n", prediccion);

        /* Clasificación en texto */
        const char *estado;
        if      (icaActual <= ICA_BUENO)    estado = "BUENO";
        else if (icaActual <= ICA_MODERADO) estado = "MODERADO";
        else if (icaActual <= ICA_DANINO)   estado = "DANINO";
        else                                estado = "MUY DANINO";
        fprintf(archivo, "  Clasificacion   : %s\n", estado);
        fprintf(archivo, "\n");
    }

    fprintf(archivo, "========================================================\n");
    fclose(archivo);
    printf("  Reporte exportado correctamente a: %s\n", ARCHIVO_TXT);
}


/* ═══════════════════════════════════════════════════════════════
   MÓDULO 5 — Persistencia de datos (archivos binarios)
   ═══════════════════════════════════════════════════════════════ */

/**
 * Guarda el arreglo completo de zonas en un archivo binario.
 * Primero escribe la cantidad de zonas (int) y luego los datos.
 */
void guardarDatosBinario(ZonaQuito zonas[], int cantidad) {
    FILE *archivo = fopen(ARCHIVO_BIN, "wb");
    if (archivo == NULL) {
        printf("  ERROR: No se pudo abrir %s para escritura.\n", ARCHIVO_BIN);
        return;
    }
    fwrite(&cantidad, sizeof(int), 1, archivo);
    fwrite(zonas, sizeof(ZonaQuito), (size_t)cantidad, archivo);
    fclose(archivo);
    printf("  Datos guardados correctamente en: %s\n", ARCHIVO_BIN);
}

/**
 * Carga el arreglo de zonas desde el archivo binario.
 * Retorna la cantidad de zonas cargadas, o 0 si falla.
 */
int cargarDatosBinario(ZonaQuito zonas[], int capacidadMaxima) {
    FILE *archivo = fopen(ARCHIVO_BIN, "rb");
    if (archivo == NULL) {
        return 0; /* archivo no existe todavía */
    }

    int cantidad = 0;
    if (fread(&cantidad, sizeof(int), 1, archivo) != 1) {
        fclose(archivo);
        return 0;
    }

    if (cantidad < 0 || cantidad > capacidadMaxima) {
        fclose(archivo);
        return 0;
    }

    size_t leidos = fread(zonas, sizeof(ZonaQuito), (size_t)cantidad, archivo);
    fclose(archivo);
    return (int)leidos;
}


/* ═══════════════════════════════════════════════════════════════
   MÓDULO 6 — Inicialización y menú
   ═══════════════════════════════════════════════════════════════ */

void inicializarZonasPorDefecto(ZonaQuito zonas[], int *cantidad) {
    const char *nombres[MAX_ZONAS] = {
        "Cumbaya",
        "Centro Historico",
        "Calderon",
        "Quitumbe",
        "La Mariscal"
    };
    int i, j;
    for (i = 0; i < MAX_ZONAS; i++) {
        strncpy(zonas[i].nombre, nombres[i], sizeof(zonas[i].nombre) - 1);
        zonas[i].nombre[sizeof(zonas[i].nombre) - 1] = '\0';
        zonas[i].temperatura = 18.0f;
        zonas[i].viento      = 12.0f;
        zonas[i].humedad     = 70.0f;
        zonas[i].ica.pm25    = 15.0f;
        zonas[i].ica.co2     = 400.0f;
        zonas[i].ica.so2     = 5.0f;
        zonas[i].ica.no2     = 10.0f;
        for (j = 0; j < HISTORIAL_DIAS; j++) {
            zonas[i].historial[j] = 30.0f + (float)(j % 10);
        }
    }
    *cantidad = MAX_ZONAS;
}

void imprimirEncabezado(void) {
    printf("\n");
    printf("     SIGP-C: Sistema de Gestion y Prediccion de        \n");
    printf("           Contaminacion del Aire — Quito, Ecuador   \n");
}

void imprimirMenu(void) {
    printf("\n");
    printf("MENU PRINCIPAL\n");
    printf("  1. Ingresar / Actualizar datos de una zona         \n");
    printf("  2. Ver contaminacion actual y promedio historico   \n");
    printf("  3. Prediccion 24h + alertas y recomendaciones      \n");
    printf("  4. Exportar reporte de texto                       \n");
    printf("  5. Guardar datos y salir                           \n");
    printf("Seleccione una opcion: ");
}

void opcionIngresarDatos(ZonaQuito zonas[], int cantidad) {
    int i;
    printf("\n  Zonas disponibles:\n");
    for (i = 0; i < cantidad; i++) {
        printf("    %d. %s\n", i + 1, zonas[i].nombre);
    }
    printf("  Seleccione la zona (1-%d): ", cantidad);
    int idx = validarEntero() - 1;

    if (idx < 0 || idx >= cantidad) {
        printf("  Zona invalida.\n");
        return;
    }

    ZonaQuito *z = &zonas[idx];
    printf("\n  === Zona: %s ===\n", z->nombre);

    printf("  Temperatura (°C)    : ");
    z->temperatura = validarFlotante();

    printf("  Viento (km/h)       : ");
    z->viento = validarFlotante();

    printf("  Humedad (%%)         : ");
    z->humedad = validarFlotante();

    printf("  PM2.5 (µg/m³)       : ");
    z->ica.pm25 = validarFlotante();

    printf("  CO2 (ppm)           : ");
    z->ica.co2 = validarFlotante();

    printf("  SO2 (µg/m³)         : ");
    z->ica.so2 = validarFlotante();

    printf("  NO2 (µg/m³)         : ");
    z->ica.no2 = validarFlotante();

    float icaNuevo = calcularICAActual(&z->ica);
    int j;
    for (j = 0; j < HISTORIAL_DIAS - 1; j++) {
        z->historial[j] = z->historial[j + 1];
    }
    z->historial[HISTORIAL_DIAS - 1] = icaNuevo;

    printf("  Datos actualizados. ICA calculado: %.2f\n", icaNuevo);
}

void opcionVerContaminacion(ZonaQuito zonas[], int cantidad) {
    int i;
    printf("\n  %-20s  %8s  %8s\n", "Zona", "ICA Act.", "Prom.30d");
    printf("  %-20s  %8s  %8s\n",
           "--------------------", "--------", "--------");
    for (i = 0; i < cantidad; i++) {
        float ica  = calcularICAActual(&zonas[i].ica);
        float prom = calcularPromedioHistorico(zonas[i].historial);
        printf("  %-20s  %8.2f  %8.2f\n", zonas[i].nombre, ica, prom);
    }
}

void opcionPrediccion(ZonaQuito zonas[], int cantidad) {
    int i;
    printf("\n  Zonas disponibles:\n");
    for (i = 0; i < cantidad; i++) {
        printf("    %d. %s\n", i + 1, zonas[i].nombre);
    }
    printf("  Seleccione la zona (1-%d): ", cantidad);
    int idx = validarEntero() - 1;

    if (idx < 0 || idx >= cantidad) {
        printf("  Zona invalida.\n");
        return;
    }

    ZonaQuito *z = &zonas[idx];
    float icaActual  = calcularICAActual(&z->ica);
    float prediccion = predecirContaminacion(z->historial,
                           z->temperatura, z->viento, z->humedad);

    printf("\n  Zona: %s\n", z->nombre);
    generarAlertas(icaActual, prediccion);
    emitirRecomendaciones(prediccion);
}
