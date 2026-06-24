#ifndef VECTOR_H_INCLUDED
#define VECTOR_H_INCLUDED

#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../CodRet/CodRet.h"

#define CAP_INI 10
#define FACTOR_INCR 1.5
#define FACTOR_DECR 0.5
#define FACTOR_OCUP 0.25

typedef enum
{
    burbujeo,
    seleccion,
    seleccion2,
    insercion,
    quicksort
} MetodoOrdenamiento;

typedef struct
{
    void *vec;
    size_t tamElem;
    size_t ce;
    size_t cap;
} Vector;

typedef int (*Cmp)(const void *a, const void *b);
typedef void (*Print)(const void *a);

bool vectorCrear(Vector *v, size_t tamElem); // malloc
int vectorCrearDeArchivo(Vector *v, size_t tamElem, const char *nomArch);
bool vectorGrabar(Vector *v, const char *nomArch);
size_t vectorCE(const Vector *v);
int vectorOrdInsertar(Vector *v, const void *dato, Cmp cmp); // realloc
int vectorOrdInsertarDup(Vector *v, const void *dato, Cmp cmp);
int vectorInsertarEnPos(Vector *v, const void *dato, int pos); // realloc
int vectorInsertarAlFinal(Vector *v, const void *dato);        // realloc
int vectorOrdBuscar(const Vector *v, void *dato, Cmp cmp);
int vectorBuscar(const Vector *v, void *dato, Cmp cmp);
bool vectorOrdEliminar(Vector *v, void *dato, Cmp cmp); // realloc
bool vectorEliminar(Vector *v, void *dato, Cmp cmp);    // realloc
bool vectorEliminarDePos(Vector *v, int pos);           // realloc
void vectorOrdenar(Vector *v, MetodoOrdenamiento metodo, Cmp cmp);
void vectorVaciar(Vector *v); // realloc
void vectorMostrar(const Vector *v, Print print);
void vectorDestruir(Vector *v); // free

#endif // VECTOR_H_INCLUDED
