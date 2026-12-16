#include <stdio.h>
#include "chamado.h"
#include "entrada.h"

// ================= FILA CIRCULAR E PILHA DE ATENDIMENTOS =================

void inicializarFila(Fila *fila) {
    fila->inicio = 0;
    fila->quantidade = 0;
}

void inicializarPilha(Pilha *historico) {
    historico->quantidade = 0;
}

void registrarChamado(Fila *fila, int *proximoCodigo) {
    if (fila->quantidade == MAX) {
        printf("Fila cheia!\n");
        return;
    }

    int fim = (fila->inicio + fila->quantidade) % MAX;
    Chamado novo;
    lerTexto("Descricao do problema: ", novo.descricao, 200);
    novo.codigo = *proximoCodigo;

    fila->itens[fim] = novo;
    fila->quantidade = fila->quantidade + 1;
    *proximoCodigo = *proximoCodigo + 1;

    printf("Chamado %d registrado!\n", novo.codigo);
}

void mostrarChamado(Chamado c) {
    printf("Chamado %d - %s\n", c.codigo, c.descricao);
}

void listarFila(Fila *fila) {
    if (fila->quantidade == 0) {
        printf("Fila vazia!\n");
        return;
    }
    for (int i = 0; i < fila->quantidade; i++) {
        int indice = (fila->inicio + i) % MAX;
        mostrarChamado(fila->itens[indice]);
    }
}

void atenderChamado(Fila *fila, Pilha *historico) {
    if (fila->quantidade == 0) {
        printf("Fila vazia!\n");
        return;
    }
    if (historico->quantidade == MAX) {
        printf("Historico cheio!\n");
        return;
    }

    Chamado c = fila->itens[fila->inicio];
    fila->inicio = (fila->inicio + 1) % MAX;
    fila->quantidade = fila->quantidade - 1;

    historico->itens[historico->quantidade] = c;
    historico->quantidade = historico->quantidade + 1;

    printf("Atendimento realizado:\n");
    mostrarChamado(c);
}

void consultarUltimo(Pilha *historico) {
    if (historico->quantidade == 0) {
        printf("Historico vazio!\n");
        return;
    }
    mostrarChamado(historico->itens[historico->quantidade - 1]);
}

void desfazerRegistro(Fila *fila, Pilha *historico) {
    if (historico->quantidade == 0) {
        printf("Historico vazio!\n");
        return;
    }
    if (fila->quantidade == MAX) {
        printf("Nao e possivel desfazer: fila cheia!\n");
        return;
    }

    historico->quantidade = historico->quantidade - 1;
    Chamado c = historico->itens[historico->quantidade];

    // Devolve o chamado para o inicio da fila circular
    fila->inicio = (fila->inicio - 1 + MAX) % MAX;
    fila->itens[fila->inicio] = c;
    fila->quantidade = fila->quantidade + 1;

    printf("Atendimento desfeito! Chamado devolvido para o inicio da fila:\n");
    mostrarChamado(c);
}
