#include <stdio.h>

// Función pasos
int collatz_steps(long n) {
    int steps = 0; // pasos comienzan en 0
    while (n!=1) { // mientras n sea distinto de 1
        n = (n%2 == 0) ? n/2 : 3*n+1; // si n es par divide en 2, si no, n = 3*n+1
        steps++; // aumenta en 1 paso
    } return steps;
}

int main(void) {
    long best_n = 1; // el mejor n posible es 1 
    int best_step = 0; // la menor cant de pasos es 0
    int N = 10; // sucuencia de numeros
    for (long k = 1; k < N; k++) {
            int st = collatz_steps(k);
            if (st > best_step) {
                best_n = k;
                best_step = st;
            }
    }
    printf("collatz_steps(27) = %d\n", collatz_steps(27));
    printf("N = %d      -> el número %ld necesita %d pasos\n", N, best_n, best_step);
    return 0;
}


