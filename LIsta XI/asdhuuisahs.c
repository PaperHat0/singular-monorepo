/* 
   FAETERJ-Rio
   Fundamentos de Programação - FPR - Manhã
   Professor Leonardo Vianna
   Data: 05/11/2025
   
   Lista de Exercícios XI (Arquivos)
   
   Questão 06:
   Desenvolver uma função que, dados dois arquivos textos arqA e 
   arqB, crie um novo arquivo arqC, considerando que:

	- arqA e arqB contém números reais, um por linha, ordenados 
	  crescentemente e sem repetição no arquivo; 
	- arqC deve conter todos os números dos dois arquivos originais;
	- Assim como arqA e arqB, arqC também não possuirá repetições 
      de elementos e estes deverão estar ordenados de forma 
	  crescente.
*/

//importação de bibliotecas
#include <stdio.h>
#include <limits.h>

//protótipos das funções
int uniao (char nomeArqA[], char nomeArqB[], char nomeArqC[]);

//main
void main ()
{
	//declaração de variáveis
	char nomeArquivoA[30], nomeArquivoB[30], nomeArquivoC[30];
	int resp;
	
	//lendo os nomes dos arquivos
	printf ("Arquivo A: ");
	fflush (stdin);
	gets (nomeArquivoA);
	
	printf ("Arquivo B: ");
	fflush (stdin);
	gets (nomeArquivoB);
	
	printf ("Arquivo C: ");
	fflush (stdin);
	gets (nomeArquivoC);
			
	//chamando a função
	resp = uniao (nomeArquivoA, nomeArquivoB, nomeArquivoC);
	
	//exibindo o resultado
	if (resp == 1)
	{
		printf ("\n\nArquivo %s gerado com sucesso!", nomeArquivoC);
	}
	else
	{
		printf ("\n\nErro na abertura dos arquivos!");
	}
}

//implementação das funções
int uniao (char nomeArqA[], char nomeArqB[], char nomeArqC[])
{
	//declaração de arquivos
	FILE *arqA, *arqB, *arqC;
	int statusA, statusB, numeroA, numeroB;//, escrito = INT_MIN;
	
	//abrindo os arquivos
	arqA = fopen (nomeArqA, "r");
	arqB = fopen (nomeArqB, "r");
	arqC = fopen (nomeArqC, "w");
	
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