#include <stdlib.h>
#include <string.h>
#include "matriz.h"

void **crearMatriz(int filas, int columnas, size_t tamElem)
{
    void **mat = malloc(filas * sizeof(void *));
    if (!mat)
        return NULL;

    void **ult = mat + filas - 1;

    for (void **i = mat; i <= ult; i++)
    {
        *i = malloc(columnas * tamElem);
        if (!*i)
        {
            destruirMatriz(mat, i - mat);
            return NULL;
        }
    }

    return mat;
}

void **crearMatrizCero(int filas, int columnas, size_t tamElem)
{
    void **mat = crearMatriz(filas, columnas, tamElem);
    if (!mat)
        return NULL;

    for (int i = 0; i < filas; i++)
        memset(mat[i], 0, columnas * tamElem);

    return mat;
}

void destruirMatriz(void **mat, int filas)
{
    void **ult = mat + (filas - 1);

    for (void **i = mat; i <= ult; i++)
        free(*i);
    free(mat);
}

void mostrarMatriz(void **mat, int filas, int columnas)
{
    for (int i = 0; i < filas; i++)
    {
        for (int j = 0; j < columnas; j++)
            printf("[%3d]", ((int *)mat[i])[j]);
        putchar('\n');
    }
}

int matrizSumaDP(int orden, void **mat)
{
    int acum = 0;
    for (int i = 0; i < orden; i++)
        acum += ((int *)mat[i])[i];
    return acum;
}

int matrizSumaDS(int orden, void **mat)
{
    int acum = 0;
    for (int i = 0, j = orden - 1; i < orden; i++, j--)
        acum += ((int *)mat[i])[j];
    return acum;
}
int matrizSumaTriangInfDP(int orden, void **mat)
{
    int acum = 0;
    for (int i = 1; i < orden; i++)
        for (int j = 0; j < i; j++)
            acum += ((int *)mat[i])[j];
    return acum;
}
int matrizSumaTriangSupDP(int orden, void **mat)
{
    int acum = 0;
    for (int i = 0; i <= orden - 2; i++)
        for (int j = i + 1; j < orden; j++)
            acum += ((int *)mat[i])[j];
    return acum;
}
int matrizSumaTriangInfDS(int orden, void **mat)
{
    int acum = 0;
    for (int i = 1; i < orden; i++)
        for (int j = orden - 1; j >= orden - i; j--)
            acum += ((int *)mat[i])[j];
    return acum;
}
int matrizSumaTriangSupDS(int orden, void **mat)
{
    int acum = 0;
    int limI = orden - 2;
    for (int i = 0, limJ = limI; i <= limI; i++, limJ--)
        for (int j = 0; j <= limJ; j++)
            acum += ((int *)mat[i])[j];
    return acum;
}

int matrizSumaTriangIzq(int orden, void **mat)
{
    int acum = 0;
    int mitad = orden / 2;
    if (orden % 2 == 0)
    {
        for (int i = 1; i < orden - 1; i++)
            for (int j = 0; j < i && j < 2 * mitad - i - 1; j++)
                acum += ((int *)mat[i])[j];
    }
    else
    {
        for (int i = 1; i < orden - 1; i++)
            for (int j = 0; j < i && j < 2 * mitad - i; j++)
                acum += ((int *)mat[i])[j];
    }

    return acum;
}

int matrizSumaTriangDer(int orden, void **mat)
{
    int acum = 0;
    int lim = orden - 1;
    if (orden % 2 == 0)
    {
        for (int i = 1; i < lim; i++)
            for (int j = lim; j >= orden - i && j > i; j--)
                acum += ((int *)mat[i])[j];
    }
    else
    {
        for (int i = 1; i < lim; i++)
            for (int j = lim; j >= lim - i + 1 && j > i; j--)
                acum += ((int *)mat[i])[j];
    }

    return acum;
}

int matrizSumaTriangSup(int orden, void **mat)
{
    int acum = 0;
    int mitad = orden / 2;
    for (int i = 0; i < mitad; i++)
        for (int j = i + 1; j < orden - i - 1; j++)
            acum += ((int *)mat[i])[j];
    return acum;
}
int matrizSumaTriangInf(int orden, void **mat)
{

    int acum = 0;
    int mitad = orden / 2;
    for (int i = orden - 1; i > mitad; i--)
        for (int j = orden - i; j < i; j++)
            acum += ((int *)mat[i])[j];
    return acum;
}
