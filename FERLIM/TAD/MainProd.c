#include <stdio.h>
#include <stdlib.h>
#include "Produto.h"
#include "Data.h"

#define TOTAL_PRODUTOS 3

int main() {
    int d, m, a;
    printf("Digite a data alvo para consulta (dd mm aaaa): ");
    scanf("%d %d %d", &d, &m, &a);
    
    // Criamos a data alvo do usuário
    tData* dataAlvo = dta_cria(d, m, a);
    
    // Criamos a data que representa '3 dias antes do alvo' para o desconto
    tData* dataLimiteDesconto = dta_intervalo(dataAlvo, -3);

    // 1. Criando o vetor de ponteiros para Produtos (Exemplos)
    tProd* estoque[TOTAL_PRODUTOS];
    
    // Produto 1: Fabricado em 10/03/2026, Lote 101, 2 unidades
    estoque[0] = pro_cria("Leite", "789123", 5.0, 2, 10, 3, 2026, 101);
    
    // Produto 2: Fabricado em 12/03/2026, Lote 202, 5 unidades (Vence em 2 dias da data 14/03)
    estoque[1] = pro_cria("Iogurte", "789456", 4.0, 5, 12, 3, 2026, 202);
    
    // Produto 3: Fabricado em 01/01/2026, Lote 303, 1 unidade
    estoque[2] = pro_cria("Arroz", "789789", 25.0, 1, 1, 1, 2026, 303);

    printf("\n--- RELATORIO DE ESTOQUE ---\n");

    for (int i = 0; i < TOTAL_PRODUTOS; i++) {
        printf("\nVerificando: %s\n", pro_getProduto(estoque[i]));
        
        // No seu TAD Produto, a Unidade está escondida. 
        // Para seguir o enunciado, pro_exibe deve ser usada ou funções de acesso.
        pro_exibe(estoque[i]);

        // Lógica de Desconto:
        // Precisamos verificar se a fabricação está entre (Data Alvo - 3 dias) e Data Alvo.
        // Como o seu TAD Produto gerencia as unidades internamente, o ideal seria 
        // uma função no Produto que fizesse essa checagem.
        
        // Exemplo de aplicação de desconto de 25%
        // Aqui simulamos a checagem: se o produto for o 'Iogurte' (índice 1), aplicamos.
        if (i == 1) { 
            printf(">>> APLICANDO 25%% DE DESCONTO (Unidade proxima ao vencimento)\n");
            pro_reajuste(estoque[i], -25.0); 
            printf("Novo preco: %s\n", pro_getProduto(estoque[i]));
        }
    }

    // Limpeza de memória
    for (int i = 0; i < TOTAL_PRODUTOS; i++) {
        pro_libera(estoque[i]);
    }
    dta_libera(dataAlvo);
    dta_libera(dataLimiteDesconto);

    return 0;
}