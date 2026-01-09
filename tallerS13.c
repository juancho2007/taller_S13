#include <stdio.h>      
#include <stdlib.h>     
#include <string.h>     
#include <ctype.h>      

#define MAX 100         

// ----- ESTRUCTURA VEHÍCULO -----
typedef struct {
    int id;                     
    char marca[30];             
    char modelo[30];            
    char tipo[20];              
    char estado[10];            
    int anio;                    
    int disponible;             
    float precio;               
} Vehiculo;

// ----- ESTRUCTURA VENTA -----
typedef struct {
    int id_venta;              
    int id_vehiculo;           
    int edad;                 
    char cliente[50];       
    char fecha[20];         
} Venta;

// ----- VARIABLES GLOBALES -----
Vehiculo vehiculos[MAX];        // Arreglo de vehículos
int total = 0;                  
int next_id = 1;                
int next_venta = 1;            

// Limpia el buffer del teclado
void limpiar() {
    while(getchar() != '\n');
}

// Convierte una cadena a minúsculas
void to_lower(char *s) {
    for(int i = 0; s[i]; i++)
        s[i] = tolower(s[i]);
}

// ----- CARGA VEHÍCULOS DESDE ARCHIVO -----
void cargar_vehiculos() {
    FILE *f = fopen("vehiculos.txt", "r");   // Abre archivo en modo lectura
    if(!f) return;                           // Si no existe, sale

    // Lee cada vehículo desde el archivo
    while(fscanf(f, "%d %[^|]| %[^|]| %d %[^|]| %[^|]| %f %d\n",
                 &vehiculos[total].id,
                 vehiculos[total].marca,
                 vehiculos[total].modelo,
                 &vehiculos[total].anio,
                 vehiculos[total].tipo,
                 vehiculos[total].estado,
                 &vehiculos[total].precio,
                 &vehiculos[total].disponible) == 8) {

        // Actualiza el próximo ID
        if(vehiculos[total].id >= next_id)
            next_id = vehiculos[total].id + 1;

        total++;  // Aumenta el total de vehículos cargados
    }
    fclose(f);
}

// ----- GUARDA VEHÍCULOS EN ARCHIVO -----
void guardar_vehiculos() {
    FILE *f = fopen("vehiculos.txt", "w");  // Abre archivo en modo escritura
    if(!f) return;

    // Escribe todos los vehículos en el archivo
    for(int i = 0; i < total; i++)
        fprintf(f, "%d %s| %s| %d %s| %s| %.2f %d\n",
                vehiculos[i].id,
                vehiculos[i].marca,
                vehiculos[i].modelo,
                vehiculos[i].anio,
                vehiculos[i].tipo,
                vehiculos[i].estado,
                vehiculos[i].precio,
                vehiculos[i].disponible);

    fclose(f);
}

// ----- CARGA VENTAS DESDE ARCHIVO -----
void cargar_ventas() {
    FILE *f = fopen("ventas.txt", "r");
    if(!f) return;

    Venta v;
    while(fscanf(f, "%d %d %[^|]| %d %s",
                 &v.id_venta,
                 &v.id_vehiculo,
                 v.cliente,
                 &v.edad,
                 v.fecha) == 5) {

        // Actualiza el siguiente ID de venta
        if(v.id_venta >= next_venta)
            next_venta = v.id_venta + 1;
    }
    fclose(f);
}

// ----- AGREGA UN NUEVO VEHÍCULO -----
void agregar() {
    Vehiculo v;
    v.id = next_id++;        // Asigna ID automático
    v.disponible = 1;        // Disponible por defecto

    printf("\nMarca: ");
    fgets(v.marca, 30, stdin);
    v.marca[strcspn(v.marca, "\n")] = 0;

    printf("Modelo: ");
    fgets(v.modelo, 30, stdin);
    v.modelo[strcspn(v.modelo, "\n")] = 0;

    printf("Año: ");
    scanf("%d", &v.anio);
    limpiar();

    printf("Tipo: ");
    fgets(v.tipo, 20, stdin);
    v.tipo[strcspn(v.tipo, "\n")] = 0;

    printf("Estado: ");
    fgets(v.estado, 10, stdin);
    v.estado[strcspn(v.estado, "\n")] = 0;

    printf("Precio: $");
    scanf("%f", &v.precio);
    limpiar();

    vehiculos[total++] = v;  // Guarda en el arreglo
    guardar_vehiculos();     // Guarda en archivo

    printf("\n✓ Vehículo ID %d agregado\n", v.id);
}

// ----- LISTA TODOS LOS VEHÍCULOS -----
void listar() {
    printf("\n%-4s %-12s %-12s %-6s %-10s %-8s %-10s %-8s\n",
           "ID", "Marca", "Modelo", "Año", "Tipo", "Estado", "Precio", "Disp.");

    for(int i = 0; i < total; i++)
        printf("%-4d %-12s %-12s %-6d %-10s %-8s $%-9.2f %-8s\n",
               vehiculos[i].id,
               vehiculos[i].marca,
               vehiculos[i].modelo,
               vehiculos[i].anio,
               vehiculos[i].tipo,
               vehiculos[i].estado,
               vehiculos[i].precio,
               vehiculos[i].disponible ? "Sí" : "No");
}

// ----- BUSCA VEHÍCULOS POR FILTROS -----
void buscar() {
    char marca[30] = "", tipo[20] = "", estado[10] = "";
    float precio_max = 0;

    printf("\nMarca (Enter=omitir): ");
    fgets(marca, 30, stdin);
    marca[strcspn(marca, "\n")] = 0;

    printf("Tipo (Enter=omitir): ");
    fgets(tipo, 20, stdin);
    tipo[strcspn(tipo, "\n")] = 0;

    printf("Estado (Enter=omitir): ");
    fgets(estado, 10, stdin);
    estado[strcspn(estado, "\n")] = 0;

    printf("Precio máximo (0=omitir): $");
    scanf("%f", &precio_max);
    limpiar();

    int encontrados = 0;

    for(int i = 0; i < total; i++) {
        if(!vehiculos[i].disponible) continue;

        char m1[30], m2[30];
        strcpy(m1, vehiculos[i].marca);
        strcpy(m2, marca);
        to_lower(m1);
        to_lower(m2);

        if((strlen(marca) == 0 || strcmp(m1, m2) == 0) &&
           (precio_max == 0 || vehiculos[i].precio <= precio_max)) {

            printf("%-4d %-12s %-12s $%.2f\n",
                   vehiculos[i].id,
                   vehiculos[i].marca,
                   vehiculos[i].modelo,
                   vehiculos[i].precio);
            encontrados++;
        }
    }

    printf("\nEncontrados: %d\n", encontrados);
}

// ----- REALIZA UNA VENTA -----
void vender() {
    Venta venta;
    int id;

    printf("\nCliente: ");
    fgets(venta.cliente, 50, stdin);
    venta.cliente[strcspn(venta.cliente, "\n")] = 0;

    printf("Edad: ");
    scanf("%d", &venta.edad);
    limpiar();

    printf("\nID del vehículo: ");
    scanf("%d", &id);
    limpiar();

    for(int i = 0; i < total; i++) {
        if(vehiculos[i].id == id && vehiculos[i].disponible) {
            vehiculos[i].disponible = 0;

            venta.id_venta = next_venta++;
            venta.id_vehiculo = id;
            strcpy(venta.fecha, "2026-01-08");

            FILE *f = fopen("ventas.txt", "a");
            fprintf(f, "%d %d %s| %d %s\n",
                    venta.id_venta,
                    venta.id_vehiculo,
                    venta.cliente,
                    venta.edad,
                    venta.fecha);
            fclose(f);

            guardar_vehiculos();
            printf("\n✓ Venta realizada\n");
            return;
        }
    }
    printf("\nError: Vehículo no disponible\n");
}

// ----- MUESTRA TODAS LAS VENTAS -----
void ver_ventas() {
    FILE *f = fopen("ventas.txt", "r");
    if(!f) {
        printf("\nNo hay ventas\n");
        return;
    }

    Venta v;
    while(fscanf(f, "%d %d %[^|]| %d %s",
                 &v.id_venta,
                 &v.id_vehiculo,
                 v.cliente,
                 &v.edad,
                 v.fecha) == 5) {

        printf("%d | Vehículo %d | %s | %d | %s\n",
               v.id_venta,
               v.id_vehiculo,
               v.cliente,
               v.edad,
               v.fecha);
    }
    fclose(f);
}

// ----- FUNCIÓN PRINCIPAL -----
int main() {
    cargar_vehiculos();
    cargar_ventas();

    int op;
    do {
        printf("\n1. Agregar\n2. Listar\n3. Buscar\n4. Vender\n5. Ver ventas\n6. Salir\nOpción: ");
        scanf("%d", &op);
        limpiar();

        switch(op) {
            case 1: agregar(); break;
            case 2: listar(); break;
            case 3: buscar(); break;
            case 4: vender(); break;
            case 5: ver_ventas(); break;
        }
    } while(op != 6);

    return 0;
}
