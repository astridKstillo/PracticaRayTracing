#include <stdio.h>
#include <stdlib.h>

typedef struct {
    long num, den;
} fraction; // estructura de fraccion con numerador y denominador

// un solo valor de tipo fraction
static inline fraction frac(long num, long den) {
    fraction f = { num, den };
    return f;
}

// MCD
long algoritmo_mcd(long a, long b) {
    a = labs(a);
    b = labs(b); 
    while (b != 0) {
        long r = a % b; // resto
        a = b;
        b = r;
    } return a; // MCD(a, 0) = a
}

// Operaciones
static inline fraction frac_make(fraction a) {
    if (a.den < 0) {
        a.den = labs(a.den);
        a.num = -a.num;
    }
    long mcd = algoritmo_mcd(a.num, a.den);
    return frac(a.num/mcd, a.den/mcd);
}

static inline fraction frac_add(fraction a, fraction b) {
    return frac_make(frac(a.num*b.den + b.num*a.den, a.den*b.den));
}

static inline fraction frac_sub(fraction a, fraction b) {
    return frac_make(frac(a.num*b.den - b.num*a.den, a.den*b.den));
}

static inline fraction frac_mul(fraction a, fraction b) {
    return frac_make(frac(a.num*b.num, a.den*b.den));
}

static inline fraction frac_div(fraction a, fraction b) {
    if (b.num == 0) {
        fprintf(stderr, "No se puede dividir por una fraccion con numerador cero.\n");
        return frac(0,0);
    }
    return frac_make(frac(a.num*b.den, a.den*b.num));
}

static inline void frac_print(fraction f) {
    if (f.den == 0) {
        fprintf(stderr,"Indeterminado\n");
        return;
    }
    printf("%ld/%ld\n", f.num, f.den);
}


int main(void) {
    long n1, n2, d1, d2;
    char op;
    
    printf("Fraccion 1 (num/den): ");
    if (scanf("%ld / %ld", &n1, &d1) != 2) {
        fprintf(stderr, "Formato invalido. Use num/den.\n");
        return 1;
    }
    if (d1 == 0) { 
        fprintf(stderr,"El denominador no puede ser cero. Revise sus fracciones. \n"); 
        return 1;
    }
    
    printf("Operación (+, -, x, /): ");
    if (scanf(" %c", &op) != 1) {
        fprintf(stderr, "Operacion inválida. Use +, -, * o /.");
        return 1;
    }
    
    printf("Fraccion 2 (num/den): ");
    if (scanf("%ld / %ld", &n2, &d2) != 2) {
        fprintf(stderr, "Formato invalido. Use num/den. \n");
        return 1;
    }
    if (d2 == 0) {
        fprintf(stderr,"El denominador no puede ser cero. Revise sus fracciones. \n");
        return 1;
    }

    fraction frac1 = frac_make(frac(n1, d1));
    fraction frac2 = frac_make(frac(n2, d2));
    if (frac1.den == 0 || frac2.den == 0) {
        return 1;
    }
    
    // elegir operacion
    fraction resultado;
    switch (op) {
        case '+': {
            resultado = frac_add(frac1, frac2);
            break;
        }
        case '-': {
            resultado = frac_sub(frac1, frac2);
            break;
        }
        case 'x': { 
            resultado = frac_mul(frac1, frac2);
            break;
        }
        case '/': {
            resultado = frac_div(frac1, frac2);
            break;
        }
        default: {
            fprintf(stderr, "Operacion no válida: '%c'\n", op);
            return 1;
        }    
    }
    
    printf("%ld/%ld %c %ld/%ld = ", n1, d1, op, n2, d2);
    frac_print(resultado);
    
    // suma encadenada
    fraction acc = frac(1, 1);
    for (long i = 1; i < 10; i++) {
        acc = frac_add(acc, frac(1,i+1));
    }
    fraction suma = frac_make(acc);
    printf("1 + 1/2 + 1/3 + ... + 1/10 = %ld/%ld\n", suma.num, suma.den);
    
    return 0;
} 

