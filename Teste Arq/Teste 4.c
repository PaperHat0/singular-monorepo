#include <stdio.h>

int CopArq(char nomeArq[], char ArqCop[]);

int main()
{
    char nomeArq[30];
    char ArqCop[30];

    printf("Nome do Arquivo de origem: ");
    gets (nomeArq);

    printf("Nome do Arquivo copia: ");
    gets (ArqCop);

    if(CopArq(nomeArq, ArqCop) == 1)
    {
        printf("\nArquivo copiado com sucesso.");
    }
    else
    {
        printf("\nERRO: arquivo não aberto.");
    }
}


int CopArq(char nomeArq[], char ArqCop[])
{
    char ch;
    FILE *arq;
    FILE *arqC;

    arq = fopen(nomeArq,"r");
    arqC = fopen(ArqCop,"w");

    if((arq == NULL) || (arqC == NULL))
    {
        fclose(arq);
        fclose(arqC);
        return 0;
    }
    else
    {
        while(fscanf(arq,"%c", &ch) != EOF)
        {
            fprintf(arqC, "%c", ch);
        }

        fclose (arq);
        fclose (arqC);
        return 1;
    }

}