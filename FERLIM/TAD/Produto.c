#include "Produto.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct produto {
    char identi[30];
    char codBar[30];
    float preco;
    int quant;
    tUni** unidades;
};

tProd* pro_cria(char identi[], char codBar[], float preco, int quant, int dia, int mes, int ano, int lote)
{
    tProd* p = (tProd*)malloc(sizeof(struct produto));

    if (strlen(p->identi) > 0)
    {
        strcpy(p->identi, identi);
    }
    else{
        strcpy(p->identi, "Produto");
    }

    if (strlen(p->codBar) > 0)
    {
        strcpy(p->codBar, identi);
    }
    else{
        strcpy(p->codBar, "");
    }

    p->preco = preco;
    p->quant = quant;

    p->unidades = (tUni*)malloc(p->quant * sizeof(tUni*));

    for (int i = 0; i < p->quant; i++)
    {
        p->unidades[i] = uni_cria(dia, mes, ano, lote);
    }
    


}
void pro_libera(tProd* p)
{
    for (int i = 0; i < p->quant; i++)
    {
        uni_libera(p->unidades[i]);
    }
    free(p);
}

void pro_exibe(tProd* p1)
{
    printf("Produto: %s | Código: %s | Preço: %.2f | Quantidade: %d\n", p1->identi, p1->codBar, p1->preco, p1->quant);
    for (int i = 0; i < p1->quant; i++)
    {
        printf("Unidade: %d", i + 1);
        uni_exibe(p1->unidades[i]);
    }
    

}

void pro_ehSemelhante(tProd* p1, tProd* p2)
{
    if(strcmp(p1->identi, p2->identi) == 0)
    {
        printf("Esses nomes são iguais.");
    }
    else
    {
        printf("Esses nomes NÃO são iguais.");
    }
}

void pro_reajuste(tProd* p1, float reaj)
{
    p1->preco *= p1->preco * (reaj/100);
}

void pro_get(tUni* p, int* dia, int* mes, int* ano, int* lote);

void pro_set(tUni* p, int dia, int mes, int ano, int lote);

char* pro_getProduto(tProd* p)
{
    char* resul = (char*)malloc(100);
    sprintf(resul, "Prod: %s | Cod: %s | Quant: %d", p->identi, p->codBar, p->quant);
    return resul;
}

void pro_igual(tProd* p1, tProd* p2)
{
    if (strcmp(p1->codBar, p2->codBar) == 0)
    {
        printf("Produtos sao iguais (mesmo codigo de barras).\n");
    }    
}