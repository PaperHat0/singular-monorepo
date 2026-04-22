/******************************************************************************
Questão 02:
Implementar uma função que, dadas uma matriz M de inteiros (com lin linhas e col colunas) e duas colunas c1 e c2, inverta
a ordem (por linha) dos elementos compreendidos entre estas colunas.
Exemplo:

1 2 4 8 6 2 0
9 7 4 0 3 1 0
8 8 4 1 2 0 1
4 7 2 1 5 4 8
2 1 2 4 0 1 0
1 8 7 2 1 3 6
9 4 5 2 0 3 2
0 1 3 5 6 9 8
7 4 1 2 3 5 0

c1 c2

1 6 8 4 2 2 0
9 3 0 4 7 1 0
8 2 1 4 8 0 1
4 5 1 2 7 4 8
2 0 4 2 1 1 0
1 1 2 7 8 3 6
9 0 2 5 4 3 2
0 6 5 3 1 9 8
7 3 2 1 4 5 0

Nota: se as colunas c1 e c2 forem inválidas, nada será realizado e o valor 0 retornado pela função; caso contrário,
a inversão dos elementos será feita e o código 1 retornado.
*******************************************************************************/

#include <stdio.h>

void exibirmatriz(int linha, int coluna, int mat[linha][coluna]);
void matrizformar(int linha, int coluna, int mat[linha][coluna]);
int inver(int linha, int coluna, int mat[linha][coluna], int c1, int c2);

int main()
{
    int x = 5, y = 5, c1, c2;
    int mat[5][5], resp;
   
    matrizformar(x, y, mat);
    
    exibirmatriz(x, y, mat);

    printf("\n\n");

    printf("Digite uma coluna: ");
    scanf("%d", &c1);
    printf("Digite outra coluna: ");
    scanf("%d", &c2);


    resp = inver(x, y, mat, c1, c2);

    if(resp == 0)
    {
        printf("Essa matriz NÃO é valida.");
    }
    else
    {
        printf("Essa matriz é valida.");

        printf("\n\n");

        exibirmatriz(x, y, mat);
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

int inver(int linha, int coluna, int mat[linha][coluna], int c1, int c2)
{
    int i, j, k, aux;

    if((c1 > coluna) || (c2 > coluna))
    {
        return 0;
    }
    else
    {
        for (i = 0; i < linha; i++)
        {
            for(j = c1, k = c2; j < k; j++, k--)
            {
                aux = mat[i][j];
                mat[i][j] = mat[i][k];
                mat[i][k] = aux;
            }
        }

        return 1;
    }
}