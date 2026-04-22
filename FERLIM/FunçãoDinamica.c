#include <stdio.h>
#include <stdlib.h>

void soma_escalar(int v[], int n, int escalar)
{
    for (int i = 0; i < n; i++)
    {
        v[i] += escalar;
    }
    
}

void print(const int *v, int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("&v[%d]: %p | v[%d]: %d\n", i, &v[i], i,  v[i]);
    }
    puts("");
}

void desaloca(int **v)
{
    free(*v);
    *v = NULL;
}

int main()
{
    
    puts("VETOR ESTATICO!!");
    int vs[5] = {0,10,20,30,40};

    print(vs, 5);
    soma_escalar(vs, 5, 9);
    print(vs, 5);

    int *vh = (int*)calloc(5, sizeof(int));

    for(int i; i < 5; i++)
    {
        vh[i] = i * 100;
    }
    puts("VETOR DINAMICO!!");
    print(vh, 5);
    soma_escalar(vh, 5, 9);
    print(vh, 5);


    puts("ANTES DE DESALOCAR!!!!");
    printf("&vh: %p | vh: %p\n", &vh, vh);
    desaloca(&vh);
    puts("DEPOIS DE DESALOCAR!!!!");
    printf("&vh: %p | vh: %p\n", &vh, vh);
    return 0;
}