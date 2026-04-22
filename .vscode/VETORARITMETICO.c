#include <stdio.h>

int arit(int V[], int quant, int r);

void main()
{
    int V[5] = {2, 4, 6, 8, 10};
    int quant = 4, r;

    r = V[1] - V[0];

    r = arit(V, quant, r);

    if (r == 0)
    {
        printf("Essa sequencia NAO é uma progressao aritmetica.");
    }
    else
    {
        printf("Essa sequencia é uma progressao aritmetica.");
    }

    printf("\n\n");

}

int arit(int V[], int quant, int r)
{

   
    if (V[quant] - V[quant - 1] != r)
    {
        return 0;
    }
    else
    {
        return 1;
        arit(V, quant - 1, r);
    }

    
}
