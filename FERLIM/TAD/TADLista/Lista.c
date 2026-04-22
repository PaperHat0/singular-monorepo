#include "Lista.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
/* Em seguida, um tipo para a lista */ 
struct tipo_lista 
{ 
    int* vnos; 
    int qtnos; 
    int maximo; 
    int ehclassificada; // 1: classificada 0: não classificada 
    int temrepeticao; // 1: com repetição 0: sem repetição 
}; 


int busca_des_srep(tLista *pl, int chave, int *pos);
int busca_bin(tLista *pl, int chave, int *pos);
int retira_varios(tLista * pl, int no);
void encontra_posInicEqt(tLista *pl, int *posRet, int *qt, int valor);
void chegaparacaMC(tLista *pl, int posRet, int qt);
void chegaparalaMC(tLista *pl, int pos);

/*cria lista vazia*/ 
tLista * lista_cria_vazia(int maximo,int classif, int repet) {
    tLista *pl = (tLista*) malloc(sizeof(tLista));
	pl->vnos=(int*)malloc (sizeof(int)* maximo);
	pl->qtnos = 0; 
    pl->maximo= maximo; 
    pl->ehclassificada=classif; 
    pl->temrepeticao=repet; 
    return pl;
} 
//lista está vazia? 
int lista_vazia( const tLista *pl){ 
    return ( pl->qtnos == 0); 
}
//lista está cheia? 
int lista_cheia( const tLista *pl){ 
    return ( pl->qtnos == pl->maximo); 
} 
//lista com repetição? 
int lista_repet( const tLista *pl){ 
    return ( pl->temrepeticao == 1); 
} 
//lista classificada? 
int lista_classif( const tLista *pl){ 
    return ( pl->ehclassificada == 1); 
} 
//percorre a lista 
void lista_percorre(const tLista *pl) { 
    int i; 
    for(i = 0; i < pl->qtnos; i++) 
        printf("\n%d ", pl->vnos[i]); 
} 

int lista_inclui(tLista *pl, int novo){
    
    int posNovo,achou;
    
    if (lista_cheia(pl)){
        return 0;  // não pode incluir pq tá cheio
    }
    
    if (!lista_classif(pl)){
        if (!lista_repet(pl) && busca_des_srep(pl,novo,&posNovo)){
            return -1; //não pode incluir pq já existe
        }    
        posNovo=pl->qtnos;
    }
    else{
        
        achou=busca_bin(pl,novo, &posNovo);
        
        if  (achou   && !lista_repet(pl)){
            return -1; //não pode incluir pq já existe
        }
        
        chegaparalaMC(pl, posNovo);
    }
    
    pl->vnos[posNovo]=novo;
    pl->qtnos++;
    return 1; // inclusão correta
       
}

int lista_exclui(tLista*pl,int no){
    
    int posRet, achou, qt=1;
    
    if (lista_vazia(pl))
        return 0;

    if (lista_repet(pl) && !lista_classif(pl))
        //return 1;
        return retira_varios(pl,no);
        
    if(lista_classif(pl))
        achou=busca_bin(pl,no, &posRet);
    else
        achou=busca_des_srep(pl,no,&posRet);
        
    if (!achou)
        return -1; // exclusão de inexistente
    
    if (lista_repet(pl)){
 
        encontra_posInicEqt(pl,&posRet, &qt,no);
    }
    
    chegaparacaMC(pl, posRet, qt);
    pl->qtnos-=qt;
    
    return 1;
}
    

    
    

// FUNÇÕES AUXILARES
//Retira vários
int retira_varios(tLista * pl, int no){ // -1 se no não existe, ou 1
    //complete
    int i;
    int j = 0;
    int achou = 0;
    
    
    for(i = 0; i < pl->qtnos; i++){
        
        if(pl->vnos[i] != no)
        {
            pl->vnos[j] = pl->vnos[i];
            j++;
        } else {
            achou = 1;
        }
    }
    
    pl->qtnos = j;
    
    if (achou)
    {
        return 1;
    } else {
        return -1;
    }
    
}
    
//Busca DESORDENADA sem repetição 
int busca_des_srep(tLista *pl, int chave, int *pos){ 
    //complete
    int i;
    
    for(i = 0; i < pl->qtnos; i++){
        if(pl->vnos[i] == chave){
            *pos = i;
            return 1;
        }
    }
    
    *pos = pl->qtnos;
    return 0;
} 

//Busca BINÁRIA 
int busca_bin(tLista *pl, int chave, int *pos) {
    int inicio = 0;
    int fim = pl->qtnos - 1; 
    int meio;
    int achou = 0; 
    
    while(inicio <= fim){
        meio = (inicio+fim)/2; 
        
        if (pl->vnos[meio] == chave)
        {
            achou = 1;
            break;
        }

        if (pl->vnos[meio] < chave) {  
            inicio = meio + 1;
        } else {  
            fim = meio - 1;
        }
    }    
    
    if(achou == 1) 
        (*pos) = meio; 
    
    else 
        (*pos) = inicio; 
    return achou; 
} 

void encontra_posInicEqt(tLista *pl, int *posRet, int *qt, int valor){
    //complete
    int i = *posRet;
    int contador = 0;
    
    while (i > 0 && pl->vnos[i - 1] == valor) {
        i--;
    }
    
    *posRet = i;
    
    while (i < pl->qtnos && pl->vnos[i] == valor) {
        contador++;
        i++;
    }
    
    *qt = contador;
}


void chegaparacaMC(tLista *pl, int posRet, int qt){ 
    //complete com memcpy;
    int n = pl->qtnos - (posRet + qt);
    
    if (n > 0) {
        
        int *aux = (int*)malloc(n * sizeof(int));
        memcpy(aux, &pl->vnos[posRet + qt], n * sizeof(int));
        memcpy(&pl->vnos[posRet], aux, n * sizeof(int));
        free(aux);
    }
}

void chegaparalaMC(tLista *pl, int pos){ 
    //complete com memcpy
    int n = pl->qtnos - pos;
    
    if (n > 0) {
        int *aux = (int*)malloc(n * sizeof(int));
        memcpy(aux, &pl->vnos[pos], n * sizeof(int));
        memcpy(&pl->vnos[pos + 1], aux, n * sizeof(int));
        free(aux);
    }
}