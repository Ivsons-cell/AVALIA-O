#ifndef ENTRADA_H
#define ENTRADA_H

void limparBuffer(void);
void removerQuebraLinha(char texto[]);
void lerTexto(char mensagem[], char destino[], int tamanho);
int lerInteiro(char mensagem[], int minimo);

#endif
