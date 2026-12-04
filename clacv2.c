#include <stdio.h>
#include <math.h>
#include <string.h>

#define MAX_NUMEROS 100

void mostrarMenu() {
    printf("\n|||||||||||||||\n");
    printf("Calculadora\n");
    printf("|||||||||||||||\n");
    printf("1. Sumar (varios numeros)\n");
    printf("2. Restar (varios numeros)\n");
    printf("3. Multiplicar\n");
    printf("4. Dividir\n");
    printf("5. Potenciar\n");
    printf("6. Sacar raiz cuadrada\n");
    printf("7. Salir\n");
    printf("|||||||||||||||\n");
}

int leerEntero(const char *mensaje) {
    char entrada[50];
    int valor;
    char extra;

    while (1) {
        printf("%s", mensaje);
        if (fgets(entrada, sizeof(entrada), stdin) != NULL) {
            if (sscanf(entrada, " %d %c", &valor, &extra) == 1) {
                return valor;
            }
        }
        printf("[Error] Entrada invalida. No ingreses letras ni simbolos. Intenta de nuevo.\n");
    }
}

double leerDouble(const char *mensaje) {
    char entrada[50];
    double valor;
    char extra;

    while (1) {
        printf("%s", mensaje);
        if (fgets(entrada, sizeof(entrada), stdin) != NULL) {
            if (sscanf(entrada, " %lf %c", &valor, &extra) == 1) {
                return valor;
            }
        }
        printf("[Error] Valor no congruente. Solo se permiten numeros. Intenta de nuevo.\n");
    }
}

int leerConfirmacion(const char *mensaje) {
    char entrada[20];
    char resp;
    char extra;

    while (1) {
        printf("%s", mensaje);
        if (fgets(entrada, sizeof(entrada), stdin) != NULL) {
            if (sscanf(entrada, " %c %c", &resp, &extra) == 1) {
                if (resp == 's' || resp == 'S') return 1;
                if (resp == 'n' || resp == 'N') return 0;
            }
        }
        printf("[Error] Responde unicamente con 's' (si) o 'n' (no).\n");
    }
}

void realizarSuma() {
    double numeros[MAX_NUMEROS];
    int contador = 0;
    double suma = 0;
    int continuar = 1;

    printf("\n+Suma+\n");
    while (continuar && contador < MAX_NUMEROS) {
        numeros[contador] = leerDouble("Ingresa un numero para sumar: ");
        contador++;

        if (contador >= 2) {
            continuar = leerConfirmacion("Deseas agregar otro numero? (s/n): ");
        }
    }

    for (int i = 0; i < contador; i++) {
        suma += numeros[i];
    }

    printf("La suma da: %.2lf\n", suma);
}

void realizarResta() {
    double numeros[MAX_NUMEROS];
    int contador = 0;
    int continuar = 1;

    printf("\n-Resta-\n");
    while (continuar && contador < MAX_NUMEROS) {
        numeros[contador] = leerDouble("Ingresa un numero para restar: ");
        contador++;

        if (contador >= 2) {
            continuar = leerConfirmacion("Deseas agregar otro numero? (s/n): ");
        }
    }

    double resta = numeros[0];
    for (int i = 1; i < contador; i++) {
        resta -= numeros[i];
    }

    printf("La resta da: %.2lf\n", resta);
}

void realizarMultiplicacion() {
    printf("\n*Multiplicar*\n");
    double a = leerDouble("Ingresa el primer numero: ");
    double b = leerDouble("Ingresa el segundo numero: ");
    printf("El resultado es: %.2lf\n", a * b);
}

void realizarDivision() {
    printf("\n/Dividir/\n");
    double dividendo = leerDouble("Ingresa el dividendo: ");
    double divisor;

    while (1) {
        divisor = leerDouble("Ingresa el divisor: ");
        if (divisor == 0) {
            printf("[Error, no se puede dividir entre cero]\n");
        } else {
            break;
        }
    }

    printf("El resultado es: %.2lf\n", dividendo / divisor);
}

void realizarPotencia() {
    printf("\n^Potencia^\n");
    double base = leerDouble("Ingresa la base: ");
    double exponente = leerDouble("Ingresa el exponente: ");
    double resultado = pow(base, exponente);

    if (isnan(resultado) || isinf(resultado)) {
        printf("[Error, la operacion no es valida.\n");
    } else {
        printf("El resultado es: %.2lf\n", resultado);
    }
}

void realizarRaiz() {
    printf("\nsqrtRaiz cuadrada\n");
    double numero;

    while (1) {
        numero = leerDouble("Ingresa el numero: ");
        if (numero < 0) {
            printf("[Error, no existe raiz cuadrada real de un negativo. Intenta de nuevo.\n");
        } else {
            break;
        }
    }

    printf(">> Resultado: %.2lf\n", sqrt(numero));
}

int main() {
    int opcion = 0;

    while (opcion != 7) {
        mostrarMenu();
        opcion = leerEntero("Elige una opcion (1-7): ");

        switch (opcion) {
            case 1:
                realizarSuma();
                break;
            case 2:
                realizarResta();
                break;
            case 3:
                realizarMultiplicacion();
                break;
            case 4:
                realizarDivision();
                break;
            case 5:
                realizarPotencia();
                break;
            case 6:
                realizarRaiz();
                break;
            case 7:
                printf("\nFinalizando programa, buen dia\n");
                break;
            default:
                printf("\nError, volver a intentar.\n");
        }
    }

    return 0;
}
