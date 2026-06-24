#include "funciones.h"

int buscarIndicesColumnas(char *linea, const char **nombresAEncontrar, int cant, int *salidaIndices)
{
    char *token;
    int indice = 0;
    const char *nombre;
    const char *p;
    const char *q;

    for (int k = 0; k < cant; k++)
        *(salidaIndices + k) = -1;

    token = strtok(linea, " \t\n\r\"");
    while (token != NULL)
    {
        for (int k = 0; k < cant; k++)
        {
            nombre = *(nombresAEncontrar + k);
            p = token;
            q = nombre;
            while (*p != '\0' && *q != '\0' && *p == *q)
            {
                p++;
                q++;
            }
            if (*p == '\0' && *q == '\0')
                *(salidaIndices + k) = indice;
        }

        indice++;
        token = strtok(NULL, " \t\n\r\"");
    }

    return TODO_OK;
}

int parsearLineaARegistro(char *linea, Registro *reg, Registro *pos)
{
    char *token;
    int indice = 0;

    memset(reg, 0, sizeof(Registro));

    token = strtok(linea, " \t\n\r\"");

    while (token != NULL)
    {
        if (indice == pos->id)
            reg->id = ((strcmp(token, "NA") == 0) ? -1 : caracterADigito(token));
        else if (indice == pos->whog)
            reg->whog = ((strcmp(token, "NA") == 0) ? -1 : caracterADigito(token));
        else if (indice == pos->wper)
            reg->wper = ((strcmp(token, "NA") == 0) ? -1 : caracterADigito(token));
        else if (indice == pos->region)
            reg->region = ((strcmp(token, "NA") == 0) ? -1 : caracterADigito(token));
        else if (indice == pos->sexo_sel)
            reg->sexo_sel = ((strcmp(token, "NA") == 0) ? -1 : caracterADigito(token));
        else if (indice == pos->edad_sel)
            reg->edad_sel = ((strcmp(token, "NA") == 0) ? -1 : caracterADigito(token));
        else if (indice == pos->tp_grangrupo_oya)
            reg->tp_grangrupo_oya = ((strcmp(token, "NA") == 0) ? -1 : caracterADigito(token));
        else if (indice == pos->tp_grangrupo_tt)
            reg->tp_grangrupo_tt = ((strcmp(token, "NA") == 0) ? -1 : caracterADigito(token));
        else if (indice == pos->tp_grangrupo_tnr)
            reg->tp_grangrupo_tnr = ((strcmp(token, "NA") == 0) ? -1 : caracterADigito(token));
        else if (indice == pos->tp_grangrupo_personales)
            reg->tp_grangrupo_personales = ((strcmp(token, "NA") == 0) ? -1 : caracterADigito(token));
        else if (indice == pos->tcs_grangrupo_trabajototal)
            reg->tcs_grangrupo_trabajototal = ((strcmp(token, "NA") == 0) ? -1 : caracterADigito(token));
        else if (indice == pos->tcs_grangrupo_oya)
            reg->tcs_grangrupo_oya = ((strcmp(token, "NA") == 0) ? -1 : caracterADigito(token));
        else if (indice == pos->tcs_grangrupo_tnr)
            reg->tcs_grangrupo_tnr = ((strcmp(token, "NA") == 0) ? -1 : caracterADigito(token));
        else if (indice == pos->tcs_grangrupo_personales)
            reg->tcs_grangrupo_personales = ((strcmp(token, "NA") == 0) ? -1 : caracterADigito(token));
        else if (indice == pos->tipo_hogar_dctotal)
            reg->tipo_hogar_dctotal = ((strcmp(token, "NA") == 0) ? -1 : caracterADigito(token));
        else if (indice == pos->tipo_hogar_dcporedad)
            reg->tipo_hogar_dcporedad = ((strcmp(token, "NA") == 0) ? -1 : caracterADigito(token));
        else if (indice == pos->cuidado_solo_hogar)
            reg->cuidado_solo_hogar = ((strcmp(token, "NA") == 0) ? -1 : caracterADigito(token));

        indice++;
        token = strtok(NULL, " \t\n\r\"");
    }

    return TODO_OK;
}

// Genericas

int posicionesRegion(char *linea, Registro *pos)
{
    const char *nombres[] = {"ID", "WHOG", "WPER", "REGION", "SEXO_SEL", "EDAD_SEL"};
    int indices[6];

    for (int i = 0; i < 6; i++)
        *(indices + i) = -1;

    if (buscarIndicesColumnas(linea, nombres, 6, indices) != TODO_OK)
        return ERR_POS;

    pos->id = *indices;
    pos->whog = *(indices + 1);
    pos->wper = *(indices + 2);
    pos->region = *(indices + 3);
    pos->sexo_sel = *(indices + 4);
    pos->edad_sel = *(indices + 5);

    if (pos->id == -1 || pos->whog == -1 || pos->wper == -1 || pos->region == -1 || pos->sexo_sel == -1 || pos->edad_sel == -1)
        return ERR_POS;

    return TODO_OK;
}

int parseoLineaRegion(char *linea, void *estructura, Registro *pos)
{
    return parsearLineaARegistro(linea, (Registro *)estructura, pos);
}

int posicionesRangoEtario(char *linea, Registro *pos)
{
    const char *nombres[] = {"ID", "WHOG", "WPER", "REGION", "SEXO_SEL", "EDAD_SEL", "TP_GRANGRUPO_OCUPACIONYAUTOCONSUMO", "TP_GRANGRUPO_TRABAJOTOTAL", "TP_GRANGRUPO_TNR"};
    int indices[9];

    for (int i = 0; i < 9; i++)
        *(indices + i) = -1;

    if (buscarIndicesColumnas(linea, nombres, 9, indices) != TODO_OK)
        return ERR_POS;

    pos->id = *indices;
    pos->whog = *(indices + 1);
    pos->wper = *(indices + 2);
    pos->region = *(indices + 3);
    pos->sexo_sel = *(indices + 4);
    pos->edad_sel = *(indices + 5);
    pos->tp_grangrupo_oya = *(indices + 6);
    pos->tp_grangrupo_tt = *(indices + 7);
    pos->tp_grangrupo_tnr = *(indices + 8);

    if (pos->id == -1 || pos->whog == -1 || pos->wper == -1 || pos->region == -1 || pos->sexo_sel == -1 || pos->edad_sel == -1 || pos->tp_grangrupo_oya == -1 || pos->tp_grangrupo_tt == -1 || pos->tp_grangrupo_tnr == -1)
        return ERR_POS;

    return TODO_OK;
}

int parseoLineaRangoEtario(char *linea, void *estructura, Registro *pos)
{
    return parsearLineaARegistro(linea, (Registro *)estructura, pos);
}

int posicionesHogares(char *linea, Registro *pos)
{
    const char *nombres[] = {"WHOG", "REGION", "TIPO_HOGAR_DCPOREDAD"};
    int indices[3];

    for (int i = 0; i < 3; i++)
        *(indices + i) = -1;

    if (buscarIndicesColumnas(linea, nombres, 3, indices) != TODO_OK)
        return ERR_POS;

    pos->whog = *indices;
    pos->region = *(indices + 1);
    pos->tipo_hogar_dcporedad = *(indices + 2);

    if (pos->whog == -1 || pos->region == -1 || pos->tipo_hogar_dcporedad == -1)
        return ERR_POS;

    return TODO_OK;
}

int parseoLineaHogares(char *linea, void *estructura, Registro *pos)
{
    return parsearLineaARegistro(linea, (Registro *)estructura, pos);
}

int posicionesDemandantes(char *linea, Registro *pos)
{
    const char *nombres[] = {"ID", "WHOG", "WPER", "REGION", "SEXO_SEL", "EDAD_SEL", "TIPO_HOGAR_DCTOTAL", "TIPO_HOGAR_DCPOREDAD"};
    int indices[8];

    for (int i = 0; i < 8; i++)
        *(indices + i) = -1;

    if (buscarIndicesColumnas(linea, nombres, 8, indices) != TODO_OK)
        return ERR_POS;

    pos->id = *indices;
    pos->whog = *(indices + 1);
    pos->wper = *(indices + 2);
    pos->region = *(indices + 3);
    pos->sexo_sel = *(indices + 4);
    pos->edad_sel = *(indices + 5);
    pos->tipo_hogar_dctotal = *(indices + 6);
    pos->tipo_hogar_dcporedad = *(indices + 7);

    if (pos->id == -1 || pos->whog == -1 || pos->wper == -1 || pos->region == -1 || pos->sexo_sel == -1 || pos->edad_sel == -1 || pos->tipo_hogar_dctotal == -1 || pos->tipo_hogar_dcporedad == -1)
        return ERR_POS;

    return TODO_OK;
}

int parseoLineaDemandantes(char *linea, void *estructura, Registro *pos)
{
    return parsearLineaARegistro(linea, (Registro *)estructura, pos);
}

int posicionesCuidadoHogar(char *linea, Registro *pos)
{
    const char *nombres[] = {"ID", "WHOG", "REGION", "TIPO_HOGAR_DCTOTAL", "CUIDADO_SOLO_HOGAR"};
    int indices[5];

    for (int i = 0; i < 5; i++)
        *(indices + i) = -1;

    if (buscarIndicesColumnas(linea, nombres, 5, indices) != TODO_OK)
        return ERR_POS;

    pos->id = *indices;
    pos->whog = *(indices + 1);
    pos->region = *(indices + 2);
    pos->tipo_hogar_dctotal = *(indices + 3);
    pos->cuidado_solo_hogar = *(indices + 4);

    if (pos->id == -1 || pos->whog == -1 || pos->region == -1 || pos->tipo_hogar_dctotal == -1 || pos->cuidado_solo_hogar == -1)
        return ERR_POS;

    return TODO_OK;
}

int parseoLineaCuidadoHogar(char *linea, void *estructura, Registro *pos)
{
    return parsearLineaARegistro(linea, (Registro *)estructura, pos);
}

int posicionesPoblacionTrabajoSexo(char *linea, Registro *pos)
{
    const char *nombres[] = {"ID", "WPER", "REGION", "SEXO_SEL", "TP_GRANGRUPO_OCUPACIONYAUTOCONSUMO", "TP_GRANGRUPO_TRABAJOTOTAL", "TP_GRANGRUPO_TNR"};
    int indices[7];

    for (int i = 0; i < 7; i++)
        *(indices + i) = -1;

    if (buscarIndicesColumnas(linea, nombres, 7, indices) != TODO_OK)
        return ERR_POS;

    pos->id = *indices;
    pos->wper = *(indices + 1);
    pos->region = *(indices + 2);
    pos->sexo_sel = *(indices + 3);
    pos->tp_grangrupo_oya = *(indices + 4);
    pos->tp_grangrupo_tt = *(indices + 5);
    pos->tp_grangrupo_tnr = *(indices + 6);

    if (pos->id == -1 || pos->wper == -1 || pos->region == -1 || pos->sexo_sel == -1 || pos->tp_grangrupo_oya == -1 || pos->tp_grangrupo_tt == -1 || pos->tp_grangrupo_tnr == -1)
        return ERR_POS;

    return TODO_OK;
}

int parseoLineaPoblacionTrabajoSexo(char *linea, void *estructura, Registro *pos)
{
    return parsearLineaARegistro(linea, (Registro *)estructura, pos);
}

int posicionesPoblacionTrabajoEdad(char *linea, Registro *pos)
{
    const char *nombres[] = {"ID", "WPER", "REGION", "SEXO_SEL", "EDAD_SEL", "TP_GRANGRUPO_OCUPACIONYAUTOCONSUMO", "TP_GRANGRUPO_TRABAJOTOTAL", "TP_GRANGRUPO_TNR"};
    int indices[8];

    for (int i = 0; i < 8; i++)
        *(indices + i) = -1;

    if (buscarIndicesColumnas(linea, nombres, 8, indices) != TODO_OK)
        return ERR_POS;

    pos->id = *indices;
    pos->wper = *(indices + 1);
    pos->region = *(indices + 2);
    pos->sexo_sel = *(indices + 3);
    pos->edad_sel = *(indices + 4);
    pos->tp_grangrupo_oya = *(indices + 5);
    pos->tp_grangrupo_tt = *(indices + 6);
    pos->tp_grangrupo_tnr = *(indices + 7);

    if (pos->id == -1 || pos->wper == -1 || pos->region == -1 || pos->sexo_sel == -1 || pos->edad_sel == -1 || pos->tp_grangrupo_oya == -1 || pos->tp_grangrupo_tt == -1 || pos->tp_grangrupo_tnr == -1)
        return ERR_POS;

    return TODO_OK;
}

int parseoLineaPoblacionTrabajoEdad(char *linea, void *estructura, Registro *pos)
{

    return parsearLineaARegistro(linea, (Registro *)estructura, pos);
}

int posicionesTransformacionTrabajo(char *linea, Registro *pos)
{
    const char *nombres[] = {"ID", "WHOG", "WPER", "REGION", "SEXO_SEL", "EDAD_SEL", "TCS_GRANGRUPO_TRABAJOTOTAL", "TCS_GRANGRUPO_OCUPACIONYAUTOCONSUMO", "TCS_GRANGRUPO_TNR", "TCS_GRANGRUPO_PERSONALES", "TP_GRANGRUPO_TRABAJOTOTAL", "TP_GRANGRUPO_OCUPACIONYAUTOCONSUMO", "TP_GRANGRUPO_TNR", "TP_GRANGRUPO_PERSONALES"};
    int indices[14];

    for (int i = 0; i < 14; i++)
        *(indices + i) = -1;

    if (buscarIndicesColumnas(linea, nombres, 14, indices) != TODO_OK)
        return ERR_POS;

    pos->id = *indices;
    pos->whog = *(indices + 1);
    pos->wper = *(indices + 2);
    pos->region = *(indices + 3);
    pos->sexo_sel = *(indices + 4);
    pos->edad_sel = *(indices + 5);
    pos->tcs_grangrupo_trabajototal = *(indices + 6);
    pos->tcs_grangrupo_oya = *(indices + 7);
    pos->tcs_grangrupo_tnr = *(indices + 8);
    pos->tcs_grangrupo_personales = *(indices + 9);
    pos->tp_grangrupo_tt = *(indices + 10);
    pos->tp_grangrupo_oya = *(indices + 11);
    pos->tp_grangrupo_tnr = *(indices + 12);
    pos->tp_grangrupo_personales = *(indices + 13);

    if (pos->id == -1 || pos->whog == -1 || pos->wper == -1 || pos->region == -1 || pos->sexo_sel == -1 || pos->edad_sel == -1 || pos->tcs_grangrupo_trabajototal == -1 || pos->tcs_grangrupo_oya == -1 || pos->tcs_grangrupo_tnr == -1 || pos->tcs_grangrupo_personales == -1 || pos->tp_grangrupo_tt == -1 || pos->tp_grangrupo_oya == -1 || pos->tp_grangrupo_tnr == -1 || pos->tp_grangrupo_personales == -1)
        return ERR_POS;

    return TODO_OK;
}

int parseoLineaTransformacionTrabajo(char *linea, void *estructura, Registro *pos)
{
    return parsearLineaARegistro(linea, (Registro *)estructura, pos);
}

int clasificarSexo(const void *estructura)
{
    Registro *reg = (Registro *)estructura;
    if (reg->sexo_sel == 1)
        return 0;
    if (reg->sexo_sel == 2)
        return 1;
    return -1;
}

int clasificarEdad(const void *estructura)
{
    Registro *reg = (Registro *)estructura;
    if (reg->edad_sel >= 14 && reg->edad_sel <= 29)
        return 0;
    if (reg->edad_sel >= 30 && reg->edad_sel <= 64)
        return 1;
    if (reg->edad_sel >= 65)
        return 2;
    return -1;
}

int caracterADigito(char *car)
{
    int digito = 0;

    while (*car != '\0')
    {
        digito *= 10;
        digito += *car - '0';
        car++;
    }

    return digito;
}
