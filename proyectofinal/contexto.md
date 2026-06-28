# Plan de Ejecución para IA: Sistema Integral de Gestión y Predicción de Contaminación en C

**Contexto General para la IA:**
[cite_start]Actúa como un desarrollador experto en C y profesor de Programación 1. Tu objetivo es desarrollar un sistema de monitoreo y predicción de contaminación del aire[cite: 24, 25]. El código debe cumplir estrictamente con los siguientes parámetros:
- **Lenguaje:** C estándar.
- [cite_start]**Restricciones:** No usar librerías externas para cálculos avanzados o manejo de archivos (solo estándar de C como `stdio.h`, `stdlib.h`, `string.h`)[cite: 39].
- [cite_start]**Herramientas obligatorias:** Uso de arreglos, estructuras (anidadas), punteros, funciones modulares y archivos binarios[cite: 36, 38].
- **Ubicación:** El sistema está diseñado para la ciudad de Quito, Ecuador.

Por favor, ejecuta el desarrollo de este código siguiendo estrictamente los "Módulos de Generación" a continuación. Genera el código paso a paso, esperando mi confirmación entre cada módulo.

---

## Módulo 1: Definición de Estructuras de Datos y Cabeceras
**Instrucciones para la IA:**
Genera la cabecera del archivo, las importaciones necesarias y define las siguientes estructuras de datos:
1.  [cite_start]Crea una estructura `DatosICA` que contenga variables de tipo `float` para PM2.5, CO2, SO2 y NO2[cite: 23].
2.  Crea una estructura `ZonaQuito` que incluya:
    * Nombre de la zona (cadena de caracteres, ej: "Cumbaya", "Centro Historico", "Calderon", "Quitumbe", "La Mariscal").
    * [cite_start]Temperatura, velocidad del viento y nivel de humedad (flotantes)[cite: 30].
    * [cite_start]Una variable anidada de tipo `DatosICA` para los niveles actuales[cite: 29].
    * [cite_start]Un arreglo de 30 posiciones (flotantes) para almacenar el historial del ICA de los últimos 30 días[cite: 32].
3.  Usa `typedef` para facilitar la declaración de estas estructuras en el resto del código.

---

## Módulo 2: Funciones de Validación y Limpieza
**Instrucciones para la IA:**
Implementa las siguientes funciones de utilidad para garantizar que el programa no sufra fallos o bloqueos por entradas incorrectas del usuario:
1.  `void limpiarCadena(char *cadena)`: Debe utilizar `strcspn(cadena, "\n") = 0;` para eliminar el salto de línea generado por funciones como `fgets`.
2.  `int validarEntero()`: Función que lea la entrada del teclado, limpie el buffer (`while(getchar() != '\n');`) en caso de error, y retorne un entero válido.
3.  `float validarFlotante()`: Similar a la anterior, pero que garantice la captura de un número de punto flotante válido para las mediciones climáticas y de contaminantes.

---

## Módulo 3: Lógica Matemática y Predicción
**Instrucciones para la IA:**
Implementa las funciones que manejan los cálculos principales utilizando punteros para modificar las estructuras cuando sea necesario:
1.  `float calcularICAActual(struct DatosICA *datos)`: Recibe un puntero a los datos de contaminación y retorna el valor calculado del Índice de Calidad del Aire (usa una fórmula estándar simplificada).
2.  [cite_start]`float calcularPromedioHistorico(float historial[30])`: Calcula el promedio del arreglo de los últimos 30 días[cite: 32].
3.  [cite_start]`float predecirContaminacion(float historial[30], float temp, float viento, float humedad)`: Implementa un algoritmo de predicción usando un promedio ponderado matemático[cite: 30, 37]. Dale un peso mayor a los índices más recientes del arreglo (días 25-30) y aplica un factor de multiplicación leve basado en el clima (ej. menos viento = mayor retención de partículas).

---

## Módulo 4: Sistema de Alertas, Recomendaciones y Reportes
**Instrucciones para la IA:**
Crea funciones que procesen los resultados del Módulo 3 para emitir información al usuario:
1.  `void generarAlertas(float icaActual, float icaPredicho)`: Compara los valores con los límites aceptables (ej. > 100 es dañino). [cite_start]Imprime alertas preventivas si la predicción excede el límite[cite: 31].
2.  [cite_start]`void emitirRecomendaciones(float ica)`: Basado en rangos, usa `printf` para sugerir medidas de mitigación como restricción vehicular (Pico y Placa), suspensión de actividades al aire libre o revisión de normativas industriales[cite: 33].
3.  [cite_start]`void exportarReporteTexto(struct ZonaQuito zonas[], int cantidad)`: Crea un archivo `.txt` legible que resuma el estado actual y las predicciones de cada zona[cite: 34].

---

## Módulo 5: Persistencia de Datos (Archivos Binarios)
**Instrucciones para la IA:**
El sistema debe mantener la información entre ejecuciones. Implementa:
1.  [cite_start]`void guardarDatosBinario(struct ZonaQuito zonas[], int cantidad)`: Utiliza `fopen` (modo "wb") y `fwrite` para guardar el arreglo completo de zonas[cite: 38].
2.  `int cargarDatosBinario(struct ZonaQuito zonas[], int capacidadMaxima)`: Utiliza `fopen` (modo "rb") y `fread` para recuperar los registros históricos. [cite_start]Debe retornar la cantidad de zonas cargadas exitosamente[cite: 38].

---

## Módulo 6: Función `main` y Menú de Interacción
**Instrucciones para la IA:**
Ensambla el programa final:
1.  [cite_start]Declara un arreglo de `ZonaQuito` (mínimo 5 zonas)[cite: 25].
2.  Intenta cargar los datos del archivo binario al iniciar; si no existe, inicializa las 5 zonas con datos por defecto o solicita la captura manual.
3.  Implementa un menú interactivo usando `do-while` y `switch` que permita al usuario:
    * Ingresar/Actualizar datos actuales por zona.
    * Ver niveles de contaminación actuales y promedios.
    * Ejecutar predicción a 24 horas y ver alertas/recomendaciones.
    * Exportar el reporte.
    * Guardar en binario y salir.
4.  Asegúrate de que la asignación de variables de entrada a la estructura funcione correctamente, evitando errores comunes de referencia de memoria.