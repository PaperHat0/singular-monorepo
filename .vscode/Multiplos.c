#include <stdio.h>

void multiplos(int N, int V, int multiploAtual);

void main()
{
    int N, V;
    printf("Informe um numero: ");
    scanf("%d", &N);

    printf("Informe outro numero: ");
    scanf("%d", &V);

    printf("Multiplos de %d inferiores a %d: \n", N, V);
    multiplos(N, V, N);

}

void multiplos(int N, int V, int multiploAtual) {
    // Caso base: Se o múltiplo atual for maior que V, a recursão para.
    if (multiploAtual > V) {
        return;
    }

    printf("%d ", multiploAtual);

    multiplos(N, V, multiploAtual + N);
}
