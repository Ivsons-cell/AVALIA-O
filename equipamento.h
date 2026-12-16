#ifndef EQUIPAMENTO_H
#define EQUIPAMENTO_H

typedef struct {
    int codigo;
    char nome[81];
    char marca[81];
    char modelo[81];
    int memoria;
} Equipamento;

int pesquisar(Equipamento equipamentos[], int quantidade, int codigo);
void cadastrar(Equipamento equipamentos[], int *quantidade);
void exibirEquipamento(Equipamento e);
void listar(Equipamento equipamentos[], int quantidade);
void atualizar(Equipamento equipamentos[], int quantidade);
void excluir(Equipamento equipamentos[], int *quantidade);
void ordenar(Equipamento equipamentos[], int quantidade);

int salvarEquipamentos(Equipamento equipamentos[], int quantidade);
void carregarEquipamentos(Equipamento equipamentos[], int *quantidade);

#endif
