#ifndef PRODUTO_H
#define PRODUTO_H

#include "Unidade.h"

typedef struct produto tProd;

tProd* pro_cria(char identi[], char codBar[], float preco, int quant, int dia, int mes, int ano, int lote);

void pro_libera(tProd* p);

void pro_exibe(tProd* p1);

void pro_ehSemelhante(tProd* p1, tProd* p2);

void pro_reajuste(tProd* p1, float reaj);

void pro_get(tUni* p, int* dia, int* mes, int* ano, int* lote);

void pro_set(tUni* p, int dia, int mes, int ano, int lote);

char* pro_getProduto(tProd* p);

void pro_igual(tProd* p1, tProd* p2);

#endif