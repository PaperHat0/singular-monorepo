#include <stdio.h>

int PG(int a1, int q, int n);

void main()
{
    int a1, q, n;

    printf("Informe um numero: ");
    scanf("%d", &a1);
    printf("Informe a razão da progressao geometrica: ");
    scanf("%d", &q);
    printf("Informe a quantidade de termos que devem ser mostrados: ");
    scanf("%d", &n);
    
    printf("Progressão Geometrica: \n");
    PG(a1, q, n);

}

int PG(int a1, int q, int n)
{

    if (n>0)
    {
        printf("%d\n", a1);
        PG(a1 * q, q, n-1);
    }
   

}
