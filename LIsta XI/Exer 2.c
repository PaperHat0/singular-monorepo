/*
Questão 02:
Desenvolver uma função que, dado um arquivo
texto, verifique o número de vezes que um
determinado caracter aparece no arquivo.*/

#include <stdio.h>

int find(char Nome[], char x);

int main()
{
    char Nome[30];
    char encontre;
    int resp;
    
    printf("Digite o nome do arquivo: ");
    gets (Nome);

    printf("Digite o caracter a ser encontrado: ");
    fflush(stdin);
    scanf("%c", &encontre);

    resp = find(Nome, encontre);

    switch (resp)
    {
        case -1:
            printf("\nERRO: arquivo %s não aberto.", Nome);
            break;

        case 0:
            printf ("\n\nO caractere %c não foi encontrado!", encontre);
            break;
    
        default:
            printf("Numero de caracteres no arquivo: %d", resp);
            break;
    }
}

int find(char Nome[], char x)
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
            if(ch == x)
            {
                cont++;
            }    
        }
    }
    fclose(arq);
    return cont;
    
}