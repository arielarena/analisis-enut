#ifndef FUNCIONES_H_INCLUDED
#define FUNCIONES_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../CodRet/CodRet.h"

typedef struct
{
    int id;
    int whog;
    int wper;
    int region;
    int sexo_sel;
    int edad_sel;
    int tp_grangrupo_oya;
    int tp_grangrupo_tt;
    int tp_grangrupo_tnr;
    int tp_grangrupo_personales;
    int tcs_grangrupo_trabajototal;
    int tcs_grangrupo_oya;
    int tcs_grangrupo_tnr;
    int tcs_grangrupo_personales;
    int tipo_hogar_dctotal;
    int tipo_hogar_dcporedad;
    int cuidado_solo_hogar;
} Registro;

int buscarIndicesColumnas(char *linea, const char **nombres, int cant, int *outIndices);
int parsearLineaARegistro(char *linea, Registro *reg, Registro *pos);
int posicionesRegion(char *linea, Registro *pos);
int parseoLineaRegion(char *linea, void *estructura, Registro *pos);
int posicionesRangoEtario(char *linea, Registro *pos);
int parseoLineaRangoEtario(char *linea, void *estructura, Registro *pos);
int posicionesHogares(char *linea, Registro *pos);
int parseoLineaHogares(char *linea, void *estructura, Registro *pos);
int posicionesDemandantes(char *linea, Registro *pos);
int parseoLineaDemandantes(char *linea, void *estructura, Registro *pos);
int posicionesCuidadoHogar(char *linea, Registro *pos);
int parseoLineaCuidadoHogar(char *linea, void *estructura, Registro *pos);
int posicionesPoblacionTrabajoSexo(char *linea, Registro *pos);
int parseoLineaPoblacionTrabajoSexo(char *linea, void *estructura, Registro *pos);
int posicionesPoblacionTrabajoEdad(char *linea, Registro *pos);
int parseoLineaPoblacionTrabajoEdad(char *linea, void *estructura, Registro *pos);
int posicionesTransformacionTrabajo(char *linea, Registro *pos);
int parseoLineaTransformacionTrabajo(char *linea, void *estructura, Registro *pos);
int clasificarSexo(const void *estructura);
int clasificarEdad(const void *estructura);
int caracterADigito(char *car);

#endif // FUNCIONES_H_INCLUDED
