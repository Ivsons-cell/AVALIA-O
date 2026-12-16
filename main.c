#include <stdio.h>
#include "config.h"
#include "entrada.h"
#include "equipamento.h"
#include "chamado.h"
#include "relatorio.h"

// ================= PROGRAMA PRINCIPAL =================

int main(void) {
    Equipamento equipamentos[MAX];
    Fila fila;
    Pilha historico;

    int quantidade = 0;
    int proximoCodigo = 1;
    int opcao;
    int codigo;
    int posicao;

    inicializarFila(&fila);
    inicializarPilha(&historico);
    carregarEquipamentos(equipamentos, &quantidade);

    do {
        printf("\n============================\n");
        printf("       CENTRAL DE TI\n");
        printf("============================\n");
        printf("1 - Cadastrar equipamento\n");
        printf("2 - Listar equipamentos\n");
        printf("3 - Pesquisar equipamento\n");
        printf("4 - Atualizar equipamento\n");
        printf("5 - Excluir equipamento\n");
        printf("6 - Ordenar equipamentos\n");
        printf("7 - Registrar chamado\n");
        printf("8 - Atender chamado\n");
        printf("9 - Consultar ultimo atendimento\n");
        printf("10 - Desfazer ultimo registro\n");
        printf("11 - Listar fila de chamados\n");
        printf("12 - Gerar relatorio\n");
        printf("13 - Salvar equipamentos\n");
        printf("0 - Sair\n");

        opcao = lerInteiro("\nEscolha: ", 0);

        switch (opcao) {
            case 1:
                cadastrar(equipamentos, &quantidade);
                break;

            case 2:
                listar(equipamentos, quantidade);
                break;

            case 3:
                codigo = lerInteiro("Codigo: ", 1);
                posicao = pesquisar(equipamentos, quantidade, codigo);
                if (posicao != -1) {
                    exibirEquipamento(equipamentos[posicao]);
                } else {
                    printf("Nao encontrado!\n");
                }
                break;

            case 4:
                atualizar(equipamentos, quantidade);
                break;

            case 5:
                excluir(equipamentos, &quantidade);
                break;

            case 6:
                ordenar(equipamentos, quantidade);
                listar(equipamentos, quantidade);
                break;

            case 7:
                registrarChamado(&fila, &proximoCodigo);
                break;

            case 8:
                atenderChamado(&fila, &historico);
                break;

            case 9:
                consultarUltimo(&historico);
                break;

            case 10:
                desfazerRegistro(&fila, &historico);
                break;

            case 11:
                listarFila(&fila);
                break;

            case 12:
                relatorio(equipamentos, quantidade, &fila, &historico);
                break;

            case 13:
                salvarEquipamentos(equipamentos, quantidade);
                break;

            case 0:
                salvarEquipamentos(equipamentos, quantidade);
                printf("Sistema encerrado!\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}
