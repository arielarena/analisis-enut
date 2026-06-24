#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../tdavector/vector.h"
#include "../matrices/matriz.h"
#include "../funcionesGenericas/funciones.h"
#include "../CodRet/CodRet.h"

// Numero maximo de caracteres para evitar desbordamientos al leer las lineas del archivo CSV
// La cabecera tiene una longitud de menos de 7300 caracteres, por lo que con 7500 no deberia haber problema
#define MAX_LIN 7500

// ESTRUCTURAS
// Estructura para almacenar las estadisticas por region
typedef struct
{
    int region;
    int cant_registros;
    int cant_hogares_est;
    int cant_personas_est;
    char nombreRegion[10];
} RegistroRegion;

// Estructura para almacenar las estadisticas por grupo etario
typedef struct
{
    int cant_registros;
    int cant_hogares_est;
} Estadisticas;

// Estructura para almacenar los resultados de la poblacion en relacion al trabajo
typedef struct
{
    char categoria[30];
    double oya;
    double tt;
    double tnr;
} PoblacionTrabajo;

// Punteros a funcion
typedef int (*PosicionesCabecera)(char *linea, Registro *pos);
typedef int (*ParseoLinea)(char *linea, void *estructura, Registro *pos);
typedef int (*Clasificador)(const void *estructura);

// Funciones
int aperturaArchCSV(const char *nomArch, Vector *vector, PosicionesCabecera posiciones, ParseoLinea parseo);
int ponderadoRegion(Vector *vector, const char *nomArch);
int clasificacionRangoEtario(Vector *vector, const char *nomArch);
int distribucionHogares(Vector *vector, const char *nomArch);
int analisisDistribucionPorcentual(Vector *vector, const char *nomArch);
int distribucionPorcentualCuidadoHogar(Vector *vector, const char *nomArch);
void calcularPorcentajes(Vector *vector, int cantCategorias, Clasificador clasificar, const char *columna, const char **etiquetas, PoblacionTrabajo *resultado);
int porcentajePoblacionTrabajoSexo(Vector *vector, const char *nomArch);
int porcentajePoblacionTrabajoEdad(Vector *vector, const char *nomArch);
int generarArchivoTrabajoPorTipo(Vector *vector, const char *nomArch);
int promedioTiempoTrabajoTransformado(const char *nomArch);
int promedioTiempoTrabajoPorSexo(const char *nomArch);
int promedioTiempoTrabajoPorGrupoEdad(const char *nomArch);
int tipoTrabajoDesdeCadena(const char *texto);
int grupoEdadDesdeCadena(const char *texto);

const char *obtenerEtiquetaGrupoEdad(int edad_sel);
const char *obtenerNombreTipoTrabajo(int tipoTrabajo);

static void formatearTiempoHHMM(double totalMinutos, char *buffer, size_t tam);

int main()
{
    const char *nomArch = "enut2021_base.csv";
    int err;
    Vector vBase;

    if (!vectorCrear(&vBase, sizeof(Registro)))
    {
        return SIN_MEM;
    }

    // Punto 1
    if ((err = ponderadoRegion(&vBase, nomArch)) != TODO_OK)
    {
        printf("Error en la funcion: ponderadoRegion, codigo: %d", err);
        return err;
    }
    vectorVaciar(&vBase);
    putchar('\n');

    // Punto 2
    if ((err = clasificacionRangoEtario(&vBase, nomArch)) != TODO_OK)
    {
        printf("Error en la funcion: clasificacionRangoEtario, codigo: %d", err);
        return err;
    }
    vectorVaciar(&vBase);
    putchar('\n');

    // Punto 3
    if ((err = distribucionHogares(&vBase, nomArch)) != TODO_OK)
    {
        printf("Error en la funcion: distribucionHogares, codigo: %d", err);
        return err;
    }
    vectorVaciar(&vBase);
    putchar('\n');

    // Punto 4
    if ((err = analisisDistribucionPorcentual(&vBase, nomArch)) != TODO_OK)
    {
        printf("Error en la funcion: analisisDistribucionPorcentual, codigo: %d", err);
        return err;
    }
    vectorVaciar(&vBase);
    putchar('\n');

    // Punto 5
    if ((err = distribucionPorcentualCuidadoHogar(&vBase, nomArch)) != TODO_OK)
    {
        printf("Error en la funcion: distribucionPorcentualCuidadoHogar, codigo: %d", err);
        return err;
    }
    vectorVaciar(&vBase);
    putchar('\n');

    // Punto 6
    if ((err = porcentajePoblacionTrabajoSexo(&vBase, nomArch)) != TODO_OK)
    {
        printf("Error en la funcion: porcentajePoblacionTrabajoSexo, codigo: %d", err);
        return err;
    }
    vectorVaciar(&vBase);
    putchar('\n');

    // Punto 7
    if ((err = porcentajePoblacionTrabajoEdad(&vBase, nomArch)) != TODO_OK)
    {
        printf("Error en la funcion: porcentajePoblacionTrabajoEdad, codigo: %d", err);
        return err;
    }
    vectorVaciar(&vBase);
    putchar('\n');

    // Punto 8
    if ((err = generarArchivoTrabajoPorTipo(&vBase, nomArch)) != TODO_OK)
    {
        printf("Error en la funcion: generarArchivoTrabajoPorTipo, codigo: %d", err);
        return err;
    }
    vectorVaciar(&vBase);
    putchar('\n');

    // Punto 9
    if ((err = promedioTiempoTrabajoTransformado("enut2021_transformado.csv")) != TODO_OK)
    {
        printf("Error en la funcion: promedioTiempoTrabajoTransformado, codigo: %d", err);
        return err;
    }
    vectorVaciar(&vBase);
    putchar('\n');

    // Punto 10
    if ((err = promedioTiempoTrabajoPorSexo("enut2021_transformado.csv")) != TODO_OK)
    {
        printf("Error en la funcion: promedioTiempoTrabajoPorSexo, codigo: %d", err);
        return err;
    }
    vectorVaciar(&vBase);
    putchar('\n');

    // Punto 11
    if ((err = promedioTiempoTrabajoPorGrupoEdad("enut2021_transformado.csv")) != TODO_OK)
    {
        printf("Error en la funcion: promedioTiempoTrabajoPorGrupoEdad, codigo: %d", err);
        return err;
    }
    vectorVaciar(&vBase);
    putchar('\n');

    vectorDestruir(&vBase);
    return 0;
}

int aperturaArchCSV(const char *nomArch, Vector *vector, PosicionesCabecera posiciones, ParseoLinea parseo)
{
    FILE *arch = fopen(nomArch, "r");
    if (!arch)
    {
        return ERR_ARCH;
    }

    void *estructura = malloc(vector->tamElem);
    if (!estructura)
    {
        fclose(arch);
        return SIN_MEM;
    }

    Registro pos;
    memset(&pos, -1, sizeof(pos));
    char linea[MAX_LIN];

    if (fgets(linea, MAX_LIN, arch) != NULL)
    {
        if (posiciones(linea, &pos) != TODO_OK)
        {
            fclose(arch);
            free(estructura);
            return ERR_POS;
        }
    }

    while (fgets(linea, MAX_LIN, arch) != NULL)
    {
        if (parseo(linea, estructura, &pos) == TODO_OK)
        {
            if (vectorInsertarAlFinal(vector, estructura) != TODO_OK)
            {
                fclose(arch);
                free(estructura);
                printf("Error al insertar elemento en el vector\n");
                return SIN_MEM;
            }
        }
        else
        {
            printf("Error en el formato de la linea\n");
        }
    }

    fclose(arch);
    free(estructura);
    return TODO_OK;
}

int ponderadoRegion(Vector *vector, const char *nomArch)
{
    int err;
    if ((err = aperturaArchCSV(nomArch, vector, posicionesRegion, parseoLineaRegion)) != TODO_OK)
    {
        printf("Error en la apertura del archivo CSV\n");
        return err;
    }

    RegistroRegion *estadisticas = malloc(6 * sizeof(RegistroRegion));
    if (!estadisticas)
    {
        return SIN_MEM;
    }

    const void *ult = vector->vec + (vector->ce - 1) * vector->tamElem;
    Registro *reg;
    RegistroRegion *pEst;
    RegistroRegion inicial[6] = {
        {1, 0, 0, 0, "GBA"},
        {2, 0, 0, 0, "PAMPEANA"},
        {3, 0, 0, 0, "NOROESTE"},
        {4, 0, 0, 0, "NORESTE"},
        {5, 0, 0, 0, "CUYO"},
        {6, 0, 0, 0, "PATAGONIA"}};

    if (vector->ce == 0)
    {
        puts("No hay registros para procesar en ponderadoRegion.");
        return SIN_REG;
    }

    memcpy(estadisticas, inicial, 6 * sizeof(RegistroRegion));

    for (void *i = vector->vec; i <= ult; i += vector->tamElem)
    {
        reg = (Registro *)i;

        if (reg->region >= 1 && reg->region <= 6)
        {
            pEst = estadisticas + (reg->region - 1);
            pEst->cant_registros++;
            if (reg->whog != -1)
                pEst->cant_hogares_est += reg->whog;
            if (reg->wper != -1)
                pEst->cant_personas_est += reg->wper;
        }
    }

    puts("------------------------------------------------- 1. Ponderado por Region -------------------------------------------------\n");
    printf("|%-6s|%15s|%20s|%20s|%15s|\n", "REGION", "cant_registros", "cant_hogares_est", "cant_personas_est", "nombre.region");

    for (int i = 0; i < 6; i++)
    {
        pEst = estadisticas + i;
        printf("|%-6d|%15d|%20d|%20d|%15s|\n", pEst->region, pEst->cant_registros, pEst->cant_hogares_est, pEst->cant_personas_est, pEst->nombreRegion);
    }

    free(estadisticas);
    return TODO_OK;
}

int clasificacionRangoEtario(Vector *vector, const char *nomArch)
{
    int err;
    if ((err = aperturaArchCSV(nomArch, vector, posicionesRangoEtario, parseoLineaRangoEtario)) != TODO_OK)
    {
        printf("Error en la apertura del archivo CSV\n");
        return err;
    }

    Registro *reg;
    const void *ult = vector->vec + (vector->ce - 1) * vector->tamElem;
    const char *etiquetas[] = {"14 a 29 anios", "30 a 64 anios", "65 anios o mas"};
    int conteo[4] = {0};
    int hogares[4] = {0};
    int personas[4] = {0};
    int grupo;
    int totalRegistros = 0;
    int totalHogares = 0;
    int totalPersonas = 0;

    if (vector->ce == 0)
    {
        puts("No hay registros para procesar en clasificacionRangoEtario.");
        return SIN_REG;
    }

    for (void *i = vector->vec; i <= ult; i += vector->tamElem)
    {
        reg = (Registro *)i;
        grupo = -1;

        if (reg->edad_sel >= 14 && reg->edad_sel <= 29)
            grupo = 0;
        else if (reg->edad_sel >= 30 && reg->edad_sel <= 64)
            grupo = 1;
        else if (reg->edad_sel >= 65)
            grupo = 2;

        if (grupo != -1)
        {
            (*(conteo + grupo))++;
            if (reg->whog > 0)
                (*(hogares + grupo)) += reg->whog;
            if (reg->wper > 0)
                (*(personas + grupo)) += reg->wper;
        }
    }

    puts("\n------------------------------------------------- 2. Clasificacion por Rango Etario -------------------------------------------------\n");
    printf("|%-20s|%17s|%17s|%17s|\n", "GRUPO_EDAD_SEL", "cant_registros", "hogares_totales", "personas_totales");

    for (int j = 0; j < 3; j++)
    {
        printf("|%-20s|%17d|%17d|%17d|\n", *(etiquetas + j), *(conteo + j), *(hogares + j), *(personas + j));
        totalRegistros += *(conteo + j);
        totalHogares += *(hogares + j);
        totalPersonas += *(personas + j);
    }

    printf("|%-20s|%17d|%17d|%17d|\n", "Total", totalRegistros, totalHogares, totalPersonas);

    return TODO_OK;
}

int distribucionHogares(Vector *vector, const char *nomArch)
{
    int err;
    if ((err = aperturaArchCSV(nomArch, vector, posicionesHogares, parseoLineaHogares)) != TODO_OK)
    {
        printf("Error en la apertura del archivo CSV\n");
        return err;
    }

    int f = 4, c = 6;
    int **matrizHogares = (int **)crearMatrizCero(f, c, sizeof(int));
    if (!matrizHogares)
    {
        return SIN_MEM;
    }

    Registro *reg;
    const void *ult = vector->vec + (vector->ce - 1) * vector->tamElem;
    int fila;

    const char *tipoHogar[] = {
        "Solo hasta 13 anios",
        "Solo 14 y mas",
        "Ambos tipos",
        "Sin demandantes"};

    if (vector->ce == 0)
    {
        puts("No hay registros para procesar en distribucionHogares.");
        return SIN_REG;
    }

    for (void *i = vector->vec; i <= ult; i += vector->tamElem)
    {
        reg = (Registro *)i;
        fila = -1;

        if (reg->region >= 1 && reg->region <= 6)
        {
            if (reg->tipo_hogar_dcporedad == 1)
                fila = 0;
            else if (reg->tipo_hogar_dcporedad == 2)
                fila = 1;
            else if (reg->tipo_hogar_dcporedad == 3)
                fila = 2;
            else if (reg->tipo_hogar_dcporedad == -1)
                fila = 3;
        }

        if (fila != -1)
        {
            matrizHogares[fila][reg->region - 1] += reg->whog;
        }
    }

    puts("\n------------------------------------------------- 3. Distribucion por hogares -------------------------------------------------\n");
    printf("|%20s|%12s|%12s|%12s|%12s|%12s|%12s|\n", "TIPO_HOGAR_DCPOREDAD", "GBA", "PAMPEANA", "NOROESTE", "NORESTE", "CUYO", "PATAGONIA");

    for (int i = 0; i < f; i++)
    {
        printf("|%-20s", *(tipoHogar + i));
        for (int j = 0; j < c; j++)
        {
            printf("|%12d", matrizHogares[i][j]);
        }
        printf("|\n");
    }

    destruirMatriz((void **)matrizHogares, f);
    return TODO_OK;
}

int analisisDistribucionPorcentual(Vector *vector, const char *nomArch)
{
    int err;
    if ((err = aperturaArchCSV(nomArch, vector, posicionesDemandantes, parseoLineaDemandantes)) != TODO_OK)
    {
        printf("Error en la apertura del archivo CSV\n");
        return err;
    }

    Registro *reg;
    const char *regiones[] = {"GBA", "PAMPEANA", "NOROESTE", "NORESTE", "CUYO", "PATAGONIA"};
    const char *tipoHogarDCTotal[] = {"Hay al menos un demandante de cuidado", "No hay demandantes de cuidado"};
    const char *edadDemandante[] = {"Hasta 13", "De 14 y mas", "Ambos grupos etarios"};
    const void *ult = vector->vec + (vector->ce - 1) * vector->tamElem;
    int fila, columna;
    Estadisticas **matrizDCTotal = NULL;
    Estadisticas **matrizDCEdad = NULL;
    double proporcion;

    if (vector->ce == 0)
    {
        puts("No hay registros para procesar en analisisDistribucionPorcentual.");
        return SIN_REG;
    }

    matrizDCTotal = (Estadisticas **)crearMatrizCero(6, 2, sizeof(Estadisticas));
    matrizDCEdad = (Estadisticas **)crearMatrizCero(6, 3, sizeof(Estadisticas));
    if (!matrizDCTotal || !matrizDCEdad)
    {
        if (matrizDCTotal)
            destruirMatriz((void **)matrizDCTotal, 6);
        if (matrizDCEdad)
            destruirMatriz((void **)matrizDCEdad, 6);
        return SIN_MEM;
    }

    for (void *i = vector->vec; i <= ult; i += vector->tamElem)
    {
        reg = (Registro *)i;

        if (reg->region >= 1 && reg->region <= 6)
        {
            fila = reg->region - 1;

            if (reg->tipo_hogar_dctotal == 0 || reg->tipo_hogar_dctotal == 1)
            {
                matrizDCTotal[fila][reg->tipo_hogar_dctotal].cant_registros++;
                matrizDCTotal[fila][reg->tipo_hogar_dctotal].cant_hogares_est += reg->whog;
            }

            columna = reg->tipo_hogar_dcporedad - 1;

            if (reg->tipo_hogar_dctotal == 1 && reg->tipo_hogar_dcporedad >= 1 && reg->tipo_hogar_dcporedad <= 3)
            {
                matrizDCEdad[fila][columna].cant_registros++;
                matrizDCEdad[fila][columna].cant_hogares_est += reg->whog;
            }
        }
    }

    puts("\n------------------------------------------------- 4. Analisis distribucion porcentual -------------------------------------------------\n");
    printf("|%-9s|%37s|%14s|%16s|\n", "REGION", "TIPO_HOGAR_DCTOTAL", "cant_registros", "cant_hogares_est");

    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            printf("|%-9s|%37s|%14d|%16d|\n", *(regiones + i), *(tipoHogarDCTotal + j), matrizDCTotal[i][j].cant_registros, matrizDCTotal[i][j].cant_hogares_est);
        }
    }

    putchar('\n');

    printf("|%-9s|%14s|%29s|%23s|%27s|%10s|\n", "REGION", "cant_registros", "cant_hogares_dem_cuidado_edad", "Edad_demandante_cuidado", "hogares_totales_dem_cuidado", "proporcion");

    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (matrizDCTotal[i][1].cant_hogares_est > 0)
            {
                proporcion = ((double)matrizDCEdad[i][j].cant_hogares_est / matrizDCTotal[i][1].cant_hogares_est) * 100;
            }
            else
            {
                proporcion = 0.0;
            }

            printf("|%-9s|%14d|%29d|%23s|%27d|%10.2f|\n", *(regiones + i), matrizDCEdad[i][j].cant_registros, matrizDCEdad[i][j].cant_hogares_est, *(edadDemandante + j), matrizDCTotal[i][1].cant_hogares_est, proporcion);
        }
    }

    putchar('\n');

    printf("|%23s|%9s|%9s|%9s|%9s|%9s|%9s|\n", "Edad_demandante_cuidado", "GBA", "PAMPEANA", "NOROESTE", "NORESTE", "CUYO", "PATAGONIA");

    for (int j = 0; j < 3; j++)
    {
        printf("|%-23s", *(edadDemandante + j));

        for (int i = 0; i < 6; i++)
        {
            if (matrizDCTotal[i][1].cant_hogares_est > 0)
            {
                proporcion = ((double)matrizDCEdad[i][j].cant_hogares_est / matrizDCTotal[i][1].cant_hogares_est) * 100;
            }
            else
            {
                proporcion = 0.0;
            }

            printf("|%9.2f", proporcion);
        }

        printf("|\n");
    }

    destruirMatriz((void **)matrizDCTotal, 6);
    destruirMatriz((void **)matrizDCEdad, 6);

    return TODO_OK;
}

int distribucionPorcentualCuidadoHogar(Vector *vector, const char *nomArch)
{
    int err;
    if ((err = aperturaArchCSV(nomArch, vector, posicionesCuidadoHogar, parseoLineaCuidadoHogar)) != TODO_OK)
    {
        puts("Error en la apertura del archivo\n");
        return err;
    }

    Registro *reg;
    Estadisticas **matrizCuidado = NULL;
    double porcentaje;
    int totalHogaresRegion;
    int fila;
    const void *ult = vector->vec + (vector->ce - 1) * vector->tamElem;
    const char *cuidadoHogar[] = {"Ninguno recibe cuidado exclusivo del hogar", "Cuidado exclusivo del propio hogar"};

    if (vector->ce == 0)
    {
        puts("No hay registros para procesar en distribucionPorcentualCuidadoHogar.");
        return SIN_REG;
    }

    matrizCuidado = (Estadisticas **)crearMatrizCero(6, 2, sizeof(Estadisticas));
    if (!matrizCuidado)
    {
        return SIN_MEM;
    }

    for (void *i = vector->vec; i <= ult; i += vector->tamElem)
    {
        reg = (Registro *)i;

        if (reg->tipo_hogar_dctotal == 1 && reg->region >= 1 && reg->region <= 6)
        {
            fila = reg->region - 1;

            if (reg->cuidado_solo_hogar == 0 || reg->cuidado_solo_hogar == 1)
            {
                matrizCuidado[fila][reg->cuidado_solo_hogar].cant_hogares_est += reg->whog;
            }
        }
    }

    puts("\n------------------------------------------------- 5. Hogares con cuidado exclusivo del hogar -------------------------------------------------\n");
    printf("|%-42s|%9s|%9s|%9s|%9s|%9s|%9s|\n", "CUIDADO_SOLO_HOGAR", "GBA", "PAMPEANA", "NOROESTE", "NORESTE", "CUYO", "PATAGONIA");

    for (int j = 0; j < 2; j++)
    {
        printf("|%-42s", *(cuidadoHogar + j));

        for (int i = 0; i < 6; i++)
        {
            totalHogaresRegion = matrizCuidado[i][0].cant_hogares_est + matrizCuidado[i][1].cant_hogares_est;
            if (totalHogaresRegion > 0)
            {
                porcentaje = ((double)matrizCuidado[i][j].cant_hogares_est / totalHogaresRegion) * 100;
            }
            else
            {
                porcentaje = 0.0;
            }
            printf("|%9.2f", porcentaje);
        }

        printf("|\n");
    }

    destruirMatriz((void **)matrizCuidado, 6);
    return TODO_OK;
}

void calcularPorcentajes(Vector *vector, int cantCategorias, Clasificador clasificar, const char *tituloColumna, const char **etiquetas, PoblacionTrabajo *resultado)
{
    int fila;
    int filaTotal = cantCategorias;
    double **matrizTrabajo = (double **)crearMatrizCero(cantCategorias + 1, 4, sizeof(double));
    if (!matrizTrabajo)
    {
        return;
    }

    Registro *reg;
    const void *ult = vector->vec + (vector->ce - 1) * vector->tamElem;

    if (vector->ce == 0)
    {
        return;
    }

    for (int i = 0; i <= cantCategorias; i++)
    {
        strcpy((resultado + i)->categoria, "");
        (resultado + i)->oya = 0.0;
        (resultado + i)->tt = 0.0;
        (resultado + i)->tnr = 0.0;
    }

    for (void *i = vector->vec; i <= ult; i += vector->tamElem)
    {
        reg = (Registro *)i;

        if (reg->wper > 0)
        {
            fila = clasificar((void *)reg);

            if (fila != -1)
            {
                matrizTrabajo[fila][0] += reg->wper;

                if (reg->tp_grangrupo_oya == 1)
                    matrizTrabajo[fila][1] += reg->wper;
                if (reg->tp_grangrupo_tt == 1)
                    matrizTrabajo[fila][2] += reg->wper;
                if (reg->tp_grangrupo_tnr == 1)
                    matrizTrabajo[fila][3] += reg->wper;
            }
        }
    }

    for (int i = 0; i < cantCategorias; i++)
    {
        matrizTrabajo[filaTotal][0] += matrizTrabajo[i][0];
        matrizTrabajo[filaTotal][1] += matrizTrabajo[i][1];
        matrizTrabajo[filaTotal][2] += matrizTrabajo[i][2];
        matrizTrabajo[filaTotal][3] += matrizTrabajo[i][3];
    }

    printf("\n|%-15s|%40s|%20s|%25s|\n", tituloColumna, "TP_GRANGRUPO_OCUPACIONYAUTOCONSUMO", "TP_GRANGRUPO_TNR", "TP_GRANGRUPO_TRABAJOTOTAL");

    for (int i = 0; i <= cantCategorias; i++)
    {
        strcpy((resultado + i)->categoria, *(etiquetas + i));

        if (matrizTrabajo[i][0] > 0)
        {
            (resultado + i)->oya = ((double)matrizTrabajo[i][1] / matrizTrabajo[i][0]) * 100;
            (resultado + i)->tt = ((double)matrizTrabajo[i][2] / matrizTrabajo[i][0]) * 100;
            (resultado + i)->tnr = ((double)matrizTrabajo[i][3] / matrizTrabajo[i][0]) * 100;
        }
        else
        {
            (resultado + i)->oya = 0.0;
            (resultado + i)->tt = 0.0;
            (resultado + i)->tnr = 0.0;
        }

        printf("|%-15s|%40.2f|%20.2f|%25.2f|\n", (resultado + i)->categoria, (resultado + i)->oya, (resultado + i)->tnr, (resultado + i)->tt);
    }

    destruirMatriz((void **)matrizTrabajo, cantCategorias + 1);
}

int porcentajePoblacionTrabajoSexo(Vector *vector, const char *nomArch)
{
    PoblacionTrabajo *resultados = malloc(3 * sizeof(PoblacionTrabajo));
    if (!resultados)
    {
        return SIN_MEM;
    }

    int err;
    if ((err = aperturaArchCSV(nomArch, vector, posicionesPoblacionTrabajoSexo, parseoLineaPoblacionTrabajoSexo)) != TODO_OK)
    {
        puts("Error en la apertura del archivo CSV\n");
        free(resultados);
        return err;
    }

    FILE *archBin = fopen("punto6.bin", "wb");
    if (!archBin)
    {
        printf("Error al crear el archivo binario.\n");
        free(resultados);
        return ERR_ARCH;
    }

    const char *etiquetas[] = {"Mujer", "Hombre", "Total"};

    puts("\n------------------------------------------------- 6. Porcentaje de la poblacion que realiza cada tipo de trabajo segun sexo  -------------------------------------------------");
    calcularPorcentajes(vector, 2, clasificarSexo, "SEXO_SEL", etiquetas, resultados);

    fwrite(resultados, sizeof(PoblacionTrabajo), 3, archBin);
    puts("\nArchivo 'punto6.bin' generado exitosamente.\n");
    fclose(archBin);
    free(resultados);

    return TODO_OK;
}

int porcentajePoblacionTrabajoEdad(Vector *vector, const char *nomArch)
{
    PoblacionTrabajo *resultados = malloc(4 * sizeof(PoblacionTrabajo));
    if (!resultados)
    {
        return SIN_MEM;
    }

    int err;
    if ((err = aperturaArchCSV(nomArch, vector, posicionesPoblacionTrabajoEdad, parseoLineaPoblacionTrabajoEdad)) != TODO_OK)
    {
        puts("Error en la apertura del archivo CSV\n");
        free(resultados);
        return err;
    }

    FILE *archTexto = fopen("punto7.txt", "w");
    if (!archTexto)
    {
        puts("Error al crear el archivo de texto.\n");
        free(resultados);
        return ERR_ARCH;
    }

    const char *etiquetas[] = {"14 a 29 anios ", "30 a 64 anios ", "65 anios o mas", "Total"};

    puts("\n------------------------------------------------- 7. Porcentaje de la poblacion que realiza cada tipo de trabajo segun edad  -------------------------------------------------");
    calcularPorcentajes(vector, 3, clasificarEdad, "GRUPO_EDAD_SEL", etiquetas, resultados);

    fprintf(archTexto, "%-20s|%36s|%20s|%26s|\n", "GRUPO_EDAD_SEL", "TP_GRANGRUPO_OCUPACIONYAUTOCONSUMO", "TP_GRANGRUPO_TNR", "TP_GRANGRUPO_TRABAJOTOTAL");
    for (int i = 0; i < 4; i++)
    {
        fprintf(archTexto, "%-20s|%36.2f|%20.2f|%26.2f|\n", (resultados + i)->categoria, (resultados + i)->oya, (resultados + i)->tnr, (resultados + i)->tt);
    }
    puts("\nArchivo 'punto7.txt' generado exitosamente.\n");

    fclose(archTexto);
    free(resultados);
    return TODO_OK;
}

const char *obtenerEtiquetaGrupoEdad(int edad_sel)
{
    if (edad_sel >= 14 && edad_sel <= 29)
        return "14 a 29 anios";
    if (edad_sel >= 30 && edad_sel <= 64)
        return "30 a 64 anios";
    if (edad_sel >= 65)
        return "65 anios o mas";
    switch (edad_sel)
    {
    case 0:
        return "14 a 29 anios";
    case 1:
        return "30 a 64 anios";
    case 2:
        return "65 anios o mas";
    default:
        return "Desconocido";
    }

    return "Desconocido";
}

const char *obtenerNombreTipoTrabajo(int tipoTrabajo)
{
    switch (tipoTrabajo)
    {
    case 0:
        return "Trabajo total";
    case 1:
        return "Ocupacion y autoconsumo";
    case 2:
        return "Trabajo no remunerado";
    case 3:
        return "Actividades personales";
    default:
        return "Desconocido";
    }
}

int generarArchivoTrabajoPorTipo(Vector *vector, const char *nomArch)
{
    int err;
    if ((err = aperturaArchCSV(nomArch, vector, posicionesTransformacionTrabajo, parseoLineaTransformacionTrabajo)) != TODO_OK)
    {
        puts("Error en la apertura del archivo CSV para transformacion.");
        return err;
    }

    FILE *archSalida = fopen("enut2021_transformado.csv", "w");
    if (!archSalida)
    {
        return ERR_ARCH;
    }

    Registro *reg;
    const void *ult = vector->vec + (vector->ce - 1) * vector->tamElem;
    const char *grupoEdad;

    if (vector->ce == 0)
    {
        puts("No hay registros para procesar en generarArchivoTrabajoPorTipo.");
        fclose(archSalida);
        return SIN_REG;
    }

    fprintf(archSalida, "Id,WHOG,WPER,REGION,SEXO_SEL,GRUPO_EDAD_SEL,TIPO_TRABAJO,TIEMPO,VALOR\n");

    for (void *i = vector->vec; i <= ult; i += vector->tamElem)
    {
        reg = (Registro *)i;
        grupoEdad = obtenerEtiquetaGrupoEdad(reg->edad_sel);
        int tiempos[4] = {reg->tcs_grangrupo_trabajototal, reg->tcs_grangrupo_oya, reg->tcs_grangrupo_tnr, reg->tcs_grangrupo_personales};
        int valores[4] = {reg->tp_grangrupo_tt, reg->tp_grangrupo_oya, reg->tp_grangrupo_tnr, reg->tp_grangrupo_personales};

        for (int tipo = 0; tipo < 4; tipo++)
        {
            //
            if ((*(tiempos + tipo)) != -1 && (*(valores + tipo)) != -1)
            {
                fprintf(archSalida, "%d,%d,%d,%d,%d,\"%s\",\"%s\",",
                        reg->id,
                        reg->whog,
                        reg->wper,
                        reg->region,
                        reg->sexo_sel,
                        grupoEdad,
                        obtenerNombreTipoTrabajo(tipo));

                if ((*(tiempos + tipo)) >= 0)
                    fprintf(archSalida, "%d,", *(tiempos + tipo));
                else
                    fprintf(archSalida, ",");

                if ((*(valores + tipo)) >= 0)
                    fprintf(archSalida, "%d\n", *(valores + tipo));
                else
                    fprintf(archSalida, "\n");
            }
        }
    }

    fclose(archSalida);
    puts("\nArchivo 'enut2021_transformado.csv' generado exitosamente.\n");
    return TODO_OK;
}

int tipoTrabajoDesdeCadena(const char *texto)
{
    if (texto == NULL)
        return -1;

    if (strcmp(texto, "Trabajo total") == 0)
        return 0;
    if (strcmp(texto, "Ocupacion y autoconsumo") == 0)
        return 1;
    if (strcmp(texto, "Trabajo no remunerado") == 0)
        return 2;
    if (strcmp(texto, "Actividades personales") == 0)
        return 3;

    return -1;
}

static void limpiarCampoCSV(char *campo)
{
    char *inicio = campo;
    char *fin = campo + strlen(campo) - 1;

    while (*inicio == ' ' || *inicio == '\t' || *inicio == '"')
        inicio++;
    while (fin >= inicio && (*fin == ' ' || *fin == '\t' || *fin == '"' || *fin == '\r' || *fin == '\n'))
        *fin-- = '\0';

    if (inicio != campo)
        memmove(campo, inicio, strlen(inicio) + 1);
}

int promedioTiempoTrabajoTransformado(const char *nomArch)
{
    FILE *arch = fopen(nomArch, "r");
    if (!arch)
        return ERR_ARCH;

    char linea[MAX_LIN];
    int idxID = -1, idxWper = -1, idxTipoTrabajo = -1, idxTiempo = -1, idxValor = -1;
    int tipo;
    long long sumaNumerador[4] = {0};
    long long sumaDenominador[4] = {0};

    double promedio = 0.0;
    char tiempoHHMM[6];

    // para el parseo
    char *token;
    int pos = 0;

    int wper;
    int tiempo;
    int valor;

    if (fgets(linea, MAX_LIN, arch) == NULL)
    {
        fclose(arch);
        return SIN_LIN;
    }

    // parsear cabecera
    token = strtok(linea, ",");
    while (token != NULL)
    {
        limpiarCampoCSV(token);
        if ((strcmp(token, "Id") == 0) || (strcmp(token, "ID") == 0))
            idxID = pos;
        else if (strcmp(token, "WPER") == 0)
            idxWper = pos;
        else if (strcmp(token, "TIPO_TRABAJO") == 0)
            idxTipoTrabajo = pos;
        else if (strcmp(token, "TIEMPO") == 0)
            idxTiempo = pos;
        else if (strcmp(token, "VALOR") == 0)
            idxValor = pos;

        pos++;
        token = strtok(NULL, ",");
    }

    if (idxID == -1 || idxWper == -1 || idxTipoTrabajo == -1 || idxTiempo == -1 || idxValor == -1)
    {
        fclose(arch);
        return ERR_POS;
    }

    while (fgets(linea, MAX_LIN, arch) != NULL)
    {
        wper = 0;
        tiempo = 0;
        valor = 0;

        token = strtok(linea, ",");
        pos = 0;
        while (token != NULL)
        {
            limpiarCampoCSV(token);

            if (pos == idxWper)
            {
                if (strcmp(token, "NA") != 0 && *token != '\0')
                    wper = caracterADigito(token);
            }
            else if (pos == idxTipoTrabajo)
            {
                tipo = tipoTrabajoDesdeCadena(token);
            }
            else if (pos == idxTiempo)
            {
                if (strcmp(token, "NA") != 0 && *token != '\0')
                    tiempo = caracterADigito(token);
            }
            else if (pos == idxValor)
            {
                if (strcmp(token, "NA") != 0 && *token != '\0')
                    valor = caracterADigito(token);
            }

            pos++;
            token = strtok(NULL, ",");
        }

        if (valor == 1)
        {
            *(sumaNumerador + tipo) += (long long)tiempo * wper;
            *(sumaDenominador + tipo) += wper;
        }
    }

    fclose(arch);

    // calcular y mostrar promedios
    printf("\n------------------------------------------------- 9. Promedio de tiempo ponderado por tipo de trabajo -------------------------------------------------\n");
    printf("\n|%-35s|%20s|\n", "TIPO_TRABAJO", "TIEMPO_PROMEDIO");

    for (int i = 0; i < 4; i++)
    {
        promedio = 0.0;
        if ((*(sumaDenominador + i)) > 0)
            promedio = (double)(*(sumaNumerador + i)) / (double)(*(sumaDenominador + i));

        formatearTiempoHHMM(promedio, tiempoHHMM, sizeof(tiempoHHMM));
        printf("|%-35s|%20s|\n", obtenerNombreTipoTrabajo(i), tiempoHHMM);
    }

    return TODO_OK;
}

static void formatearTiempoHHMM(double totalMinutos, char *buffer, size_t tam)
{
    if (totalMinutos <= 0.0)
    {
        if (tam >= 6)
        {
            *buffer = '0';
            *(buffer + 1) = '0';
            *(buffer + 2) = ':';
            *(buffer + 3) = '0';
            *(buffer + 4) = '0';
            *(buffer + 5) = '\0';
        }
        else if (tam > 0)
        {
            *buffer = '\0';
        }
        return;
    }

    int minutosAInt = (int)(totalMinutos);
    int horas = (minutosAInt % 3600) / 60;
    int minutos = minutosAInt % 60;

    if (tam >= 6)
    {
        *buffer = '0' + (horas / 10) % 10;
        *(buffer + 1) = '0' + horas % 10;
        *(buffer + 2) = ':';
        *(buffer + 3) = '0' + (minutos / 10) % 10;
        *(buffer + 4) = '0' + minutos % 10;
        *(buffer + 5) = '\0';
    }
    else if (tam > 0)
    {
        *buffer = '\0';
    }
}

int grupoEdadDesdeCadena(const char *texto)
{
    if (texto == NULL)
        return -1;

    if (strcmp(texto, "14 a 29 anios") == 0)
        return 0;
    if (strcmp(texto, "30 a 64 anios") == 0)
        return 1;
    if (strcmp(texto, "65 anios o mas") == 0)
        return 2;

    return -1;
}

int promedioTiempoTrabajoPorSexo(const char *nomArch)
{
    FILE *arch = fopen(nomArch, "r");
    if (!arch)
        return ERR_ARCH;

    char linea[MAX_LIN];
    int idxWper = -1, idxSexo = -1, idxTipo = -1, idxTiempo = -1, idxValor = -1;

    long long sumaNumerador[2][4] = {{0}};
    long long sumaDenominador[2][4] = {{0}};

    double promedioMujer = 0.0;
    double promedioHombre = 0.0;
    char tiempoMujer[4][6];
    char tiempoHombre[4][6];

    // para el parseo
    char *token;
    int pos = 0;

    int wper;
    int sexo;
    int tipo;
    int tiempo;
    int valor;

    if (fgets(linea, MAX_LIN, arch) == NULL)
    {
        fclose(arch);
        return SIN_LIN;
    }

    // parsear cabecera
    token = strtok(linea, ",");
    while (token != NULL)
    {
        limpiarCampoCSV(token);
        if (strcmp(token, "WPER") == 0)
            idxWper = pos;
        else if (strcmp(token, "SEXO_SEL") == 0)
            idxSexo = pos;
        else if (strcmp(token, "TIPO_TRABAJO") == 0)
            idxTipo = pos;
        else if (strcmp(token, "TIEMPO") == 0)
            idxTiempo = pos;
        else if (strcmp(token, "VALOR") == 0)
            idxValor = pos;

        pos++;
        token = strtok(NULL, ",");
    }

    if (idxWper == -1 || idxSexo == -1 || idxTipo == -1 || idxTiempo == -1 || idxValor == -1)
    {
        fclose(arch);
        return ERR_POS;
    }

    while (fgets(linea, MAX_LIN, arch) != NULL)
    {
        wper = 0;
        sexo = -1;
        tipo = -1;
        tiempo = 0;
        valor = 0;

        token = strtok(linea, ",");
        pos = 0;
        while (token != NULL)
        {
            limpiarCampoCSV(token);
            if (pos == idxWper)
            {
                if (strcmp(token, "NA") != 0 && *token != '\0')
                    wper = caracterADigito(token);
            }
            else if (pos == idxSexo)
            {
                if (strcmp(token, "NA") != 0 && *token != '\0')
                    sexo = caracterADigito(token);
            }
            else if (pos == idxTipo)
            {
                tipo = tipoTrabajoDesdeCadena(token);
            }
            else if (pos == idxTiempo)
            {
                if (strcmp(token, "NA") != 0 && *token != '\0')
                    tiempo = caracterADigito(token);
            }
            else if (pos == idxValor)
            {
                if (strcmp(token, "NA") != 0 && *token != '\0')
                    valor = caracterADigito(token);
            }

            pos++;
            token = strtok(NULL, ",");
        }

        if (tipo >= 0 && tipo < 4 && valor == 1 && (sexo == 1 || sexo == 2))
        {
            int sexoIndex = (sexo == 1) ? 0 : 1;
            sumaNumerador[sexoIndex][tipo] += (long long)tiempo * wper;
            sumaDenominador[sexoIndex][tipo] += wper;
        }
    }

    fclose(arch);

    // calcular y mostrar promedios
    printf("\n------------------------------------------------- 10. Promedio de tiempo ponderado por tipo de trabajo y sexo -------------------------------------------------\n");
    printf("\n|%-10s|%25s|%25s|%25s|%25s|\n", "SEXO_SEL", "Trabajo total", "Ocupacion y autoconsumo", "Trabajo no remunerado", "Actividades personales");

    for (int i = 0; i < 4; i++)
    {
        promedioMujer = 0.0;
        promedioHombre = 0.0;
        if (sumaDenominador[0][i] > 0)
            promedioMujer = (double)sumaNumerador[0][i] / (double)sumaDenominador[0][i];
        if (sumaDenominador[1][i] > 0)
            promedioHombre = (double)sumaNumerador[1][i] / (double)sumaDenominador[1][i];

        formatearTiempoHHMM(promedioMujer, *(tiempoMujer + i), sizeof(tiempoMujer));
        formatearTiempoHHMM(promedioHombre, *(tiempoHombre + i), sizeof(tiempoHombre));
    }
    printf("|%-10s", "Mujer");
    for (int i = 0; i < 4; i++)
    {
        printf("|%25s", *(tiempoMujer + i));
    }
    printf("|\n|%-10s", "Hombre");
    for (int i = 0; i < 4; i++)
    {
        printf("|%25s", *(tiempoHombre + i));
    }
    printf("|\n");
    return TODO_OK;
}

int promedioTiempoTrabajoPorGrupoEdad(const char *nomArch)
{
    FILE *arch = fopen(nomArch, "r");
    if (!arch)
        return ERR_ARCH;

    char linea[MAX_LIN];
    int idxWper = -1, idxGrupoEdad = -1, idxTipo = -1, idxTiempo = -1, idxValor = -1;
    long long sumaNumerador[4][3] = {{0}};
    long long sumaDenominador[4][3] = {{0}};

    double promedio = 0.0;
    char promedioTipo[4][6];

    // para el parseo
    char *token;
    int pos = 0;

    int wper;
    int grupoEdad;
    int tipo;
    int tiempo;
    int valor;

    if (fgets(linea, MAX_LIN, arch) == NULL)
    {
        fclose(arch);
        return SIN_LIN;
    }

    // parsear cabecera
    token = strtok(linea, ",");
    while (token != NULL)
    {
        limpiarCampoCSV(token);
        if (strcmp(token, "WPER") == 0)
            idxWper = pos;
        else if (strcmp(token, "GRUPO_EDAD_SEL") == 0)
            idxGrupoEdad = pos;
        else if (strcmp(token, "TIPO_TRABAJO") == 0)
            idxTipo = pos;
        else if (strcmp(token, "TIEMPO") == 0)
            idxTiempo = pos;
        else if (strcmp(token, "VALOR") == 0)
            idxValor = pos;

        pos++;
        token = strtok(NULL, ",");
    }

    if (idxWper == -1 || idxGrupoEdad == -1 || idxTipo == -1 || idxTiempo == -1 || idxValor == -1)
    {
        fclose(arch);
        return ERR_POS;
    }

    while (fgets(linea, MAX_LIN, arch) != NULL)
    {
        wper = 0;
        grupoEdad = -1;
        tipo = -1;
        tiempo = 0;
        valor = 0;

        token = strtok(linea, ",");
        pos = 0;
        while (token != NULL)
        {
            limpiarCampoCSV(token);
            if (pos == idxWper)
            {
                if (strcmp(token, "NA") != 0 && *token != '\0')
                    wper = caracterADigito(token);
            }
            else if (pos == idxGrupoEdad)
            {
                grupoEdad = grupoEdadDesdeCadena(token);
            }
            else if (pos == idxTipo)
            {
                tipo = tipoTrabajoDesdeCadena(token);
            }
            else if (pos == idxTiempo)
            {
                if (strcmp(token, "NA") != 0 && *token != '\0')
                    tiempo = caracterADigito(token);
            }
            else if (pos == idxValor)
            {
                if (strcmp(token, "NA") != 0 && *token != '\0')
                    valor = caracterADigito(token);
            }

            pos++;
            token = strtok(NULL, ",");
        }

        if (tipo >= 0 && tipo < 4 && grupoEdad >= 0 && grupoEdad < 3 && valor == 1)
        {
            sumaNumerador[tipo][grupoEdad] += (long long)tiempo * wper;
            sumaDenominador[tipo][grupoEdad] += wper;
        }
    }

    fclose(arch);

    // calcular y mostrar promedios
    printf("\n------------------------------------------------- 11. Promedio de tiempo ponderado por tipo de trabajo y grupo etario -------------------------------------------------\n");
    printf("\n|%-15s|%20s|%25s|%25s|%25s|\n", "GRUPO_EDAD_SEL", "Trabajo total", "Ocupacion y autoconsumo", "Trabajo no remunerado", "Actividades personales");

    for (int j = 0; j < 3; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            promedio = 0.0;
            if (sumaDenominador[i][j] > 0)
                promedio = (double)sumaNumerador[i][j] / (double)sumaDenominador[i][j];
            formatearTiempoHHMM(promedio, *(promedioTipo + i), sizeof(*(promedioTipo + i)));
        }

        printf("|%-15s|%20s|%25s|%25s|%25s|\n", obtenerEtiquetaGrupoEdad(j), *promedioTipo, *(promedioTipo + 1), *(promedioTipo + 2), *(promedioTipo + 3));
    }

    return TODO_OK;
}
