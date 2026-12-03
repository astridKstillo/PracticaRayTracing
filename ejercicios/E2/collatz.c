#include <stdio.h>

int collatz_steps(long n) {
    int steps = 0;
    while (n != 1) {
        // 1 verdadero, 0 falso
        n = (n % 2) ? 3*n+1 : n/2; 
        steps += 1;
    }
    return steps;
}

int main(void) {
    long N;
    printf("Ingrese el número N: ");
    scanf("%ld", &N);
    
    int step_mayor = 1;
    long num_mayor= 1;
    for (int i = 1; i < N; i++) {
        int steps_i = collatz_steps(i);
        if (steps_i > step_mayor) {
        step_mayor = steps_i;
        num_mayor = i;
        }
    }
    printf("N = %ld      -> el numero %ld necesita %d pasos\n", N, num_mayor, step_mayor);
    
    return 0;
}
    
