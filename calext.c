#include <stdio.h>
#include <math.h>
//las primeras 2 funciones son para limpiar el buffer y eliminar errores del usuario permitiendo ingresar la cantidad deseada de valores
void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

float leerFloat(const char *mensaje) {
    float num;
    char extra;
    while (1) {
        printf("%s", mensaje);
        extra = '\0';
        
        if (scanf("%f%c", &num, &extra) == 2 && extra == '\n') {
            return num; 
        }
        printf("Error: No se permiten letras ni simbolos.\n");
        if (extra != '\n') limpiarBuffer(); 
    }
}

int leerOpcion() {
    int opcion;
    char extra;
    while (1) {
        printf("Seleccione una opcion (1-8): ");
        extra = '\0';
        
        if (scanf("%d%c", &opcion, &extra) == 2 && extra == '\n') {
            return opcion;
        }
        printf("Error: Ingrese solo el numero de la opcion.\n");
        if (extra != '\n') limpiarBuffer();
    }
}

void sumar(float a, float b) {
    printf("El resultado de %.2f + %.2f es: %.2f\n", a, b, a + b);
}

void restar(float a, float b) {
    printf("El resultado de %.2f - %.2f es: %.2f\n", a, b, a - b);
}

void multiplicar(float a, float b) {
    printf("El resultado de %.2f * %.2f es: %.2f\n", a, b, a * b);
}

void dividir(float a, float b) {
    while (b == 0) {
        printf("Error: No se puede dividir entre cero.\n");
        b = leerFloat("Ingrese un nuevo segundo valor (divisor): ");
    }
    printf("El resultado de %.2f / %.2f es: %.2f\n", a, b, a / b);
}

void potenciar(float base, float exp) {
    float resultado = pow(base, exp);
    if (isnan(resultado) || isinf(resultado)) {
        printf("Error: Operacion matematica imposible.\n");
    } else {
        printf("El resultado de %.2f ^ %.2f es: %.2f\n", base, exp, resultado);
    }
}

void raizCuadrada(float a) {
    while (a < 0) {
        printf("Error: No existe raiz real de un negativo (%.2f).\n", a);
        a = leerFloat("Ingrese un nuevo primer valor positivo: ");
    }
    printf("La raiz cuadrada del primer valor (%.2f) es: %.2f\n", a, sqrt(a));
}
// aqui viven el menu, el ciclo y los casos
int main() {
    int opcion;
    float num1, num2;

    do {
        printf("\n=== INGRESO DE DATOS ===\n");
        num1 = leerFloat("Ingrese el primer valor: ");
        num2 = leerFloat("Ingrese el segundo valor: ");

        do {
            printf("\n--- QUE DESEA HACER CON %.2f Y %.2f? ---\n", num1, num2);
            printf("1. Sumar\n2. Restar\n3. Multiplicar\n");
            printf("4. Dividir\n5. Potenciar\n6. Sacar raiz cuadrada\n");
            printf("7. Ingresar nuevos valores\n8. Salir\n");

            // igual que en la funcion rechaza cosas invalidas
            opcion = leerOpcion();

            switch (opcion) {
                case 1: //suma
                    sumar(num1, num2);
                    break;

                case 2: //resta
                    restar(num1, num2);
                    break;

                case 3://mult
                    multiplicar(num1, num2);
                    break;

                case 4://div
                    dividir(num1, num2);
                    break;

                case 5://exp
                    potenciar(num1, num2);
                    break;

                case 6://raiz
                    raizCuadrada(num1);
                    break;

                case 7:
                    printf("Reiniciar valores\n");
                    break;

                case 8://fin
                    printf("Programa finalizado, buen dia :)\n");
                    break;

                default:
                    printf("OPCION INVALIDA, VUELVA A INTENTAR\n");
            }
        } while (opcion != 7 && opcion != 8);

    } while (opcion != 8);

    return 0;
}
