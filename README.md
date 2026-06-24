# Proyecto Análisis de Datos ENUT 2021

## Descripción

Proyecto académico para la cátedra de Tópicos de Programación, 2026 - 1er Cuatrimestre.

## Archivo Principal

El archivo de entrada del programa es:

- **Ubicación:** `Enut/main.c`

El proyecto está configurado para abrirse en Code::Blocks mediante:

- **Ubicación:** `Enut/Enut.cbp`

## Estructura del Proyecto

```
.
├── CodRet/
├── Enut/
│   ├── Enut.cbp
│   ├── main.c
│   └── enut2021_base.csv
├── funcionesGenericas/
├── matrices/
└── tdavector/
```

## Compilación y Ejecución

Si se desea utilizar Code::Blocks, se debe abrir `Enut/Enut.cbp` y ejecutar el target `Debug`.

Si se desea compilar desde consola, se debe hacer desde la carpeta `Enut`:

```bash
cd Enut
gcc main.c -o programa
./programa
```

## Requisitos

- Compilador GCC o compatible
- C Standard Library

## Autor

Ariel Ignacio Arena
