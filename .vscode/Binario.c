#include <stdio.h>

int Binario(int N);

void main()
{
    int N;
    printf("Informe um numero: ");
    scanf("%d", &N);

    
    printf("Numero %d em Binario: \n", N);
    Binario(N);

}

int Binario(int N)
{

    if (N<=1)
    {
        printf("%d \n", N);
        printf("%d", N);
       
    }
    else
    {
        printf("%d \n", N);
        Binario(N/2);
        printf("%d", N%2);
    }


}
