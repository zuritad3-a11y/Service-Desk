#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- CÓDIGOS DE COLOR ANSI ---
#define COLOR_RESET   "\x1b[0m"
#define COLOR_VERDE   "\x1b[32m"
#define COLOR_ROJO    "\x1b[31m"
#define COLOR_AZUL    "\x1b[34m"
#define COLOR_AMARILLO "\x1b[33m"
#define COLOR_CYAN    "\x1b[36m"

// --- ESTRUCTURAS ---
typedef struct Solicitud {
    int codigo;
    char usuario[50];
    char tipo[30];
    char descripcion[100];
    char fecha[15];
    char estado[20]; 
    char tecnico[50];
    struct Solicitud *siguiente;
    struct Solicitud *anterior;
} Solicitud;

// --- PROTOTIPOS DE FUNCIONES ---
void limpiarPantalla();
void limpiarBuffer();
void pausarPantalla();
void registrarSolicitud(Solicitud **cabeza);
void asignarTecnico(Solicitud *cabeza);
void actualizarEstado(Solicitud *cabeza);
void buscarPorUsuario(Solicitud *cabeza);
void mostrarPendientes(Solicitud *cabeza);
void mostrarAtendidas(Solicitud *cabeza);
void guardarArchivo(Solicitud *cabeza);
void cargarArchivo(Solicitud **cabeza);
void liberarMemoria(Solicitud **cabeza);

// --- FUNCIÓN PRINCIPAL ---
int main() {
    Solicitud *lista = NULL;
    int opcion;
    
    cargarArchivo(&lista); 

    do {
        limpiarPantalla();
        printf(COLOR_CYAN "========================================\n");
        printf("      SISTEMA SERVICE DESK (ITIL)\n");
        printf("========================================\n" COLOR_RESET);
        printf(COLOR_VERDE "1." COLOR_RESET " Registrar solicitud\n");
        printf(COLOR_VERDE "2." COLOR_RESET " Asignar técnico\n");
        printf(COLOR_VERDE "3." COLOR_RESET " Actualizar estado\n");
        printf(COLOR_VERDE "4." COLOR_RESET " Buscar solicitud por usuario\n");
        printf(COLOR_VERDE "5." COLOR_RESET " Mostrar solicitudes pendientes\n");
        printf(COLOR_VERDE "6." COLOR_RESET " Mostrar solicitudes atendidas\n");
        printf(COLOR_ROJO "7." COLOR_RESET " Salir del sistema\n");
        printf(COLOR_CYAN "========================================\n" COLOR_RESET);
        printf("Seleccione una opción: ");
        
        // CORRECCIÓN: Se lee la opción y SIEMPRE se limpia el buffer a continuación
        if (scanf("%d", &opcion) != 1) {
            opcion = 0; // Si el usuario ingresa una letra, forzamos un valor inválido
        }
        limpiarBuffer(); // Esto evita que el salto de línea rompa las opciones 5 y 6

        switch(opcion) {
            case 1: 
                registrarSolicitud(&lista); 
                pausarPantalla(); 
                break;
            case 2: 
                asignarTecnico(lista); 
                pausarPantalla(); 
                break;
            case 3: 
                actualizarEstado(lista); 
                pausarPantalla(); 
                break;
            case 4: 
                buscarPorUsuario(lista); 
                pausarPantalla(); 
                break;
            case 5: 
                mostrarPendientes(lista); 
                pausarPantalla(); 
                break;
            case 6: 
                mostrarAtendidas(lista); 
                pausarPantalla(); 
                break;
            case 7: 
                printf(COLOR_AMARILLO "\nGuardando datos en 'solicitudes.txt'...\n" COLOR_RESET);
                guardarArchivo(lista); 
                liberarMemoria(&lista);
                printf(COLOR_VERDE "Datos guardados. Cerrando sistema.\n" COLOR_RESET);
                break;
            default: 
                printf(COLOR_ROJO "\nOpción inválida. Intente de nuevo.\n" COLOR_RESET);
                pausarPantalla();
        }
    } while(opcion != 7);

    limpiarPantalla();
    return 0;
}

// --- IMPLEMENTACIÓN DE FUNCIONES ---

void limpiarPantalla() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pausarPantalla() {
    printf(COLOR_CYAN "\nPresione ENTER para continuar..." COLOR_RESET);
    limpiarBuffer();
}

void registrarSolicitud(Solicitud **cabeza) {
    Solicitud *nueva = (Solicitud *)malloc(sizeof(Solicitud));
    if (nueva == NULL) {
        printf(COLOR_ROJO "Error: No se pudo asignar memoria.\n" COLOR_RESET);
        return;
    }

    printf(COLOR_AZUL "\n--- REGISTRAR SOLICITUD ---\n" COLOR_RESET);
    printf("Ingrese Código (Numérico): ");
    while (scanf("%d", &nueva->codigo) != 1) {
        printf(COLOR_ROJO "Error: Ingrese un número válido.\n" COLOR_RESET);
        limpiarBuffer();
        printf("Ingrese Código (Numérico): ");
    }
    limpiarBuffer();

    printf("Usuario: ");
    fgets(nueva->usuario, 50, stdin);
    nueva->usuario[strcspn(nueva->usuario, "\n")] = 0;

    printf("Tipo de Solicitud (ej. Hardware, Software): ");
    fgets(nueva->tipo, 30, stdin);
    nueva->tipo[strcspn(nueva->tipo, "\n")] = 0;

    printf("Descripción: ");
    fgets(nueva->descripcion, 100, stdin);
    nueva->descripcion[strcspn(nueva->descripcion, "\n")] = 0;

    printf("Fecha (DD/MM/AAAA): ");
    fgets(nueva->fecha, 15, stdin);
    nueva->fecha[strcspn(nueva->fecha, "\n")] = 0;

    strcpy(nueva->estado, "Pendiente");
    strcpy(nueva->tecnico, "Sin asignar");

    nueva->siguiente = NULL;
    nueva->anterior = NULL;

    // Inserción en la lista doblemente enlazada
    if (*cabeza == NULL) {
        *cabeza = nueva;
    } else {
        Solicitud *temp = *cabeza;
        while (temp->siguiente != NULL) {
            temp = temp->siguiente;
        }
        temp->siguiente = nueva;
        nueva->anterior = temp;
    }
    printf(COLOR_VERDE "\nSolicitud registrada con éxito.\n" COLOR_RESET);
}

void asignarTecnico(Solicitud *cabeza) {
    int cod;
    printf(COLOR_AZUL "\n--- ASIGNAR TÉCNICO ---\n" COLOR_RESET);
    printf("Ingrese el código de la solicitud: ");
    if (scanf("%d", &cod) != 1) {
        printf(COLOR_ROJO "Entrada inválida.\n" COLOR_RESET);
        limpiarBuffer();
        return;
    }
    limpiarBuffer();

    Solicitud *temp = cabeza;
    while (temp != NULL) {
        if (temp->codigo == cod) {
            printf("Ingrese el nombre del técnico: ");
            fgets(temp->tecnico, 50, stdin);
            temp->tecnico[strcspn(temp->tecnico, "\n")] = 0;
            printf(COLOR_VERDE "Técnico asignado correctamente.\n" COLOR_RESET);
            return;
        }
        temp = temp->siguiente;
    }
    printf(COLOR_ROJO "Solicitud no encontrada.\n" COLOR_RESET);
}

void actualizarEstado(Solicitud *cabeza) {
    int cod;
    printf(COLOR_AZUL "\n--- ACTUALIZAR ESTADO ---\n" COLOR_RESET);
    printf("Ingrese el código de la solicitud: ");
    if (scanf("%d", &cod) != 1) {
        printf(COLOR_ROJO "Entrada inválida.\n" COLOR_RESET);
        limpiarBuffer();
        return;
    }
    limpiarBuffer();

    Solicitud *temp = cabeza;
    while (temp != NULL) {
        if (temp->codigo == cod) {
            printf("Nuevo estado (Ej. Atendida, En Progreso): ");
            fgets(temp->estado, 20, stdin);
            temp->estado[strcspn(temp->estado, "\n")] = 0;
            printf(COLOR_VERDE "Estado actualizado correctamente.\n" COLOR_RESET);
            return;
        }
        temp = temp->siguiente;
    }
    printf(COLOR_ROJO "Solicitud no encontrada.\n" COLOR_RESET);
}

void buscarPorUsuario(Solicitud *cabeza) {
    char user[50];
    int encontradas = 0;
    printf(COLOR_AZUL "\n--- BUSCAR POR USUARIO ---\n" COLOR_RESET);
    printf("Ingrese el nombre del usuario: ");
    fgets(user, 50, stdin);
    user[strcspn(user, "\n")] = 0;

    Solicitud *temp = cabeza;
    while (temp != NULL) {
        if (strcmp(temp->usuario, user) == 0) {
            printf(COLOR_AMARILLO "\nCódigo: %d | Tipo: %s\n" COLOR_RESET, temp->codigo, temp->tipo);
            printf("Descripción: %s\n", temp->descripcion);
            printf("Estado: %s | Técnico: %s\n", temp->estado, temp->tecnico);
            encontradas = 1;
        }
        temp = temp->siguiente;
    }
    if (!encontradas) {
        printf(COLOR_ROJO "No se encontraron solicitudes para el usuario '%s'.\n" COLOR_RESET, user);
    }
}

void mostrarPendientes(Solicitud *cabeza) {
    printf(COLOR_AZUL "\n--- SOLICITUDES PENDIENTES ---\n" COLOR_RESET);
    Solicitud *temp = cabeza;
    int contador = 0;
    while (temp != NULL) {
        if (strcmp(temp->estado, "Pendiente") == 0) {
            printf(COLOR_AMARILLO "Código: %d | Usuario: %s | Fecha: %s\n" COLOR_RESET, temp->codigo, temp->usuario, temp->fecha);
            printf("Descripción: %s\n", temp->descripcion);
            printf("----------------------------------------\n");
            contador++;
        }
        temp = temp->siguiente;
    }
    if (contador == 0) printf(COLOR_VERDE "No hay solicitudes pendientes.\n" COLOR_RESET);
}

void mostrarAtendidas(Solicitud *cabeza) {
    printf(COLOR_AZUL "\n--- SOLICITUDES ATENDIDAS ---\n" COLOR_RESET);
    Solicitud *temp = cabeza;
    int contador = 0;
    while (temp != NULL) {
        if (strcmp(temp->estado, "Atendida") == 0) {
            printf(COLOR_AMARILLO "Código: %d | Usuario: %s | Técnico: %s\n" COLOR_RESET, temp->codigo, temp->usuario, temp->tecnico);
            printf("Descripción: %s\n", temp->descripcion);
            printf("----------------------------------------\n");
            contador++;
        }
        temp = temp->siguiente;
    }
    if (contador == 0) printf(COLOR_ROJO "No hay solicitudes atendidas.\n" COLOR_RESET);
}

void guardarArchivo(Solicitud *cabeza) {
    FILE *archivo = fopen("solicitudes.txt", "w");
    if (archivo == NULL) {
        printf(COLOR_ROJO "Error al guardar el archivo.\n" COLOR_RESET);
        return;
    }
    Solicitud *temp = cabeza;
    while (temp != NULL) {
        fprintf(archivo, "%d;%s;%s;%s;%s;%s;%s\n", 
                temp->codigo, temp->usuario, temp->tipo, 
                temp->descripcion, temp->fecha, temp->estado, temp->tecnico);
        temp = temp->siguiente;
    }
    fclose(archivo);
}

void cargarArchivo(Solicitud **cabeza) {
    FILE *archivo = fopen("solicitudes.txt", "r");
    if (archivo == NULL) return; 

    char linea[300];
    while (fgets(linea, sizeof(linea), archivo)) {
        Solicitud *nueva = (Solicitud *)malloc(sizeof(Solicitud));
        if (nueva == NULL) break;

        sscanf(linea, "%d;%[^;];%[^;];%[^;];%[^;];%[^;];%[^\n]", 
               &nueva->codigo, nueva->usuario, nueva->tipo, 
               nueva->descripcion, nueva->fecha, nueva->estado, nueva->tecnico);
        
        nueva->siguiente = NULL;
        nueva->anterior = NULL;

        if (*cabeza == NULL) {
            *cabeza = nueva;
        } else {
            Solicitud *temp = *cabeza;
            while (temp->siguiente != NULL) {
                temp = temp->siguiente;
            }
            temp->siguiente = nueva;
            nueva->anterior = temp;
        }
    }
    fclose(archivo);
}

void liberarMemoria(Solicitud **cabeza) {
    Solicitud *temp;
    while (*cabeza != NULL) {
        temp = *cabeza;
        *cabeza = (*cabeza)->siguiente;
        free(temp);
    }
}