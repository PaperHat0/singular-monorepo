//--------------
// Implementação
//--------------

#include "Unidade.h"
#include <stdlib.h>
#include <stdio.h>

struct unidade {
    tData* fabri;
    int lote;
};



tUni* uni_cria(int dia, int mes, int ano, int lote) {

    tUni* un = (tUni*)malloc(sizeof(struct unidade));
    un->fabri = dta_cria(dia, mes, ano);
    un->lote = lote;
    return un;
}

/* Função Libera a memória de uma Data criada */
void uni_libera(tUni* p) {
    dta_libera(p->fabri);
    free(p);
}

/* Função acessa - Retorna os valores de uma Data */
void uni_get(tUni* p, int* dia, int* mes, int* ano, int* lote) {
    dta_acessa(p->fabri, dia, mes, ano);
    *lote = p->lote;

}

/* Função atribui - Atribui novos valores a Data */
void uni_set(tUni* p, int dia, int mes, int ano, int lote)
{
    dta_atribui(p->fabri, dia, mes, ano);
    p->lote = lote;
}


/* Função Exibe e Escreve na tela a data  no formato dd/mm/aaaa */
void uni_exibe(tUni* p) {
    
    dta_exibe(p->fabri);
    printf("Lote: %d\n", p->lote);
}

int uni_idade(tUni* p, tData* alvo)
{
    return dta_diferenca(p->fabri, alvo);
}

char* uni_getUnidade(tUni* p){
    char* str = dta_getData(p->fabri);
    char* resul = (char*)malloc(60);
    sprintf(resul, "Unidade - Fab: %s | Lote: %d", str, p->lote);
    free(str); 
    return resul;
}

int uni_menor(tUni* p1, tUni* p2, tData* data)
{
    int idade1 = dta_diferenca(p1->fabri, data);
    int idade2 = dta_diferenca(p2->fabri, data);

    if (idade1 < idade2)
    {
        return 1;
    }
    if (idade1 > idade2)
    {
        return 0;
    }

    return (p1->lote < p2->lote);
}



