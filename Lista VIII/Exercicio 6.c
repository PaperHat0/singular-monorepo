/******************************************************************************
QUESTÃO 06:
Considere uma loja que mantém em uma
matriz o total vendido por cada funcionário
pelos diversos meses do ano. Ou seja, uma
matriz de 12 linhas (uma por mês) e 10 colunas(10 funcionários). 
Pede-se o desenvolvimento de uma função para cada item abaixo:

a. Calcular o total vendido durante o ano;

b. Dado um mês fornecido pelo usuário,
determinar o total vendido nesse mês;

c. Dado um funcionário fornecido pelo
usuário, determinar o total vendido por ele
durante o ano;

d. Determinar o mês com maior índice de
vendas;

e. Determinar o funcionário que menos
vendeu durante o ano.
*******************************************************************************/

#include <stdio.h>

void exibirmatriz(int linha, int coluna, float mat[linha][coluna]);
void matrizformar(int linha, int coluna, float mat[linha][coluna]);
int totalano(int linha, int coluna, float mat[linha][coluna]);
int totalmes(int linha, int coluna, float mat[linha][coluna], int mes);
int funcano(int linha, int coluna, float mat[linha][coluna], int func);
int mesmaior(int linha, int coluna, float mat[linha][coluna]);
int funcmenos(int linha, int coluna, float mat[linha][coluna]);

int main()
{
    float mat[12][10], resp;
    int l = 12, c = 10, aux;
    
    
    matrizformar(l, c, mat);
    exibirmatriz(l, c, mat);
    printf("\n");

    resp = totalano(l, c, mat);
    printf("Total anual: %.1f", resp);
    printf("\n\n");

    printf("Digite um mes: (1 a 12) ");
    scanf("%d", &aux);
    resp = totalmes(l, c, mat, aux - 1);
    printf("Total desse mes: %.1f", resp);
    printf("\n\n");

    printf("Digite o numero de um funcionario: (1 a 10) ");
    scanf("%d", &aux);
    resp = funcano(l, c, mat, aux - 1);
    printf("Total desse funcionario: %.1f", resp);
    printf("\n\n");

    resp = mesmaior(l, c, mat);
    printf("Mes com o maior indice de vendas: %.d", (int)resp);
    printf("\n\n");

    resp = funcmenos(l, c, mat);
    printf("Funcionario que menos vendou no ano: %.d", (int)resp);
    printf("\n\n");
}

void matrizformar(int linha, int coluna, float mat[linha][coluna])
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

void exibirmatriz(int linha, int coluna, float mat[linha][coluna])
{
    int i, j;
    
    for (i = 0; i < linha; i++)
    {
        for(j = 0; j < coluna; j++)
        {
            printf("%.1f  ", mat[i][j]);
           
        }
         printf("\n");
    }
    
}

int totalano(int linha, int coluna, float mat[linha][coluna])
{
    float Total = 0;
    int i, j;

    for(i = 0; i < linha; i++)
    {
        for(j = 0; j < coluna; j++)
        {
            Total += mat[i][j];
        }
    }
    return Total;
}

int totalmes(int linha, int coluna, float mat[linha][coluna], int mes)
{
    int j;
    float total = 0;

    for(j = 0;j < coluna; j++)
    {
       total += mat[mes][j];
    }
    return total;
}

int funcano(int linha, int coluna, float mat[linha][coluna], int func)
{
    int i;
    float total = 0;

    for(i = 0; i < linha ;i++)
    {
        total += mat[i][func];
    }

    return total;
}

int mesmaior(int linha, int coluna, float mat[linha][coluna])
{
    int i, mes;
    float maior = 0;

    for (i = 0; i < linha; i++)
    {     
        if(maior < totalmes(linha, coluna, mat, i))
        {
            maior = totalmes(linha, coluna, mat, i);
            mes = i;
        }          
    }

    return mes + 1;
}

int funcmenos(int linha, int coluna, float mat[linha][coluna])
{
    int j, func;
    float menos = 10000000;

    for (j = 0; j < coluna; j++)
    {     
        if(menos > funcano(linha, coluna, mat, j))
        {
            menos = funcano(linha, coluna, mat, j);
            func = j;
        }          
    }
    return func + 1;
}