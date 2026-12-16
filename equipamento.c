#include <stdio.h>
#include "config.h"
#include "entrada.h"
#include "equipamento.h"

// ================= EQUIPAMENTOS =================

int pesquisar(Equipamento equipamentos[], int quantidade, int codigo) {
    for (int i = 0; i < quantidade; i++) {
        if (equipamentos[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

void cadastrar(Equipamento equipamentos[], int *quantidade) {
    if (*quantidade >= MAX) {
        printf("Cadastro cheio!\n");
        return;
    }

    Equipamento e;
    e.codigo = lerInteiro("Codigo: ", 1);

    if (pesquisar(equipamentos, *quantidade, e.codigo) != -1) {
        printf("Codigo ja cadastrado!\n");
        return;
    }

    lerTexto("Nome: ", e.nome, 81);
    lerTexto("Marca: ", e.marca, 81);
    lerTexto("Modelo: ", e.modelo, 81);
    e.memoria = lerInteiro("Memoria RAM (GB): ", 1);

    equipamentos[*quantidade] = e;
    *quantidade = *quantidade + 1;

    printf("Equipamento cadastrado!\n");
}

void exibirEquipamento(Equipamento e) {
    printf("\nCodigo: %d\nNome: %s\nMarca: %s\nModelo: %s\nRAM: %d GB\n",
           e.codigo, e.nome, e.marca, e.modelo, e.memoria);
}

void listar(Equipamento equipamentos[], int quantidade) {
    if (quantidade == 0) {
        printf("Nenhum equipamento cadastrado.\n");
        return;
    }
    for (int i = 0; i < quantidade; i++) {
        exibirEquipamento(equipamentos[i]);
    }
}

void atualizar(Equipamento equipamentos[], int quantidade) {
    int codigo = lerInteiro("Codigo: ", 1);
    int i = pesquisar(equipamentos, quantidade, codigo);

    if (i == -1) {
        printf("Nao encontrado!\n");
        return;
    }

    exibirEquipamento(equipamentos[i]);
    int modo = lerInteiro("1 - Atualizar apenas RAM | 2 - Atualizar todos os dados: ", 1);

    if (modo == 1) {
        equipamentos[i].memoria = lerInteiro("Nova RAM (GB): ", 1);
        printf("Equipamento atualizado!\n");
    } else if (modo == 2) {
        lerTexto("Nome: ", equipamentos[i].nome, 81);
        lerTexto("Marca: ", equipamentos[i].marca, 81);
        lerTexto("Modelo: ", equipamentos[i].modelo, 81);
        equipamentos[i].memoria = lerInteiro("Memoria RAM (GB): ", 1);
        printf("Equipamento atualizado!\n");
    } else {
        printf("Opcao invalida!\n");
    }
}

void excluir(Equipamento equipamentos[], int *quantidade) {
    int codigo = lerInteiro("Codigo: ", 1);
    int i = pesquisar(equipamentos, *quantidade, codigo);

    if (i == -1) {
        printf("Nao encontrado!\n");
        return;
    }

    exibirEquipamento(equipamentos[i]);
    char resposta[8];
    lerTexto("Confirma exclusao? (S/N): ", resposta, 8);

    if (resposta[0] == 'S' || resposta[0] == 's') {
        for (; i + 1 < *quantidade; i++) {
            equipamentos[i] = equipamentos[i + 1];
        }
        *quantidade = *quantidade - 1;
        printf("Equipamento excluido!\n");
    } else {
        printf("Exclusao cancelada.\n");
    }
}

// Ordenacao por insercao em ordem crescente de codigo
void ordenar(Equipamento equipamentos[], int quantidade) {
    for (int i = 1; i < quantidade; i++) {
        Equipamento atual = equipamentos[i];
        int j = i;
        while (j > 0 && equipamentos[j - 1].codigo > atual.codigo) {
            equipamentos[j] = equipamentos[j - 1];
            j--;
        }
        equipamentos[j] = atual;
    }
}

// ================= ARQUIVO =================

int salvarEquipamentos(Equipamento equipamentos[], int quantidade) {
    FILE *f = fopen(ARQUIVO, "w");
    if (f == NULL) {
        printf("Erro ao abrir o arquivo para salvar!\n");
        return 0;
    }

    for (int i = 0; i < quantidade; i++) {
        fprintf(f, "%d\n%s\n%s\n%s\n%d\n",
                equipamentos[i].codigo,
                equipamentos[i].nome,
                equipamentos[i].marca,
                equipamentos[i].modelo,
                equipamentos[i].memoria);
    }

    fclose(f);
    printf("Equipamentos salvos!\n");
    return 1;
}

void carregarEquipamentos(Equipamento equipamentos[], int *quantidade) {
    FILE *f = fopen(ARQUIVO, "r");
    if (f == NULL) {
        return; // Primeira execucao: arquivo ainda nao existe
    }

    Equipamento temp;
    while (*quantidade < MAX && fscanf(f, "%d\n", &temp.codigo) == 1) {
        if (fgets(temp.nome, 81, f) == NULL) break;
        removerQuebraLinha(temp.nome);

        if (fgets(temp.marca, 81, f) == NULL) break;
        removerQuebraLinha(temp.marca);

        if (fgets(temp.modelo, 81, f) == NULL) break;
        removerQuebraLinha(temp.modelo);

        if (fscanf(f, "%d\n", &temp.memoria) != 1) break;

        if (temp.codigo > 0 && temp.memoria > 0 && pesquisar(equipamentos, *quantidade, temp.codigo) == -1) {
            equipamentos[*quantidade] = temp;
            *quantidade = *quantidade + 1;
        }
    }

    fclose(f);
}
