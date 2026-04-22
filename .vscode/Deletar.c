#include <stdio.h>

int del(int V[], int quant, int r);

void main()
{
    int V[6] = {2, 4, 2, 6, 4, 2};
    int quant = 5, r = 2;

    r = del(V, quant, r);

    printf("Numero de remoçoes: %d", r);
    printf("\n\n");

}

int del(int V[], int quant, int r)
{

   
    if (quant >= 0)
    {
        if (V[quant] == r)
        {
            V[quant] = 0;
            return 1 + del(V, quant - 1, r);
        }
        else
        {
            return del(V, quant - 1, r);
        }

    }
    else 
    {
        return 0;
    }
    
}
