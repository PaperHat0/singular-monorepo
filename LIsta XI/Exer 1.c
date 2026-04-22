/*
Questão 01:
Desenvolver uma função que, dado um arquivo
texto, verifique o número de caracteres no
mesmo.*/

#include <stdio.h>

int contagem(char Nome[]);

int main()
{
    char Nome[30];
    int resp;
    
    printf("Digite o nome do arquivo: ");
    gets (Nome);

    resp = contagem(Nome);

    switch (resp)
    {
    case -1:
        printf("\nERRO: arquivo %s não aberto.", Nome);
        break;

    case 0:
        printf ("\n\nO arquivo %s esta vazio!", Nome);
        break;
    
    default:
        printf("Numero de caracteres no arquivo: %d", resp);
        break;
    }
}

int contagem(char Nome[])
{
    FILE *arq;
    int cont = 0;
    char ch;

    arq = fopen(Nome,"r");

    if(arq == NULL)
    {
        fclose(arq);
        return -1;
    }
    else
    {
        while(fscanf(arq,"%c", &ch) != EOF)
        {
            cont++;
        }
        fclose(arq);
        return cont;
    }
}