#include <stdio.h>

int sem(int V[], int A[], int quantV, int quantA, int quantSV);

void main()
{
    int V[6] = {2, 4, 6, 6, 4, 2};
    int A[6] = {2, 5, 8, 3, 2, 4};
    int quantV = 5, quantA = 5, r;
    
    r = sem(V, A, quantV, quantA, quantV);

    
    printf("O numero de elementos iguais entre os vetores e: %d", r);
    

    printf("\n\n");

}

int sem(int V[], int A[], int quantV, int quantA, int quantSV)
{
    if (quantV >= 0)
    {
        if (V[quantV] == A[quantA])
        {
            return 1 + sem(V, A, quantV - 1, quantA, quantSV);
        }
    }
    else
    {
        return sem(V, A, quantSV, quantA - 1, quantSV);
    }

    
}
