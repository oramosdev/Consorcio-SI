#ifndef CONDUTOR_H
#define CONDUTOR_H

// Estrutura do Condutor fixa , as informações sabe 
typedef struct {
    char nome[80];
    char rg[6];
    int  idade;
    int  sinistros;
    char cnh;             /*  a categoria > 'A', 'B' ou 'C' */
} Condutor;


void cadastrar_condutor(Condutor *c);
void exibir_condutor(const Condutor *c);

#endif
