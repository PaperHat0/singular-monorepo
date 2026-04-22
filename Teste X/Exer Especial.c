/******************************************************************************

Considerando a existência de um vetor, onde cada posição armazena os seguintes dados: nome do aluno, código da
disciplina, nota na AV1 e nota na AV2, pede-se o desenvolvimento de uma função que, dado um vetor nos moldes do
descrito, crie (e retorne) um outro vetor com os seguintes dados em cada posição: código da disciplina, status
(Aprovado, Reprovado ou Em AVF) e a quantidade de alunos nesta situação.

*******************************************************************************/
#include <stdio.h>
#include <string.h>

typedef struct 
{
    char nome[30];
    char situacao[30];
    int quantAlunos;

}TDisciplina;


typedef struct
{
    char nome[30];
    char disciplina[4];
    float av1;
    float av2;
 
}TAluno;

void inicializarAlunos (TAluno alunos[], int tamanho);
void exibirDisciplinas (TDisciplina vetDisciplinas[], int tamanho);
void prenchi (TAluno alunos[], int tamanho1, TDisciplina vetDisciplinas[], int *tamanho2);

int main()
{
    //declaração de variáveis
	TAluno alunos[10];
	TDisciplina vetDisciplinas[10];	 
	int quantDisciplinas = 0;
	int tamanho1 = 10;
		 
	//inicializando o vetor de alunos
	inicializarAlunos (alunos, tamanho1);
	
	//chamando a função e retornando o vetor vetDisciplinas preenchido
	prenchi (alunos, tamanho1, vetDisciplinas, &quantDisciplinas);

	
	//exibindo o vetor VetDisciplinas
	exibirDisciplinas (vetDisciplinas, quantDisciplinas);

}

void inicializarAlunos (TAluno alunos[], int tamanho)
{
	//posicao 0
	strcpy (alunos[0].nome, "JOAO");
	strcpy (alunos[0].disciplina, "FAC");
	alunos[0].av1 = 10.0;
	alunos[0].av2 = 8.0;
	
	//posicao 1
	strcpy (alunos[1].nome, "PEDRO");
	strcpy (alunos[1].disciplina, "ESD");
	alunos[1].av1 = 6.0;
	alunos[1].av2 = 7.0;
	
	//posicao 2
	strcpy (alunos[2].nome, "MARIA");
	strcpy (alunos[2].disciplina, "FPR");
	alunos[2].av1 = 10.0;
	alunos[2].av2 = 5.0;
	
	//posicao 3
	strcpy (alunos[3].nome, "ANA");
	strcpy (alunos[3].disciplina, "FAC");
	alunos[3].av1 = 8.0;
	alunos[3].av2 = 3.0;
	
	//posicao 4
	strcpy (alunos[4].nome, "CARLOS");
	strcpy (alunos[4].disciplina, "FAC");
	alunos[4].av1 = 7.0;
	alunos[4].av2 = 7.0;
	
	//posicao 5
	strcpy (alunos[5].nome, "PAULO");
	strcpy (alunos[5].disciplina, "FPR");
	alunos[5].av1 = 5.0;
	alunos[5].av2 = 2.0;
	
	//posicao 6
	strcpy (alunos[6].nome, "KATIA");
	strcpy (alunos[6].disciplina, "ESD");
	alunos[6].av1 = 5.0;
	alunos[6].av2 = 9.0;
	
	//posicao 7
	strcpy (alunos[7].nome, "SILVIA");
	strcpy (alunos[7].disciplina, "FAC");
	alunos[7].av1 = 2.0;
	alunos[7].av2 = 4.0;
	
	//posicao 8
	strcpy (alunos[8].nome, "GLORIA");
	strcpy (alunos[8].disciplina, "FPR");
	alunos[8].av1 = 4.0;
	alunos[8].av2 = 1.0;
	
	//posicao 9
	strcpy (alunos[9].nome, "ANTONIO");
	strcpy (alunos[9].disciplina, "ESD");
	alunos[9].av1 = 3.0;
	alunos[9].av2 = 4.0;
}

void exibirDisciplinas (TDisciplina vetDisciplinas[], int tamanho)
{
	int i;
	
	for (i=0;i<tamanho;i++)
	{
		printf ("Disciplina: %s\n", vetDisciplinas[i].nome);
		printf ("Situacao: %s\n", vetDisciplinas[i].situacao);
		printf ("Quantidade de alunos: %d\n\n", vetDisciplinas[i].quantAlunos);
	}
}

void prenchi (TAluno alunos[], int tamanho1, TDisciplina vetDisciplinas[], int *tamanho2)
{
	int i, j, encontrado;
	float media;
	char status[10];

    for(i = 0; i < tamanho1; i++)
    {
        media = (alunos[i].av1 + alunos[i].av2)/2.0;

		if(media >= 6)
		{
			strcpy(status, "aprovado");
		}
		else
		{
			if(media >= 4)
			{
				strcpy(status, "em AVF");
			}
			else
			{
				strcpy(status, "reprovado");
			}
		}

		encontrado = 0;
		for(j = 0; j < *tamanho2;j++)
		{
			if((strcmp(vetDisciplinas[j].nome, alunos[i].disciplina) == 0) && (strcmp(vetDisciplinas[j].situacao, status) == 0))
			{
				vetDisciplinas[j].quantAlunos++;
				encontrado = 1;
				break;
			}
		}

		if(!encontrado)
		{
			if(*tamanho2 < tamanho1)
			{
				strcpy(vetDisciplinas[*tamanho2].nome, alunos[i].disciplina);
				strcpy(vetDisciplinas[*tamanho2].situacao, status);
				vetDisciplinas[*tamanho2].quantAlunos = 1;
				(*tamanho2)++;
			}
			else
			{
				printf("Aviso: Limite de Resultados Atingido.\n");
				break;
			}
		}

    }
}


