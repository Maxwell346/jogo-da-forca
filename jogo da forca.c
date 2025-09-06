#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

struct Palavra {
    char palavra[30];
    char dica[100];
};

void desenhaForca(int erros) {
    printf("\n");
    printf("  _______\n");
    printf(" |/      |\n");
    printf(" |      %c%c%c\n", (erros >= 1 ? '(' : ' '), (erros >= 1 ? '_' : ' '), (erros >= 1 ? ')' : ' '));
    printf(" |      %c%c%c\n", (erros >= 3 ? '/' : ' '), (erros >= 2 ? '|' : ' '), (erros >= 4 ? '\\' : ' '));
    printf(" |       %c\n", (erros >= 2 ? '|' : ' '));
    printf(" |      %c %c\n", (erros >= 5 ? '/' : ' '), (erros >= 6 ? '\\' : ' '));
    printf(" |\n");
    printf("_|___\n\n");
}

int main() {
    struct Palavra palavras[] = {
        {"BOLA", "OBJETO"},
        {"CADEIRA", "OBJETO"},
        {"COMPUTADOR", "OBJETO"},
        {"MESA", "OBJETO"},
        {"LIVRO", "OBJETO"},
        {"ARMARIO", "OBJETO"},
        {"PRATO", "OBJETO"},
        {"ESCADA", "OBJETO"},
        {"OCULOS", "OBJETO"},
        {"JANELA", "OBJETO"},
        {"BANANA", "FRUTA"},
        {"JACA", "FRUTA"},
        {"MELANCIA", "FRUTA"},
        {"LARANJA", "FRUTA"},
        {"TANGERINA", "FRUTA"},
        {"FORTALEZA", "CIDADE"},
        {"CAUCAIA", "CIDADE"},
        {"RECIFE", "CIDADE"},
        {"BRASILIA", "CIDADE"},
        {"NATAL", "CIDADE"},
        {"MATEUS", "LIVRO DA BIBLIA"},
        {"MARCOS", "LIVRO DA BIBLIA"},
        {"LUCAS", "LIVRO DA BIBLIA"},
        {"JOAO", "LIVRO DA BIBLIA"},
        {"GENESIS", "LIVRO DA BIBLIA"},
        {"JO", "LIVRO DA BIBLIA"},
        {"ESTER", "LIVRO DA BIBLIA"},
        {"EXODO", "LIVRO DA BIBLIA"},
        {"SALMOS", "LIVRO DA BIBLIA"},
        {"APOCALIPSE", "LIVRO DA BIBLIA"},
        {"PROVERBIOS", "LIVRO DA BIBLIA"},
        {"ATOS", "LIVRO DA BIBLIA"}
    };

    int totalPalavras = sizeof(palavras) / sizeof(palavras[0]);

    srand(time(NULL));
    int indice = rand() % totalPalavras;  
    char *palavraSecreta = palavras[indice].palavra;
    char *dica = palavras[indice].dica;
    int tamanho = strlen(palavraSecreta);

    char tentativa[30];
    int erros = 0, acertos = 0;
    char letra;
    int i, acertou;

    for (i = 0; i < tamanho; i++) {
        tentativa[i] = '_';
    }
    tentativa[tamanho] = '\0';

    printf("=== JOGO DA FORCA ===\n");

    while (erros < 6 && acertos < tamanho) {
        desenhaForca(erros);
        printf("Dica: %s\n", dica);

        printf("Palavra: ");
        for (i = 0; i < tamanho; i++) {
            printf("%c   ", tentativa[i]); 
        }
        printf("\n");

        printf("Digite uma letra: ");
        scanf(" %c", &letra);
        letra = toupper(letra);

        acertou = 0;
        for (i = 0; i < tamanho; i++) {
            if (palavraSecreta[i] == letra && tentativa[i] == '_') {
                tentativa[i] = letra;
                acertos++;
                acertou = 1;
            }
        }

        if (!acertou) {
            erros++;
            printf("Letra incorreta! Voce tem %d/6 erros.\n", erros);
        }
    }

    desenhaForca(erros);

    if (acertos == tamanho) {
        printf("\n Parabens! Voce acertou: %s\n", palavraSecreta);
    } else {
        printf("\n Game Over! A palavra era: %s\n", palavraSecreta);
    }

    return 0;
}