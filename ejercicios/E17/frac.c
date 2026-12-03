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
    if (a.den == 0) {
        return frac(0, 0);
    }
    if (a.den < 0) {
        a.den = labs(a.den);
        a.num = -a.num;
    }
    long mcd = algoritmo_mcd(a.num, a.den);
    return frac(a.num/mcd, a.den/mcd);
}

static inline void frac_add(const fraction *a, const fraction *b, fraction *result) {
    long num = a->num * b->den + b->num * a->den;
    long den = a->den * b->den;
    *result = frac_make(frac(num, den));
}

static inline void frac_sub(const fraction *a, const fraction *b, fraction *result) {
    long num = a->num * b->den - b->num * a->den;
    long den = a->den * b->den;
    *result = frac_make(frac(num, den));
}

static inline void frac_mul(const fraction *a, const fraction *b, fraction *result) {
    long num = a->num * b->num;
    long den = a->den * b->den;
    *result = frac_make(frac(num, den));
}

static inline void frac_div(const fraction *a, const fraction *b, fraction *result) {
    if (b->num == 0) {
        fprintf(stderr, "No se puede dividir por una fraccion con numerador cero.\n");
        *result = frac(0,0);
        return;
    }
    long num = a->num * b->den;
    long den = a->den * b->num;
    *result = frac_make(frac(num, den));
}

static inline void frac_print(const fraction *f) {
    if (f->den == 0) {
        fprintf(stderr,"Indeterminado\n");
        return;
    }
    printf("%ld/%ld\n", f->num, f->den);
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
            frac_add(&frac1, &frac2, &resultado);
            break;
        }
        case '-': {
            frac_sub(&frac1, &frac2, &resultado);
            break;
        }
        case 'x': { 
            frac_mul(&frac1, &frac2, &resultado);
            break;
        }
        case '/': {
            frac_div(&frac1, &frac2, &resultado);
            break;
        }
        default: {
            fprintf(stderr, "Operacion no válida: '%c'\n", op);
            return 1;
        }    
    }
    
    printf("%ld/%ld %c %ld/%ld = ", n1, d1, op, n2, d2);
    frac_print(&resultado);
    //
    printf("\n");
    // suma encadenada
    fraction acc = frac(1, 1); // acumulador
    fraction temp; // resultado temporal
    for (long i = 1; i < 10; i++) {
        fraction next = frac(1, i+1);
        frac_add(&acc, &next, &temp);
        acc = temp;
    }
    fraction suma = frac_make(acc);
    printf("1 + 1/2 + 1/3 + ... + 1/10 = %ld/%ld\n", suma.num, suma.den);
    
    return 0;
} 

