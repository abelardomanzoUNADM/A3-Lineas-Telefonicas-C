#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

/* ===================== ESTRUCTURA ===================== */

struct Linea {
    int id;
    char curp[19];        /* 18 caracteres + '\0' */
    char nombre[60];
    char telefono[11];    /* 10 dígitos + '\0' */
    char operadora[20];
};

/* ===================== PROTOTIPOS ===================== */

void limpiarBuffer(void);
void leerLinea(char *dest, int tam);

int validarCURP(const char curp[]);
int validarTelefono(const char tel[]);

void registrarLinea(struct Linea lineas[], int *contador, int *nextID);
void buscarLinea(const struct Linea lineas[], int contador);
void eliminarLinea(struct Linea lineas[], int *contador);

/* ===================== MAIN ===================== */

int main(void) {

    struct Linea lineas[MAX];
    int contador = 0;
    int nextID = 1;
    int opcion;

    /* Datos del estudiante */
    printf("Nombre completo: Abelardo Manzo Cosio\n");
    printf("Matricula: ES261117558\n");
    printf("Grupo: DS-DFPR-2601-B1-014\n");
    printf("Figura academica: Amadeo Coporo Quintana\n");
    printf("Fecha de entrega: 03 de marzo del 2026\n\n");

    do {
        printf("\n===== MENU =====\n");
        printf("1. Lineas registradas\n");
        printf("2. Buscar linea\n");
        printf("3. Eliminar linea\n");
        printf("4. Salir\n");
        printf("Selecciona una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            limpiarBuffer();
            printf("OPCION INVALIDA\n");
            continue;
        }

        limpiarBuffer();

        switch (opcion) {
            case 1:
                registrarLinea(lineas, &contador, &nextID);
                break;

            case 2:
                buscarLinea(lineas, contador);
                break;

            case 3:
                eliminarLinea(lineas, &contador);
                break;

            case 4:
                printf("Saliendo del sistema...\n");
                break;

            default:
                printf("OPCION INVALIDA\n");
        }

    } while (opcion != 4);

    return 0;
}

/* ===================== FUNCIONES AUXILIARES ===================== */

void limpiarBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void leerLinea(char *dest, int tam) {
    if (fgets(dest, tam, stdin) != NULL) {
        dest[strcspn(dest, "\n")] = '\0';
    }
}

int validarCURP(const char curp[]) {
    return (strlen(curp) == 18);
}

int validarTelefono(const char tel[]) {
    int i;

    if (strlen(tel) != 10)
        return 0;

    for (i = 0; i < 10; i++) {
        if (!isdigit((unsigned char)tel[i]))
            return 0;
    }

    return 1;
}

/* ===================== MODULOS ===================== */

void registrarLinea(struct Linea lineas[], int *contador, int *nextID) {

    struct Linea nueva;

    if (*contador >= MAX) {
        printf("Capacidad maxima alcanzada (100 lineas).\n");
        return;
    }

    printf("\n--- REGISTRO DE LINEA ---\n");

    nueva.id = *nextID;

    /* CURP */
    do {
        printf("CURP (18 caracteres, sin espacios): ");
        scanf("%18s", nueva.curp);
        limpiarBuffer();

        if (!validarCURP(nueva.curp)) {
            printf("Error: el CURP debe tener exactamente 18 caracteres.\n");
        }

    } while (!validarCURP(nueva.curp));

    /* Nombre completo */
    printf("Nombre completo: ");
    leerLinea(nueva.nombre, sizeof(nueva.nombre));

    /* Telefono */
    do {
        printf("Numero telefonico (10 digitos): ");
        scanf("%10s", nueva.telefono);
        limpiarBuffer();

        if (!validarTelefono(nueva.telefono)) {
            printf("Error: el telefono debe tener exactamente 10 digitos numericos.\n");
        }

    } while (!validarTelefono(nueva.telefono));

    /* Operadora */
    printf("Operadora (Telcel/AT&T/Movistar/etc): ");
    scanf("%19s", nueva.operadora);
    limpiarBuffer();

    /* Guardar registro */
    lineas[*contador] = nueva;
    (*contador)++;
    (*nextID)++;

    printf("Registro exitoso. ID asignado: %d\n", nueva.id);
}

void buscarLinea(const struct Linea lineas[], int contador) {

    int tipo, i;
    int idBuscado;
    char curpBuscada[19];

    if (contador == 0) {
        printf("No hay lineas registradas.\n");
        return;
    }

    printf("\n--- BUSCAR LINEA ---\n");
    printf("Buscar por: 1) ID  2) CURP : ");

    if (scanf("%d", &tipo) != 1) {
        limpiarBuffer();
        printf("OPCION INVALIDA\n");
        return;
    }

    limpiarBuffer();

    if (tipo == 1) {

        printf("Ingresa ID: ");
        scanf("%d", &idBuscado);
        limpiarBuffer();

        for (i = 0; i < contador; i++) {
            if (lineas[i].id == idBuscado) {
                printf("\nENCONTRADO:\n");
                printf("ID: %d\n", lineas[i].id);
                printf("CURP: %s\n", lineas[i].curp);
                printf("Nombre: %s\n", lineas[i].nombre);
                printf("Telefono: %s\n", lineas[i].telefono);
                printf("Operadora: %s\n", lineas[i].operadora);
                return;
            }
        }

        printf("No se encontro una linea con ese ID.\n");

    } else if (tipo == 2) {

        printf("Ingresa CURP: ");
        scanf("%18s", curpBuscada);
        limpiarBuffer();

        for (i = 0; i < contador; i++) {
            if (strcmp(lineas[i].curp, curpBuscada) == 0) {
                printf("\nENCONTRADO:\n");
                printf("ID: %d\n", lineas[i].id);
                printf("CURP: %s\n", lineas[i].curp);
                printf("Nombre: %s\n", lineas[i].nombre);
                printf("Telefono: %s\n", lineas[i].telefono);
                printf("Operadora: %s\n", lineas[i].operadora);
                return;
            }
        }

        printf("No se encontro una linea con ese CURP.\n");

    } else {
        printf("OPCION INVALIDA\n");
    }
}

void eliminarLinea(struct Linea lineas[], int *contador) {

    char curpEliminar[19];
    int i, j;

    if (*contador == 0) {
        printf("No hay lineas registradas.\n");
        return;
    }

    printf("\n--- ELIMINAR LINEA ---\n");
    printf("Ingresa CURP a eliminar: ");
    scanf("%18s", curpEliminar);
    limpiarBuffer();

    for (i = 0; i < *contador; i++) {

        if (strcmp(lineas[i].curp, curpEliminar) == 0) {

            for (j = i; j < (*contador) - 1; j++) {
                lineas[j] = lineas[j + 1];
            }

            (*contador)--;

            printf("Registro eliminado correctamente.\n");
            return;
        }
    }

    printf("No se encontro una linea con ese CURP.\n");
}