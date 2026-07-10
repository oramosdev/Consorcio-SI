#ifndef RELATORIO_H
#define RELATORIO_H

#include "cotacao.h"

// Funções dos relatorios, aqui n tem muito o que explicar
void listar_todas_cotacoes(const Cotacao *lista, int total);
void filtrar_cotacoes_por_condutor(const Cotacao *lista, int total);
void exibir_menor_cotacao(const Cotacao *lista, int total);

#endif
