#include <stdio.h>

int CopArq(char nomeArq[], char ArqCop[]);
int remover(char nomeArq[], char ch);

int main()
{
    char nomeArq[30];
    char ch;
    int resp;

    printf("Nome do Arquivo de origem: ");
    gets (nomeArq);

    printf("Caracter a ser removido: ");
    fflush (stdin);
    scanf("%c", &ch);

    resp = remover(nomeArq, ch);

    switch (resp)
    {
    case -1: printf("\nRemoção não realizada!\n");
             break;

    case 0:  printf("\nO caractere %c não existe no arquivo %s!\n", ch, nomeArq);
             break;

    default: printf("\n\nForam realizadas %d remoções de caracter %c.\n\n", resp, ch);
             break;
    }
}

int remover(char nomeArq[], char ch)
{
    FILE *arq, *temp;
    char chara;
    int cont = 0;

    temp = fopen("temp.txt","w");
    arq = fopen(nomeArq,"r");

    if((arq == NULL) || (temp == NULL))
    {
        fclose(arq);
        fclose(temp);
        return -1;
    }
    else
    {
        while(fscanf(arq, "%c",&chara) != EOF)
        {
            if(chara != ch)
            {
                fprintf(temp,"%c", chara);
            }
            else
            {
                cont++;
            }
        }

        fclose(arq);
        fclose(temp);

        CopArq(nomeArq, "temp.txt");
        remove(nomeArq);
        rename("temp.txt", nomeArq);
        return cont;
    }

}



int CopArq(char ArqDestino[], char ArqOrigem[])
{
    char ch;
    FILE *arqD;
    FILE *arqO;

    arqO = fopen(ArqOrigem,"r");
    arqD = fopen(ArqDestino,"w");

    if((arqD == NULL) || (arqO == NULL))
    {
        fclose(arqD);
        fclose(arqO);
        return 0;
    }
    else
    {
        while(fscanf(arqO,"%c", &ch) != EOF)
        {
            fprintf(arqD, "%c", ch);
        }

        fclose (arqO);
        fclose (arqD);
        
        return 1;
    }

}