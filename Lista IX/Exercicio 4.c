/******************************************************************************
Questão 04:
Considere a existência de uma matriz M, contendo números reais, com x linhas e y colunas. Pede-se a implementação de
uma função que, a partir de M, gere dois vetores, conforme descritos a seguir:

 V1, com x posições, de forma que cada posição i do vetor armazene quantos elementos da linha i de M são múltiplos
do primeiro valor desta linha (excluindo o próprio primeiro número);

 V2, com y posições, de forma que cada posição i do vetor armazene quantos elementos da coluna i de M são múltiplos
do primeiro valor desta coluna (excluindo o próprio primeiro número).
*******************************************************************************/

#include <stdio.h>

void exibirmatriz(int linha, int coluna, double mat[linha][coluna]);
void matrizformar(int linha, int coluna, double mat[linha][coluna]);
void gerevet(int linha, int coluna, double mat[linha][coluna]);

int main()
{
    int x = 5, y = 5;
    double mat[5][5];
   
    matrizformar(x, y, mat);
    
    exibirmatriz(x, y, mat);

    gerevet(x, y, mat);



    printf("\n\n");

}

void matrizformar(int linha, int coluna, double mat[linha][coluna])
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

void exibirmatriz(int linha, int coluna, double mat[linha][coluna])
{
    int i, j;
    
    for (i = 0; i < linha; i++)
    {
        for(j = 0; j < coluna; j++)
        {
            printf("%.1f", mat[i][j]);
           
        }
         printf("\n");
    }
    
}

void gerevet(int linha, int coluna, double mat[linha][coluna])
{
    int i, j;
    int V1[linha], V2[coluna];

    for (i = 0; i < linha; i++)
    {
        V1[i] = 0;
        for(j = 1; j < coluna; j++)
        {
            if(mat[i][j] % mat[i][0] == 0)
            {
                V1[i]++;
            }
        }
    }


    for (j = 0; j < coluna; j++)
    {
        V2[j] = 0;
        for(i = 1; i < linha; i++)
        {
            if(mat[i][j] % mat[0][j] == 0)
            {
                V2[j]++;
            }
        }
    }

    for (i = 0;i < linha ;i++)
    {
        printf("%d ", V1[i]);

    }
    printf("\n\n");
    for (i = 0;i < linha ;i++)
    {
        printf("%d ", V2[i]);

    }
}