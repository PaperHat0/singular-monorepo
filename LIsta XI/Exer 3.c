/*
Questão 03:
Desenvolver uma função que, dado um arquivo
texto, verifique o número de letras existentes
no mesmo (entendendo que no arquivo podem
existir letras, algarismos e símbolos).*/

#include <stdio.h>

int cont(char Nome[]);

int main()
{
    char Nome[30];
    int resp;
    
    printf("Digite o nome do arquivo: ");
    gets (Nome);

    resp = cont(Nome);

    switch (resp)
    {
        case -1:
            printf("\nERRO: arquivo %s não aberto.", Nome);
            break;

        case 0:
            printf ("\n\nNão foram encontradas letras no arquivo %s!", Nome);
            break;
    
        default:
            printf("Foram encontradas %i letras no arquivo %s", resp, Nome);
            break;
    }
}

int cont(char Nome[])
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
            ch = toupper(ch);
            if((ch >= 'A') && (ch <= 'Z'))
            {
                cont++;
            }    
        }
        fclose(arq);
        return cont;
    }
    
    
}