#include <stdlib.h>
#include <stdio.h>
#include "Ponto.h"

int main() {
    float d;
    Ponto *p, *q;
    p = pto_cria(10, 21);
    q = pto_cria(7, 25);

    d = pto_distancia(p,q);
    printf("Distância entre pontos: %.2f\n", d);
    pto_libera(p);
    pto_libera(q);

    system("pause");
    return 0;
}