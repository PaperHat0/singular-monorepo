#ifndef UNIDADE_H
#define UNIDADE_H

#include "Data.h"
// Representação do TAD: Unidade
//-----------
// Interface
//-----------

typedef struct unidade tUni;

/* Funções exportadas */
/* Funçao cria - Aloca e retorna uma data dia/mês/ano */
tUni* uni_cria(int dia, int mes, int ano, int lote);

void uni_libera(tUni* p);

/* Função Libera a memória de uma Data criada */
void uni_get(tUni* p, int* dia, int* mes, int* ano, int* lote);

/* Função atribui - Atribui novos valores á Data */
void uni_set(tUni* p, int dia, int mes, int ano, int lote);

int uni_idade(tUni* p, tData* alvo);

/* Função Exibe e Escreve na tela a data  no formato dd/mm/aaaa */
void uni_exibe(tUni* p1);

/* Função getData - Retorna uma string com os valores da data no formato dd/mm/aaaa*/
char* uni_getUnidade(tUni* p);

/* DIFERENÇA EM DIAS ENTRE DUAS DATAS*/
int uni_menor(tUni* p1, tUni* p2, tData* data);

#endif