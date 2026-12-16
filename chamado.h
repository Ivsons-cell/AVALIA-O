#ifndef CHAMADO_H
#define CHAMADO_H

#include "config.h"

typedef struct {
    int codigo;
    char descricao[200];
} Chamado;

typedef struct {
    Chamado itens[MAX];
    int inicio;
    int quantidade;
} Fila;

typedef struct {
    Chamado itens[MAX];
    int quantidade;
} Pilha;

void inicializarFila(Fila *fila);
void inicializarPilha(Pilha *historico);
void registrarChamado(Fila *fila, int *proximoCodigo);
void mostrarChamado(Chamado c);
void listarFila(Fila *fila);
void atenderChamado(Fila *fila, Pilha *historico);
void consultarUltimo(Pilha *historico);
void desfazerRegistro(Fila *fila, Pilha *historico);

#endif
