/******************************************************************************
Questão 03:
O conceito de simetria de matrizes considera a diagonal principal como referencial. Porém, supondo que se deseja
determinar se uma matriz é simétrica em relação às colunas, pede-se o desenvolvimento de uma função que, dada uma
matriz de ordem n, verifique se é ou não “simétrica verticalmente”.
*******************************************************************************/

#include <stdio.h>

void exibirmatriz(int linha, int coluna, int mat[linha][coluna]);
void matrizformar(int linha, int coluna, int mat[linha][coluna]);
int versim(int linha, int coluna, int mat[linha][coluna]);

int main()
{
    int x = 5, y = 5;
    int mat[5][5], resp;
   
    matrizformar(x, y, mat);
    
    exibirmatriz(x, y, mat);

    resp = versim(x, y, mat);

    if(resp == 1)
    {
        printf("Essa matriz NÃO é simetrica.");
    }
    else
    {
        printf("Essa matriz é simetrica.");
    }
    printf("\n\n");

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
            printf("%d", mat[i][j]);
           
        }
         printf("\n");
    }
    
}

int versim(int linha, int coluna, int mat[linha][coluna])
{
    int i, j;

    for (i = 0; i < linha; i++)
    {
        for(j = 0; j < coluna; j++)
        {
            if (mat[i][j] != mat[j][i])
            {
                return 1;
            }
        }

    }

   return 0;
   
}