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
        fprintf(stderr, "Denominador cero.\n");
        return frac(0, 0);
    }
    else if (a.den < 0) {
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
    return frac_make(frac(a.num*b.den, a.den*b.num));
}

static inline void frac_print(fraction f) {
    printf("%ld/%ld\n", f.num, f.den);
}


int main(void) {
    long n1, n2, d1, d2;
    printf("Ingrese numerador y denominador de la fraccion 1:\n");
    scanf("%ld %ld", &n1, &d1);
    if (d1 == 0) {
        fprintf(stderr,"El denominador no puede ser cero. Revise sus fracciones. \n");
        return 1;
    }
    printf("Ingrese numerador y denominador de la fraccion 2:\n");
    scanf("%ld %ld", &n2, &d2);
    if (d2 == 0) {
        fprintf(stderr,"El denominador no puede ser cero. Revise sus fracciones. \n");
        return 1;
    }

    fraction frac1 = frac_make(frac(n1, d1));
    fraction frac2 = frac_make(frac(n2, d2));
    if (frac1.den == 0 || frac2.den == 0) {
        return 1;
    }
    fraction add = frac_add(frac1, frac2);
    fraction sub = frac_sub(frac1, frac2);
    fraction mul = frac_mul(frac1, frac2);
    fraction div = frac_div(frac1, frac2);
    
    printf("Primera fraccion: ");
    frac_print(frac1);
    printf("Segunda fraccion: ");
    frac_print(frac2);
    printf("suma : ");
    frac_print(add);
    printf("resta : ");
    frac_print(sub);
    printf("mult : ");
    frac_print(mul);
    printf("div : ");
    frac_print(div);

    return 0;
} 

