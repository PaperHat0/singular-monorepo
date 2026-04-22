/******************************************************************************
Questão 03:
Considere a existência de um vetor de structs
com quant posições, onde cada uma destas
armazena os seguintes dados sobre os
funcionários de uma empresa: matricula (int),
nome (string), gênero (char) e salário (float).
Pede-se uma função que, dado um gênero,
desloque todos os funcionários deste gênero
para o início do vetor (e, consequentemente, os
funcionários do outro gênero ficarão ao final do
conjunto).

*******************************************************************************/
#include <stdio.h>
#include <string.h>

typedef struct
{
    int matricula;
    char nome[30];
    char genero;
    float salario;
}func;

void ord(char gen, int quant, struct func pessoa[quant])
{
    int i = 0, j =  quant - 1;
    struct func aux;

    while (i < j)
    {
        if(pessoa[i] == gen)
        {
            i++;
        }
        else
        {
            if(pessoa[j] != gen)
            {
                j--:
            }
            else
            {
                aux = pessoa[i];
                pessoa[i] = pessoa[j];
                pessoa[j] = aux;

                i++;
                j--;
            }
        }

    }
}

int main()
{
    int quant = 5;
    struct func pessoa[quant];
    
    
}