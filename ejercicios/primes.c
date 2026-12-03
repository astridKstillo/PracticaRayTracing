#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define N 1000000

int main(void) {
    int fin = 50;
 
    static bool es_primo[N+1];
    for (long i = 0; i <= N; i++) {
        es_primo[i] = true;
    }
    
    es_primo[0] = false;
    es_primo[1] = false;
   
    // criba
    for (long i = 2; i*i <= N; i++) {
        if (es_primo[i] == true) {
            // i es primo: tachar sus multiplos
            for (long j = i*i; j <= N; j += i) {
                es_primo[j] = false;
            }
         }
    }
    
    // conteo
    long count = 0;
    for (long i = 2; i <= N; i++) {
        if (es_primo[i] == true) {
            count++;
        }
    }

    printf("Primos hasta %d:", fin);
    for (long i = 2; i <= fin; i++) {
        if (es_primo[i] == true) {
            printf(" %ld ", i);
        }
    }
    printf("\n");
    printf("Hay %ld primos menores o iguales que %d\n", count, N);
    return 0;
}           

