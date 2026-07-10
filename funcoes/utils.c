#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "utils.h"

// funcao pra ignorar aquele caractere invisivel chato do UTF8 que o windows manda no começo de um texto ( não é sempre , mas pode rolar)
static const char* ignorar_bom(const char *str) {
    if (strncmp(str, "\xef\xbb\xbf", 3) == 0) {
        return str + 3;
    }
    return str;
}

// limpa o buffer do teclado pra nao dar ruim nas leituras ( tipo o cache do que a gente digita no scanf)
void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// le uma string do teclado de forma segura e tira o enter (\n) do final
void ler_string(char *destino, int tamanho_maximo) {
    char buffer_temp[1000];
    if (fgets(buffer_temp, sizeof(buffer_temp), stdin) != NULL) {
        const char *ptr = ignorar_bom(buffer_temp);
        size_t len = strlen(ptr);
        
        char *copia_temp = (char *)malloc(len + 1);
        if (copia_temp != NULL) {
            strcpy(copia_temp, ptr);
            if (len > 0 && copia_temp[len - 1] == '\n') {
                copia_temp[len - 1] = '\0';
            }
            strncpy(destino, copia_temp, tamanho_maximo - 1);
            destino[tamanho_maximo - 1] = '\0';
            free(copia_temp);
        } else {
            strncpy(destino, ptr, tamanho_maximo - 1);
            destino[tamanho_maximo - 1] = '\0';
        }
    } else {
        destino[0] = '\0';
    }
}

// ve se o usuario n digitou uma letra em vez de um numero
int ler_inteiro(const char *mensagem) {
    char buffer[100];
    int valor;
    int entrada_valida = 0;

    while (!entrada_valida) {
        printf("%s", mensagem);
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            const char *ptr = ignorar_bom(buffer);
            if (sscanf(ptr, "%d", &valor) == 1) {
                entrada_valida = 1;
            } else {
                printf("%sDigite um numero inteiro valido!%s\n", ANSI_COR_VERMELHO, ANSI_COR_RESET);
            }
        }
    }
    return valor;
}

// le um float e valida se digitou errado
float ler_float(const char *mensagem) {
    char buffer[100];
    float valor;
    int entrada_valida = 0;

    while (!entrada_valida) {
        printf("%s", mensagem);
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            const char *ptr = ignorar_bom(buffer);
            if (sscanf(ptr, "%f", &valor) == 1) {
                entrada_valida = 1;
            } else {
                printf("%sDigite um numero decimal valido!%s\n", ANSI_COR_VERMELHO, ANSI_COR_RESET);
            }
        }
    }
    return valor;
}

// le apenas um caractere e transforma em maiusculo
char ler_caractere(const char *mensagem) {
    char buffer[100];
    char caractere = '\0';
    int entrada_valida = 0;

    while (!entrada_valida) {
        printf("%s", mensagem);
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            const char *ptr = ignorar_bom(buffer);
            while (*ptr && isspace((unsigned char)*ptr)) {
                ptr++;
            }
            if (*ptr != '\0' && *ptr != '\n') {
                caractere = toupper((unsigned char)*ptr);
                entrada_valida = 1;
            } else {
                printf("%sDigite pelo menos um caractere!%s\n", ANSI_COR_VERMELHO, ANSI_COR_RESET);
            }
        }
    }
    return caractere;
}
