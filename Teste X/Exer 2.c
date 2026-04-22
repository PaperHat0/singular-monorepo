/******************************************************************************
Questão 02:
Suponha a existência de um vetor de tamanho
TAM, cada posição armazenando o nome da
pessoa e a sua data de aniversário
(representada por um struct do tipo TData,
contendo os campos dia e mes). Pede-se o
desenvolvimento das seguintes funções:

 Determinar a quantidade de pessoas que
fazem aniversário no mês M;

 Exibir os nomes de todas pessoas que fazem
aniversário entre as datas d1 e d2, ambas
do tipo TData.


*******************************************************************************/
#include <stdio.h>
#include <string.h>

typedef struct
{
    int dia;
    int mes;
}TData;

typedef struct
{
    char nome[30];
    TData data;
}Pessoa;

int aniversario(int M, int TAM, Pessoa people[])
{
    int i, resp = 0;

    for(i = 0; i < TAM; i++)
    {
        if(people[i].data.mes == M)
        {
            resp++;
        }
    }

    return resp;
}

void exibirAniversariantes (Pessoa people[], int quant, TData d1, TData d2)
{
	//declaração de variáveis
	int i;
	
	//percorrendo o vetor
	for (i=0;i<quant;i++)
	{
		if (fun2 (people[i].data, d1, d2) == 1)
		{
			exibirPessoa (vetPessoas[i]);
		}
	}
}

void fun2(TData data, TData d1, TData d2)
{

    if((data.mes > d1.mes) && (data.mes < d2.mes))
    {
        return 1;
    }

    if((data.mes == d1.mes) && (data.dia >= d1.dia))
    {
        return 1;
    }

    if((data.mes > d2.mes) && (data.dia <= d1.dia))
    {
        return 1;
    }

    return 0;
}

int main()
{
    int TAM = 5;
    struct TData pessoa[TAM];
    
    
}