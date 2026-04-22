/******************************************************************************

Considere a existência de um vetor no qual cada posição pode armazenar o nome do aluno,
as notas de AV1 e AV2, sua média e a situação (aprovado, reprovado ou em AVF). Pede-se:

A declaração do vetor, assim como de todos os tipos de dados necessários, caso
existam;

Uma função que leia os dados de todos os alunos da turma;

Uma função que calcule a média de cada aluno (e a armazene no vetor), assim como a
sua situação;

Uma função que, dado um número inteiro (1-aprovado;2-reprovado;3-em AVF), exiba
todos os alunos que estão nesta situação.

*******************************************************************************/
#include <stdio.h>
#include <string.h>

typedef struct
{
    char nome[30];
    float AV1;
    float AV2;
    float media;
    char situacao[20];
 
}Aluno;

void leia(Aluno vet[], int quant);
void mediaSitu(Aluno vet[], int quant);
void demo(Aluno vet[], int quant, int resp);

int main()
{
    Aluno vet[5];
    int quant = 5;
    int resp;

    leia(vet, quant);

    mediaSitu(vet, quant);

    printf("Quais os anulos você deseja ver: (1 - Aprovado / 2 - Reprovado / 3 - Em AVF)");
    scanf("%d", &resp);

    demo(vet, quant, resp);

}

void leia(Aluno vet[], int quant)
{
    int i;

    for(i = 0; i < quant; i++)
    {
        printf("Informe o nome do %dº aluno: ", i + 1);
        gets (vet[i].nome);
        printf("Informe a nota de AV1 do %dº aluno: ", i + 1);
        scanf("%f", vet[i].AV1);
        printf("Informe a nota de AV2 do %dº aluno: ", i + 1);
        scanf("%f", vet[i].AV2);
    }
}

void mediaSitu(Aluno vet[], int quant)
{
    int i;

    for(i = 0; i < quant; i++)
    {
        vet[i].media =  (vet[i].AV1 + vet[i].AV2)/2;

        if(vet[i].media >= 6)
        {
            strcpy(vet[i].situacao, "Aprovado");
        }
        else
        {
            if(vet[i].media >= 4)
            {
                strcpy(vet[i].situacao, "Em AVF");
            }
            else
            {
                strcpy(vet[i].situacao, "Reprovado");
            }
        }
    }

}
void demo(Aluno vet[], int quant, int resp)
{
    int i;

    switch (resp)
    {
    case 1:
        for(i = 0; i < quant; i++)
        {
            if(vet[i].situacao == "Aprovado")
            {
                printf("Nome: %s", vet[i].nome);
                printf("AV1: %.1f", vet[i].AV1);
                printf("AV2: %.1f", vet[i].AV2);
                printf("Media: %.1f", vet[i].media);
                printf("Situação: %s", vet[i].situacao);
            }
        }
        break;
    
    case 2:
        for(i = 0; i < quant; i++)
        {
            if(vet[i].situacao == "Reprovado")
            {
                printf("Nome: %s", vet[i].nome);
                printf("AV1: %.1f", vet[i].AV1);
                printf("AV2: %.1f", vet[i].AV2);
                printf("Media: %.1f", vet[i].media);
                printf("Situação: %s", vet[i].situacao);
            }
        }
        break;

    default:
        for(i = 0; i < quant; i++)
        {
            if(vet[i].situacao == "Em AVF")
            {
                printf("Nome: %s", vet[i].nome);
                printf("AV1: %.1f", vet[i].AV1);
                printf("AV2: %.1f", vet[i].AV2);
                printf("Media: %.1f", vet[i].media);
                printf("Situação: %s", vet[i].situacao);
            }
        }
        break;
    }

}