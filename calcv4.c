#include <stdio.h>
#include <math.h>

// Limpia cualquier caracter sobrante en el buffer de entrada
void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Lee un numero decimal validando que no haya letras ni simbolos
float leerFloat(const char *mensaje) {
    float num;
    char extra;
    while (1) {
        printf("%s", mensaje);
        extra = '\0'; // Inicializamos para evitar valores basura
        
        if (scanf("%f%c", &num, &extra) == 2 && extra == '\n') {
            return num; 
        }
        
        printf("Error: Entrada invalida. Ingrese solo numeros.\n");
        if (extra != '\n') {
            limpiarBuffer(); 
        }
    }
}

// Llena un arreglo con al menos 2 numeros para operaciones multiples
int llenarArreglo(float numeros[]) {
    int contador = 0;
    char continuar, extra;
    do {
        numeros[contador] = leerFloat("Ingrese un numero: ");
        contador++;
        
        if (contador >= 2 && contador < 100) {
            while (1) {
                printf("Desea agregar otro numero? (s/n): ");
                extra = '\0';
                if (scanf(" %c%c", &continuar, &extra) == 2 && extra == '\n') {
                    if (continuar == 's' || continuar == 'S' || continuar == 'n' || continuar == 'N') {
                        break;
                    }
                }
                printf("Error: Responda solo con 's' o 'n'.\n");
                if (extra != '\n') {
                    limpiarBuffer();
                }
            }
        } else {
            continuar = 's';
        }
    } while ((continuar == 's' || continuar == 'S') && contador < 100);
    
    return contador;
}

int main() {
    int opcion, contador;
    float num1, num2, resultado, numeros[100];
    char extra;

    do {
        printf("\n--- CALCULADORA ---\n");
        printf("1. Sumar (varios numeros)\n");
        printf("2. Restar (varios numeros)\n");
        printf("3. Multiplicar\n");
        printf("4. Dividir\n");
        printf("5. Potenciar\n");
        printf("6. Sacar raiz cuadrada\n");
        printf("7. Salir\n");
        printf("Seleccione una opcion (1-7): ");
        
        extra = '\0'; // Inicializamos tambien aqui
        if (scanf("%d%c", &opcion, &extra) != 2 || extra != '\n') {
            printf("Error: Ingrese solo el numero de la opcion.\n");
            if (extra != '\n') {
                limpiarBuffer();
            }
            opcion = 0;
            continue;
        }

        switch (opcion) {
            case 1: // Suma
                contador = llenarArreglo(numeros);
                resultado = 0;
                for (int i = 0; i < contador; i++) resultado += numeros[i];
                printf("El resultado de la suma es: %.2f\n", resultado);
                break;

            case 2: // Resta
                contador = llenarArreglo(numeros);
                resultado = numeros[0];
                for (int i = 1; i < contador; i++) resultado -= numeros[i];
                printf("El resultado de la resta es: %.2f\n", resultado);
                break;

            case 3: // Multiplicacion
                num1 = leerFloat("Ingrese el primer numero: ");
                num2 = leerFloat("Ingrese el segundo numero: ");
                printf("El resultado de la multiplicacion es: %.2f\n", num1 * num2);
                break;

            case 4: // Division
                num1 = leerFloat("Ingrese el dividendo: ");
                do {
                    num2 = leerFloat("Ingrese el divisor: ");
                    if (num2 == 0) printf("Error: No se puede dividir entre cero.\n");
                } while (num2 == 0);
                printf("El resultado de la division es: %.2f\n", num1 / num2);
                break;

            case 5: // Potencia
                num1 = leerFloat("Ingrese la base: ");
                num2 = leerFloat("Ingrese el exponente: ");
                resultado = pow(num1, num2);
                if (isnan(resultado) || isinf(resultado)) {
                    printf("Error: Operacion matematica imposible (ej. raiz negativa o desbordamiento).\n");
                } else {
                    printf("El resultado de la potencia es: %.2f\n", resultado);
                }
                break;

            case 6: // Raiz cuadrada
                do {
                    num1 = leerFloat("Ingrese el numero: ");
                    if (num1 < 0) printf("Error: No existe raiz real de un negativo.\n");
                } while (num1 < 0);
                printf("La raiz cuadrada es: %.2f\n", sqrt(num1));
                break;

            case 7: // Salir
                printf("Programa finalizado, buen dia :)\n");
                break;

            default:
                printf("OPCION INVALIDA, VUELVA A INTENTAR\n");
        }
    } while (opcion != 7);

    return 0;
}
