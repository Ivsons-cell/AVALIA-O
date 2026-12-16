#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define ARQUIVO "central_ti.txt"

typedef struct {
    int codigo;
    char nome[81];
    char marca[81];
    char modelo[81];
    int memoria;
} Equipamento;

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

// ================= FUNCOES AUXILIARES DE ENTRADA =================

void limparBuffer() {
    while (getchar() != '\n');
}

void removerQuebraLinha(char texto[]) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] == '\n' || texto[i] == '\r') {
            texto[i] = '\0';
            break;
        }
    }
}

void lerTexto(char mensagem[], char destino[], int tamanho) {
    while (1) {
        printf("%s", mensagem);
        if (fgets(destino, tamanho, stdin) != NULL) {
            int len = strlen(destino);
            if (len > 0 && destino[len - 1] != '\n') {
                limparBuffer();
            }
            removerQuebraLinha(destino);

            if (strlen(destino) > 0) {
                break;
            }
        }
        printf("Campo obrigatorio! Digite novamente.\n");
    }
}

int lerInteiro(char mensagem[], int minimo) {
    int valor;
    while (1) {
        printf("%s", mensagem);
        if (scanf("%d", &valor) == 1) {
            limparBuffer();
            if (valor >= minimo) {
                return valor;
            }
            printf("Digite um numero inteiro a partir de %d.\n", minimo);
        } else {
            limparBuffer();
            printf("Entrada invalida! Digite apenas numeros.\n");
        }
    }
}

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

// ================= PROGRAMA PRINCIPAL =================

int main() {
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
