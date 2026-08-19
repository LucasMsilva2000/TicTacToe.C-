#include <stdio.h>
#include <stdlib.h>

void desenhaTabuleiro(char tabuleiro[3][3]) {
    system("clear");
    printf("\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%c", tabuleiro[i][j]);
            if (j < 2) {
                printf("|");
            }
        }
        printf("\n");
        if (i < 2) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

int jogar(char tabuleiro[3][3], int posicao, char jogadorAtual) {
    int linha = (posicao - 1) / 3;
    int coluna = (posicao - 1) % 3;

    if (tabuleiro[linha][coluna] != 'X' && tabuleiro[linha][coluna] != 'O') {
        tabuleiro[linha][coluna] = jogadorAtual;
        return 1;
    }
    return 0;
}

int verificaVitoria(char tabuleiro[3][3]) {
    // Linhas
    for (int i = 0; i < 3; i++) {
        if (tabuleiro[i][0] == tabuleiro[i][1] && tabuleiro[i][1] == tabuleiro[i][2]) {
            return 1;
        }
    }

    // Colunas
    for (int i = 0; i < 3; i++) {
        if (tabuleiro[0][i] == tabuleiro[1][i] && tabuleiro[1][i] == tabuleiro[2][i]) {
            return 1;
        }
    }

    // Diagonais
    if (tabuleiro[0][0] == tabuleiro[1][1] && tabuleiro[1][1] == tabuleiro[2][2]) {
        return 1;
    }
    if (tabuleiro[0][2] == tabuleiro[1][1] && tabuleiro[1][1] == tabuleiro[2][0]) {
        return 1;
    }

    return 0;
}

int main(int argc, char *argv[]) {
    char tabuleiro[3][3] = {
        '1', '2', '3',
        '4', '5', '6',
        '7', '8', '9'
    };
    int jogada = 0;
    int posicao;

    while (jogada < 9) {
        desenhaTabuleiro(tabuleiro);

        char jogadorAtual = (jogada % 2 == 0) ? 'X' : 'O';
        printf("jogador %c, escolha uma posicao [1-9]: ", jogadorAtual);
        scanf("%d", &posicao);

        if (posicao < 1 || posicao > 9) {
            printf("posicao invalida! escolha entre 1 e 9.\n");
            printf("Pressione enter para continuar.\n");
            getchar();
            getchar();
            continue;
        }

        if (!jogar(tabuleiro, posicao, jogadorAtual)) {
            printf("posicao ocupada! tente novamente.\n");
            printf("Pressione enter para continuar.\n");
            getchar();
            getchar();
            continue;
        }

        if (verificaVitoria(tabuleiro)) {
            desenhaTabuleiro(tabuleiro);
            printf("O jogador %c venceu!!\n", jogadorAtual);
            break;
        }

        jogada++;
    }

    if (jogada == 9) {
        desenhaTabuleiro(tabuleiro);
        printf("Empate!!\n");
    }

    printf("Fim do jogo! Pressione enter para sair...\n");
    getchar();
    getchar();

    return 0;
} 