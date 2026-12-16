#include <stdio.h>
#include "relatorio.h"

void relatorio(Equipamento equipamentos[], int quantidade, Fila *fila, Pilha *historico) {
    int somaMemorias = 0;
    for (int i = 0; i < quantidade; i++) {
        somaMemorias += equipamentos[i].memoria;
    }

    printf("\n===== RELATORIO CENTRAL DE TI =====\n");
    printf("Total de equipamentos: %d\n", quantidade);
    printf("Memoria RAM total: %d GB\n", somaMemorias);

    if (quantidade > 0) {
        int maior = 0;
        for (int i = 1; i < quantidade; i++) {
            if (equipamentos[i].memoria > equipamentos[maior].memoria) {
                maior = i;
            }
        }
        float media = (float)somaMemorias / quantidade;
        printf("Media de memoria RAM: %.2f GB\n", media);
        printf("Equipamento com maior memoria RAM:\n");
        exibirEquipamento(equipamentos[maior]);
    } else {
        printf("Media de memoria RAM: sem equipamentos cadastrados.\n");
    }

    printf("Chamados na fila: %d\n", fila->quantidade);
    printf("Atendimentos no historico: %d\n", historico->quantidade);
}
