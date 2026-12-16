#include <stdio.h>
#include <string.h>
#include "entrada.h"

void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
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
