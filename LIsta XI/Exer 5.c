/*
Questão 05:
Faça uma função que, dado um arquivo A
contendo números reais, um por linha, crie um
novo arquivo B contendo os mesmos
elementos de A, porém ordenados
decrescentemente e sem repetição.*/

#include <stdio.h>
#include <limits.h>

int dupli(char Nome[], char Cop[]);
int buscamaior(char Nome[], int *maior, int limite);

int main()
{
    char Nome[30];
    char Cop[30];
    int resp;
    
    printf("Digite o nome do arquivo: ");
    gets (Nome);

    printf("Digite o nome da copia: ");
    fflush(stdin);
    gets (Cop);

    resp = dupli(Nome, Cop);

    if (resp == 0)
    {
        printf("\n\nERRO: arquivo não aberto.\n");
    }
    else
    {
        printf("\n\nArquivo %S gerado com sucesso.\n", Cop);
    }
}

int dupli(char Nome[], char Cop[])
{
    FILE *arqCOP;
    int maior, limite = INT_MAX;

    arqCOP = fopen(Cop,"w");

    if(arqCOP == NULL)
    {
        fclose(arqCOP);
        return 0;
    }
    else
    {
        while(buscamaior(Nome, &maior, limite) != 0)
        {
            fprintf(arqCOP, "%d\n", maior);
            limite = maior;
        }
    }
    fclose(arqCOP);
    return cont;
    
}

int buscamaior(char Nome[], int *maior, int limite)
{
    FILE *arq;
    int numero, atualizou;

    arq = fopen(Nome,"r");
    if(arq == NULL)
    {
        return -1;
    }
    else
    {
        *maior = INT_MIN;

        while(fscanf(arq,"%d", &numero) != EOF)
        {
            if((numero < limite) && (numero > *maior))
            {
                *maior = numero;

                atualizou = 1;
            }
        }
        fclose(arq);
        return atualizou;
    }
}
