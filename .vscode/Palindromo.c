#include <stdio.h>

int arit(int V[], int quant, int r);

void main()
{
    int V[6] = {2, 4, 6, 6, 4, 2};
    int quant = 5, r = 0;

    r = arit(V, quant, r);

    if (r == 0)
    {
        printf("Essa sequencia NAO é um palindromo.");
    }
    else
    {
        printf("Essa sequencia é um palindromo.");
    }

    printf("\n\n");

}

int arit(int V[], int quant, int r)
{

   
    if (V[r] != V[quant])
    {
        return 0;
    }
    else
    {
        arit(V, quant - 1, r + 1);
        return 1;
    }

    
}
