#ifndef MATRIZ_H_INCLUDED
#define MATRIZ_H_INCLUDED

#include <stdlib.h>
#include <stdio.h>

void **crearMatriz(int filas, int columnas, size_t tamElem);
void **crearMatrizCero(int filas, int columnas, size_t tamElem);
void destruirMatriz(void **mat, int filas);
void mostrarMatriz(void **mat, int filas, int columnas);
int matrizSumaDP(int orden, void **mat);
int matrizSumaDS(int orden, void **mat);
int matrizSumaTriangInfDP(int orden, void **mat);
int matrizSumaTriangSupDP(int orden, void **mat);
int matrizSumaTriangInfDS(int orden, void **mat);
int matrizSumaTriangSupDS(int orden, void **mat);
int matrizSumaTriangIzq(int orden, void **mat);
int matrizSumaTriangDer(int orden, void **mat);
int matrizSumaTriangSup(int orden, void **mat);
int matrizSumaTriangInf(int orden, void **mat);

#endif // MATRIZ_H_INCLUDED
