/*
Questão 06:
Desenvolver uma função que, dados dois arquivos 
textos arqA e arqB, crie um novo arquivo arqC, considerando que:

 arqA e arqB contém números reais, um por linha, ordenados crescentemente 
e sem repetição no arquivo;

 arqC deve conter todos os números
dos dois arquivos originais;

 Assim como arqA e arqB, arqC também não possuirá 
repetições de elementos e estes deverão estar
ordenados de forma crescente.*/

#include <stdio.h>
#include <limits.h>

int novoArq(char NomeA[], char NomeB[], char NomeC[]);

int main()
{
    char nomeA[30];
    char nomeB[30];
    char nomeC[30];
    int resp;

    printf("Digite o nome do primeiro arquivo: ");
    fflush(stdin);
    gets(nomeA);

    printf("Digite o nome do segundo arquivo: ");
    fflush(stdin);
    gets(nomeB);

    printf("Digite o nome do arquivo a ser criado: ");
    fflush(stdin);
    gets(nomeC);

    resp = novoArq(nomeA, nomeB, nomeC);

    if(resp == 0)
    {
        printf("\n\nERRO: Arquivos não abertos.\n\n");
    }
    else
    {
        printf("\n\nArquivo copiado com sucesso.\n\n");
    }


}

int novoArq(char NomeA[], char NomeB[], char NomeC[])
{
 	//declaração de arquivos
	FILE *arqA, *arqB, *arqC;
	int statusA, statusB, numeroA, numeroB;//, escrito = INT_MIN;
	
	//abrindo os arquivos
	arqA = fopen (NomeA, "r");
	arqB = fopen (NomeB, "r");
	arqC = fopen (NomeC, "w");
	
	//verificando se houve erro na abertura
	if (!arqA || !arqB || !arqC)
	{
		fclose (arqA);
		fclose (arqB);
		fclose (arqC);
		
		return 0;
	}
	else
	{
		//lendo os primeiros valores dos arquivos
		statusA = fscanf (arqA, "%d", &numeroA);
		statusB = fscanf (arqB, "%d", &numeroB);
		
		//enquanto existirem números nos dois arquivos
		while ((statusA != EOF) && (statusB != EOF))
		{
			if (numeroA < numeroB)
			{
				//if (numeroA > escrito)
				//{
					fprintf (arqC, "%d\n", numeroA);
				//	escrito = numeroA;
				//}
				statusA = fscanf (arqA, "%d", &numeroA);
			}
			else
			{
				if (numeroB < numeroA)
				{
					//if (numeroB > escrito)
					//{
						fprintf (arqC, "%d\n", numeroB);
					//	escrito = numeroB;
					//}
					statusB = fscanf (arqB, "%d", &numeroB);
				}
				else
				{
					//if (numeroB > escrito)
					//{
						fprintf (arqC, "%d\n", numeroB);
					//	escrito = numeroB;
					//}
					statusB = fscanf (arqB, "%d", &numeroB);
					statusA = fscanf (arqA, "%d", &numeroA);
				}
			}
		}
		
		//caso ainda existam elementos em B, copiá-los para C
		if (statusA == EOF)
		{
			fprintf (arqC, "%d\n", numeroB);
			
			while (fscanf (arqB, "%d", &numeroB) != EOF)
			{
				fprintf (arqC, "%d\n", numeroB);
			}
		}
		
		//caso ainda existam elementos em A, copiá-los para C
		if (statusB == EOF)
		{
			fprintf (arqC, "%d\n", numeroA);
			
			while (fscanf (arqA, "%d", &numeroA) != EOF)
			{
				fprintf (arqC, "%d\n", numeroA);
			}
		}
		
		//fechando os arquivos
		fclose (arqA);
		fclose (arqB);
		fclose (arqC);
		
		return 1;
	}
}