#include <stdio.h>

int Inv(int V[], int quant);

void main()
{
    int V[6] = {1, 2, 3, 4, 5, 6};
    int quant = 5;

    Inv(V, quant);

    printf("\n\n");

}

int Inv(int V[], int quant)
{

   
    if (quant >= 0)
    {
        printf("%d ", V[quant]);
        Inv(V, quant - 1);
    }
        

    
}
