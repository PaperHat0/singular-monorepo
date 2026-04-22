/******************************************************************************
Questão 01:
Uma loja de automóveis mantém os carros à
venda sob a forma de um vetor de structs
contendo as seguintes informações, para cada
veículo: placa, modelo, marca, cor,
quilometragem, ano modelo/fabricação (deve
ser um struct), valor e tipo (usado ou 0 km,
conforme o valor do campo quilometragem).
Pede-se a declaração de uma variável que
represente o estoque de veículos da loja,
incluindo todas as declarações de tipos que
possam ser necessárias.

Além disso, implementar as seguintes funções:

i. Exibir todos os carros do modelo m, ano de
fabricação entre a1 e a2 (inclusive), com
valor não superior a x reais;

ii. Reajustar os valores de todos os carros 0
km, considerando um aumento de p %;

iii. Retirar do estoque um determinado veículo,
dada a sua placa.

*******************************************************************************/
#include <stdio.h>
#include <string.h>

typedef struct 
{
    int modelo;
    int fabricacao;
} fabri;

typedef struct
{
    int placa; 
    char modelo[20];
    char marca[20];
    char cor[20];
    float quilometragem;
    struct fabri ano;
    float valor;
    char tipo[5]
} car;


void ExibirCarrosPorMod (car vet[], int quant, char m[], int a1, int a2, float x);
void Reajuste (car vet[], int quant);
void RetirarVeiculo (car vet[], int quant, char placa[]);


int main()
{
    struct car a1[10];
    int i, ano1 = 2000, ano2 = 2005;
    float x = 10500;
    float p = 10;

    for(i = 0; i < 10; i++)
    {
        a1[i].placa = 123 + i;
        strcpy(a1[i].modelo, "Traço");
        strcpy(a1[i].marca, "Honda");
        strcpy(a1[i].cor, "Preto");
        a1[i].quilometragem = 0 + i;
        a1[i].ano = 2000 + i;
        a1[i].valor = 10000 + i * 10;

        if(a1[i].quilometragem == 0)
        {
            strcpy(a1[i].tipo, "0 km.");
        }
        else
        {
            strcpy(a1[i].tipo, "Usado.");
        }
    }

    }
}

void ExibirCarrosPorMod (car vet[], int quant, char m[], int a1, int a2, float x)
{

    for(i = 0; i < quant; i++)
    {
        if(strcmp (vet[i].modelo, m) == 0)
        {
            if((vet[i].ano.fabricacao >= ano1) && (a1[i].ano.fabricacao <= ano2))
            {
                if(vet[i].valor <= x)
                {
                    printf("Placa: %c", a1[i].placa);
                    printf("Modelo: %s", a1[i].modelo);
                    printf("Marca: %s", a1[i].marca);
                    printf("Cor: %s", a1[i].cor);
                    printf("Quilometragem: %.1f", a1[i].quilometragem);
                    printf("Ano: %c", a1[i].ano);
                    printf("Placa: R$%.2f", a1[i].valor);
                    printf("Tipo: %s", a1[i].tipo);
                }
            }
        }
}
void Reajuste (car vet[], int quant, float valor)
{
    int i;

    for(i=0;i<quant;i++)
    {
        if(vet[i].quilometragem == 0)
        {
            vet[i].valor += vet[i].valor * (p/100);
        }
    }    

}
int RetirarVeiculo (car vet[], int *quant, char placa[])
{
    int i;

    for(i=0;i<*quant;i++)
    {
        if(strcmp(vet[i].placa, placa) == 0)
        {
            for(j = i; j < *quant - 1; j++)
            {
                vet[j] = vet[j + 1] 
            }
            (*quant)--;
            return 1;
        }
    }

}
