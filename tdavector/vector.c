#include "vector.h"

static bool ampliarVector(Vector *v); // funcion interna
static void reducirVector(Vector *v); // funcion interna
static void ordenarVectorBurbujeo(Vector *v, Cmp cmp);
static void ordenarVectorSeleccion(Vector *v, Cmp cmp);
static void ordenarVectorSeleccion2(Vector *v, Cmp cmp);
static void ordenarVectorInsercion(Vector *v, Cmp cmp);
static void intercambiar(void *a, void *b, void *temp, size_t tamElem);

bool vectorCrear(Vector *v, size_t tamElem)
{
    v->ce = 0;
    v->cap = 0;
    v->tamElem = 0;
    v->vec = malloc(tamElem * CAP_INI);
    if (v->vec == NULL)
    {
        v->cap = 0;
        return false;
    }
    v->cap = CAP_INI;
    v->tamElem = tamElem;
    return true;
}

int vectorCrearDeArchivo(Vector *v, size_t tamElem, const char *nomArch)
{
    v->ce = 0;
    v->cap = 0;
    v->tamElem = 0;
    v->vec = NULL;
    FILE *arch = fopen(nomArch, "rb");

    if (!arch)
        return ERR_ARCH;

    fseek(arch, 0, SEEK_END);
    size_t tamArch = ftell(arch);

    v->vec = malloc(tamArch);
    if (!v->vec)
    {
        fclose(arch);
        return SIN_MEM;
    }

    v->ce = tamArch / tamElem;
    v->cap = v->ce;
    v->tamElem = tamElem;

    rewind(arch);
    fread(v->vec, tamElem, v->ce, arch);

    fclose(arch);
    return TODO_OK;
}

bool vectorGrabar(Vector *v, const char *nomArch)
{
    FILE *arch = fopen(nomArch, "wb");
    if (!arch)
        return false;

    fwrite(v->vec, v->tamElem, v->ce, arch);

    fclose(arch);
    return true;
}

size_t vectorCE(const Vector *v)
{
    return v->ce;
}

int vectorOrdInsertar(Vector *v, const void *dato, Cmp cmp)
{
    const void *ult = v->vec + (v->ce - 1) * v->tamElem;
    const void *i = v->vec;

    while (i <= ult && cmp(dato, i) > 0)
        i += v->tamElem;

    if (i <= ult && cmp(dato, i) == 0)
        return DUPLICADO;

    return vectorInsertarEnPos(v, dato, (i - v->vec) / v->tamElem);
}

int vectorOrdInsertarDup(Vector *v, const void *dato, Cmp cmp)
{
    const void *ult = v->vec + (v->ce - 1) * v->tamElem;
    const void *i = v->vec;

    while (i <= ult && cmp(dato, i) > 0)
        i += v->tamElem;

    return vectorInsertarEnPos(v, dato, (i - v->vec) / v->tamElem);
}

int vectorInsertarEnPos(Vector *v, const void *dato, int pos)
{
    if (v->ce == v->cap)
    {
        if (!ampliarVector(v))
            return SIN_MEM;
    }

    void *ult = v->vec + (v->ce - 1) * v->tamElem;
    void *posDir = v->vec + (pos * v->tamElem);

    memmove(posDir + v->tamElem, posDir, ult - posDir + v->tamElem);

    memcpy(posDir, dato, v->tamElem);
    v->ce++;

    return TODO_OK;
}

int vectorInsertarAlFinal(Vector *v, const void *dato)
{
    if (v->ce == v->cap)
    {
        if (!ampliarVector(v))
            return SIN_MEM;
    }

    void *posUlt = v->vec + (v->ce * v->tamElem);
    memcpy(posUlt, dato, v->tamElem);
    v->ce++;

    return TODO_OK;
}

int vectorOrdBuscar(const Vector *v, void *dato, Cmp cmp)
{
    const void *li = v->vec;
    const void *ls = v->vec + (v->ce - 1) * v->tamElem;
    const void *m = NULL;
    int comp;
    bool encontrado = false;

    while (!encontrado && li <= ls)
    {
        m = li + ((ls - li) / v->tamElem / 2) * v->tamElem;

        comp = cmp(dato, m);
        if (comp == 0)
        {
            encontrado = true;
            memcpy(dato, m, v->tamElem);
        }

        if (comp < 0)
            ls = m - v->tamElem;

        if (comp > 0)
            li = m + v->tamElem;
    }

    if (!encontrado)
        return NO_ENCONTRADO;

    return (m - v->vec) / v->tamElem;
}

int vectorBuscar(const Vector *v, void *dato, Cmp cmp)
{
    const void *ult = v->vec + (v->ce - 1) * v->tamElem;

    for (const void *posActual = v->vec; posActual <= ult; posActual += v->tamElem)
        if (cmp(dato, posActual) == 0)
            return posActual - v->vec;
    return NO_ENCONTRADO;
}

bool vectorOrdEliminar(Vector *v, void *dato, Cmp cmp)
{
    int pos = vectorOrdBuscar(v, dato, cmp);
    if (pos == NO_ENCONTRADO)
        return false;

    vectorEliminarDePos(v, pos);
    return true;
}

bool vectorEliminar(Vector *v, void *dato, Cmp cmp)
{
    int pos = vectorBuscar(v, dato, cmp);
    if (pos == NO_ENCONTRADO)
        return false;

    vectorEliminarDePos(v, pos);
    return true;
}

bool vectorEliminarDePos(Vector *v, int pos)
{
    if (pos < 0 || pos >= v->ce)
        return false;

    void *ult = v->vec + (v->ce - 1) * v->tamElem;
    void *posDir = v->vec + pos * v->tamElem;

    memmove(posDir, posDir + v->tamElem, ult - posDir + v->tamElem);

    v->ce--;

    if ((float)v->ce / v->cap <= FACTOR_OCUP)
    {
        reducirVector(v);
    }

    return true;
}

void vectorOrdenar(Vector *v, MetodoOrdenamiento metodo, Cmp cmp)
{
    switch (metodo)
    {
    case burbujeo:
        ordenarVectorBurbujeo(v, cmp);
        break;
    case seleccion:
        ordenarVectorSeleccion(v, cmp);
        break;
    case seleccion2:
        ordenarVectorSeleccion2(v, cmp);
        break;
    case insercion:
        ordenarVectorInsercion(v, cmp);
        break;
    case quicksort:
        qsort(v->vec, v->ce, v->tamElem, cmp);
        break;
    }
}

static void ordenarVectorBurbujeo(Vector *v, Cmp cmp)
{
    void *temp = malloc(v->tamElem);
    if (!temp)
        return;
    bool huboIntercambio;
    bool ordenado = false;
    void *limJ;
    for (int i = 1; !ordenado && i < v->ce; i++)
    {
        limJ = v->vec + (v->ce - 2) * v->tamElem;
        huboIntercambio = false;

        for (void *j = v->vec; j <= limJ; j += v->tamElem)
        {
            if (cmp(j, j + v->tamElem) > 0)
            {
                intercambiar(j, j + v->tamElem, temp, v->tamElem);
                huboIntercambio = true;
            }
        }
        limJ -= v->tamElem;
        if (!huboIntercambio)
            ordenado = true;
    }
}

static void ordenarVectorSeleccion(Vector *v, Cmp cmp)
{
    void *ult = v->vec + (v->ce - 1) * v->tamElem;
    void *temp = malloc(v->tamElem);
    if (!temp)
        return;
    void *m;
    for (void *i = v->vec; i < ult; i += v->tamElem)
    {
        m = i;
        for (void *j = i + v->tamElem; j <= ult; j += v->tamElem)
            if (cmp(j, m) < 0)
                m = j;

        intercambiar(i, m, temp, v->tamElem);
    }
    free(temp);
}

static void ordenarVectorSeleccion2(Vector *v, Cmp cmp)
{
    void *temp = malloc(v->tamElem);
    if (!temp)
        return;
    void *ult = v->vec + (v->ce - 1) * v->tamElem;
    void *mMenor;
    void *mMayor;
    for (void *i = v->vec, *j = ult; i < j; i += v->tamElem, j -= v->tamElem)
    {
        mMenor = i;
        mMayor = i;
        for (void *k = i + v->tamElem; k < j; k += v->tamElem)
        {
            if (cmp(k, mMenor) < 0)
                mMenor = k;
            if (cmp(k, mMayor) > 0)
                mMayor = k;
        }
        intercambiar(i, mMenor, temp, v->tamElem);
        intercambiar(j, mMayor, temp, v->tamElem);
    }
    free(temp);
}

static void ordenarVectorInsercion(Vector *v, Cmp cmp)
{
    void *ult = v->vec + (v->ce - 1) * v->tamElem;
    void *elemAIns = malloc(v->tamElem);
    void *j;
    for (void *i = v->vec + v->tamElem; i <= ult; i += v->tamElem)
    {
        memcpy(elemAIns, i, v->tamElem);
        j = i - v->tamElem;
        while (j >= v->vec && cmp(j, elemAIns) > 0)
        {
            memcpy(j + v->tamElem, j, v->tamElem);
            j -= v->tamElem;
        }

        memcpy(j + v->tamElem, elemAIns, v->tamElem);
    }
}

void vectorVaciar(Vector *v)
{
    v->vec = realloc(v->vec, v->tamElem * CAP_INI);
    v->ce = 0;
    v->cap = CAP_INI;
}

void vectorMostrar(const Vector *v, Print print)
{
    const void *ult = v->vec + (v->ce - 1) * v->tamElem;
    for (const void *i = v->vec; i <= ult; i += v->tamElem)
        print(i);
}

void vectorDestruir(Vector *v)
{
    free(v->vec);
    v->vec = NULL;
    v->cap = 0;
    v->ce = 0;
    v->tamElem = 0;
}

static bool ampliarVector(Vector *v) // funcion interna
{
    size_t nuevaCap = v->cap * FACTOR_INCR;
    void *nuevoV = realloc(v->vec, v->tamElem * nuevaCap);
    if (!nuevoV)
        return false;

    printf("Ampliacion de %lld a %lld\n", v->cap, nuevaCap);
    v->vec = nuevoV;
    v->cap = nuevaCap;

    return true;
}

static void reducirVector(Vector *v)
{
    size_t nuevaCap = v->cap * FACTOR_DECR;

    if (nuevaCap < CAP_INI)
        return;

    v->vec = realloc(v->vec, v->tamElem * nuevaCap);

    printf("Reduccion de %lld a %lld\n", v->cap, nuevaCap);

    v->cap = nuevaCap;
}

static void intercambiar(void *a, void *b, void *temp, size_t tamElem)
{
    memcpy(temp, a, tamElem);
    memcpy(a, b, tamElem);
    memcpy(b, temp, tamElem);
}
