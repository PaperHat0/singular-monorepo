#include <stdio.h>

int LerArq(char nomeArq[]);

int main()
{
    char nomeArq[30];

    printf("Nome do Arquivo: ");
    gets (nomeArq);

    if(LerArq(nomeArq) == 0)
    {
        printf("\nERRO: arquivo não aberto.");
    }
}


int LerArq(char nomeArq[])
{
    char ch;
    FILE *arq;

    arq = fopen(nomeArq,"r");

    if(arq == NULL)
    {
        return 0;
    }
    else
    {
        while(fscanf(arq,"%c", &ch) != EOF)
        {
            printf("%c", ch);
        }

        fclose (arq);
        return 1;
    }

}