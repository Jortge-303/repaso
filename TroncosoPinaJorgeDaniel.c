#include <stdio.h>

#define TAM 5
// los prototipos
void registrarProductos(int existencias[], float precios[], int n);
void mostrarProductos(int existencias[], float precios[], int n);
void valorInventario(int existencias[], float precios[], int n);
void productoMasCaro(int existencias[], float precios[], int n);






// aqui se registran los valores en la memoria 
void registrarProductos(int existencias[], float precios[], int n) {
    printf("\n|||REGISTRO DE PRODUCTOS||||\n");
    for (int i = 0; i < n; i++) {
        printf("Producto %d:\n", i + 1);
        printf("  Existencias (unidades): ");
        scanf("%d", &existencias[i]);
        printf("  Precio ($): ");
        scanf("%f", &precios[i]);
    }
    printf("Productos registrados correctamente.\n");
}
// aqui se muestan los valores registrados
void mostrarProductos(int existencias[], float precios[], int n) {
    printf("\n|||Lista de productos|||\n");
    for (int i = 0; i < n; i++) {
        printf("Producto %d: %d unidades, $%.2f\n", i + 1, existencias[i], precios[i]);
    }
}
// aqui se muestra el valor del inventario y los productos con <5 unidades
void valorInventario(int existencias[], float precios[], int n) {
    float total = 0.0;
    int mendcinc = 0;

    for (int i = 0; i < n; i++) {
        total += existencias[i] * precios[i];
        if (existencias[i] < 5) {
            mendcinc++;
        }
    }

    printf("\n|||Los datos solicitados son|||\n");
    printf("Valor total del inventario: $%.2f\n", total);
    printf("Productos con menos de 5 unidades: %d\n", mendcinc);
}
// aqui se muestra el producto mas caro con sus datos
void productoMasCaro(int existencias[], float precios[], int n) {
    int posMax = 0; 

    for (int i = 1; i < n; i++) {
        if (precios[i] > precios[posMax]) {
            posMax = i;
        }
    }

    printf("\n|||Lo más caro|||\n");
    printf("Producto %d: %d unidades, $%.2f\n", posMax + 1, existencias[posMax], precios[posMax]);
}
// aqui se define el menu y se realiza el do-while solicitado
int main() {
    int existencias[TAM];
    float precios[TAM];
    int optn;
    int datosRegistrados = 0; 
    
    // este es el menu
    do {
        printf("\n|||||INVENTARIO|||||\n");
        printf("(1) Registrar productos\n");
        printf("(2) Mostrar productos\n");
        printf("(3) Valor del inventario\n");
        printf("(4) Producto mas caro\n");
        printf("(5) Finalizar\n");
        printf("Elige una opcion (solo 1-5): ");
        scanf("%d", &optn);
        //aqui se definen los casos y se llaman las funciones correspondientes
        switch (optn) {
            case 1:
                registrarProductos(existencias, precios, TAM);
                datosRegistrados = 1;
                break;

            case 2:
                if (datosRegistrados == 0) {
                    printf("\n[Error, primero debes registrar los productos (Opcion 1).\n");
                } else {
                    mostrarProductos(existencias, precios, TAM);
                }
                break;

            case 3:
                if (datosRegistrados == 0) {
                    printf("\n[Error, primero debes registrar los productos (Opcion 1).\n");
                } else {
                    valorInventario(existencias, precios, TAM);
                }
                break;

            case 4:
                if (datosRegistrados == 0) {
                    printf("\n [Error, primero registra los productos (Opcion 1)]\n");
                } else {
                    productoMasCaro(existencias, precios, TAM);
                }
                break;

            case 5:
                printf("\nPrograma finalizado, buen día\n");
                break;

            default:
                printf("\n[Error] Opcion no valida. Intenta de nuevo.\n");
        }
    } while (optn != 5);

    return 0;
}
