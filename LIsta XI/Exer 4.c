/*
Questão 04:
Desenvolver uma função que, dado um arquivo
texto contendo números, determine se estes
encontram-se ordenados crescentemente.*/

#include <stdio.h>

int cres(char Nome[]);

int main()
{
    char Nome[30];
    char encontre;
    int resp;
    
    printf("Digite o nome do arquivo: ");
    gets (Nome);

    printf("Digite o caracter a ser encontrado: ");
    scanf("%c", &encontre);

    resp = cres(Nome, encontre);

    switch (resp)
    {
        case -1:
            printf("\nERRO: arquivo %s não aberto.\n", Nome);
            break;

        case 0:
            printf ("\n\nEsse Arquivo NÃO é Ordenado de maneira crescente.\n");
            break;
    
        default:
            printf("\n\nEsse Arquivo é Ordenado de maneira crescente.\n");
            break;
    }
}

int cres(char Nome[], char x)
{
    FILE *arq;
    int atual, anterior;


    arq = fopen(Nome,"r");

    if(arq == NULL)
    {
        fclose(arq);
        return -1;
    }
    else
    {
        if(fscanf(arq, "%d", &anterior) == EOF)
        {
            fclose(arq);
            return 0;
        }


        while(fscanf(arq,"%d", &atual) != EOF)
        {
            if(atual < anterior)
            {
                fclose(arq);
                return 0;
            }    

            anterior = atual;
        }
        fclose(arq);
        return 1;
    }
}