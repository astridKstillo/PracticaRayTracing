#include <stdio.h>
#define inicio -40.0
#define final 100.0
#define paso 10.0

int main(void) {
    // Cabecera
    printf("%8s %8s %8s\n", "C", "F","K");
    for (double i = inicio; i < final+paso; i+=paso) {
        double F = 9.0/5.0*i + 32;
        double K = i + 273.15;
        printf("%8.2f %8.2f %8.2f\n",i,F,K); // Columnas y filas
    }return 0; // Todo ok
}
