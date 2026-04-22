#include <stdio.h>

int escreveN(char nomeArq[], int n);

int main()
{
    char nomeArq[30];
    int numero;

    printf("Nome do Arquivo: ");
    gets (nomeArq);

    printf("Numero: ");
    scanf("%d", &numero);

    if(escreveN(nomeArq ,numero) == 1)
    {
        printf("\nArquivo %s criado com sucesso.", nomeArq);
    }
    else
    {
        printf("\nERRO: arquivo não aberto.");
    }
}


int escreveN(char nomeArq[], int n)
{
    int i;
    FILE *arq;

    arq = fopen(nomeArq,"a");

    if(arq == NULL)
    {
        return 0;
    }
    else
    {
        for(i=1;i<=n;i++)
        {
            fprintf(arq, "%d\n", i);
        }

        fclose (arq);
        return 1;
    }

}