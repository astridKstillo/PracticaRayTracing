#include <stdio.h>
#include <math.h>

typedef enum { TWO_REAL, ONE_REAL, COMPLEX, NOT_QUADRATIC } root_kind;

root_kind solve_quadratic(double a, double b, double c, double *x1, double *x2) {
    // No cuadratica
    if (a == 0) {
        return NOT_QUADRATIC;
    }
    
    double discriminant = b*b - 4*a*c;
    
    if (discriminant > 0) {
        *x1 = (-b + sqrt(discriminant)) / (2*a);
        *x2 = (-b - sqrt(discriminant)) / (2*a);
        return TWO_REAL;
    }
    
    else if (discriminant == 0) {
        *x1 = -b / (2*a);
        *x2 = -b / (2*a);
        return ONE_REAL;
    }
    
    else {
        *x1 = -b / (2*a); // real
        *x2 = sqrt(-discriminant) / (2*a); // imaginaria
        return COMPLEX;
    }
}

int main(void) {
    double a, b, c;
    printf("Ingresa a, b y c: ");
    scanf("%lf %lf %lf", &a, &b, &c);
    
    double x1 = 0.0, x2 = 0.0;

    root_kind kind = solve_quadratic(a, b, c, &x1, &x2);

    switch (kind) {
    
        case TWO_REAL: {
            printf("x1 = %1.1lf, x2 = %1.1lf\n", x1, x2);
            break;
        }
        case ONE_REAL: {
            printf("x1 = %1.1lf, x2 = %1.1lf\n", x1, x2);
            break;
        }
        case COMPLEX: {
            printf("z = %1.1lf +- i*%1.1lf\n", x1, x2);
            break;
        }
        case NOT_QUADRATIC: {
            printf("No es cuadrática\n");
            break;
        } 
        
    }
    return 0;
}

    
