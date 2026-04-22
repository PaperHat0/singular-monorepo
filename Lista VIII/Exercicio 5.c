/******************************************************************************
 QUESTÃO 05:
Implementar uma função que, dada uma matriz
Mm×n, gere um vetor V de tamanho n, onde
cada elemento do vetor consiste na soma dos
elementos de uma coluna de M. Ou seja, o
elemento V[0] consiste na soma dos elementos
da primeira coluna de M, o elemento V[1]
consiste na soma dos elementos da segunda
coluna de M, e assim por diante.
*******************************************************************************/

#include <stdio.h>

void exibirmatriz(int linha, int coluna, int mat[linha][coluna]);
void matrizformar(int linha, int coluna, int mat[linha][coluna]);
void somanovet(int linha, int coluna, int mat[linha][coluna], int vet[coluna]);

int main()
{
    int l = 5, c = 5, i;
    int mat[5][5];
    int vet[5];
   
    matrizformar(l, c, mat);
    
    exibirmatriz(l, c, mat);

    somanovet(l, c, mat, vet);



    printf("\n\n");

    for (i = 0; i < l; i++)
    {
        printf("%d ", vet[i]);
    }
}

void matrizformar(int linha, int coluna, int mat[linha][coluna])
{
    int i, j, k;
    
    for(i = 0; i < linha; i++)
    {
        k = i + 1;
        for(j = 0; j < coluna; j++)
        {
            mat[i][j] = k;
            k++;
        }
        
    }
}

void exibirmatriz(int linha, int coluna, int mat[linha][coluna])
{
    int i, j;
    
    for (i = 0; i < linha; i++)
    {
        for(j = 0; j < coluna; j++)
        {
            printf("%.d", mat[i][j]);
           
        }
         printf("\n");
    }
    
}

void somanovet(int linha, int coluna, int mat[linha][coluna], int vet[])
{

    int i, j;

    for (i = 0; i < coluna; i++)
    {
        vet[i] = 0;
        for(j = 0; j < linha;j++)
        {
            vet[i] += mat[j][i];
        }
    }
}