#include <stdio.h>

int escreve(char nomeArq[]);

int main()
{
    char nomeArq[30];
    
    printf ("Nome do Arquivo: ");
    gets (nomeArq);
    
    if (escreve(nomeArq) == 1)
    {
        printf("\nArquivo %s criado com sucesso.", nomeArq);
    }
    else
    {
        printf("\nERRO: arquivo não aberto.");
    }
    
}


int escreve(char nomeArq[])
{
    int i;
    File *arq;

    arq = fopen(nomeArq,"w");

    if(arq == NULL) //Ou (!arq)
    {
        return 0;
    }
    else
    {
        for(i=1;i<=1000;i++)
        {
            fprintf(arq, "%d\n", i);
        }

        fclose (arq);
        return 1;
    }
}