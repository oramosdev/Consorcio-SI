#ifndef ARQUIVO_H
#define ARQUIVO_H

#include "cotacao.h"

// Funcoes para salvar e ler os dados na database
int salvar_cotacoes(const Cotacao *lista, int total, const char *nome_arquivo);
int carregar_cotacoes(Cotacao **lista, int *total, int *capacidade, const char *nome_arquivo);

#endif
