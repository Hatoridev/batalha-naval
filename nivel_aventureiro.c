/* ============================================================
   ARQUIVO: nivel_aventureiro.c
   OBJETIVO:
     - Criar um tabuleiro 10x10.
     - Posicionar QUATRO navios de tamanho 3:
         * Um horizontal.
         * Um vertical.
         * Dois diagonais (principal e secundária).
     - Garantir que não se sobrepõem e que estão dentro dos limites.

   REPRESENTAÇÃO:
     0 = água
     3 = navio
   ============================================================ */

#include <stdio.h>

#define N 10
#define SHIP 3
#define NAVY_VAL 3

// Função que imprime o tabuleiro
void print_board(int b[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) printf("%d ", b[i][j]);
        printf("\n");
    }
}

// Verifica se uma célula está livre e dentro dos limites
int is_free(int b[N][N], int r, int c) {
    return (r >= 0 && r < N && c >= 0 && c < N && b[r][c] == 0);
}

// Posiciona navio horizontal, se possível
int place_horizontal_if_ok(int b[N][N], int r, int c) {
    if (c + SHIP > N) return 0;
    for (int j = c; j < c + SHIP; j++) if (!is_free(b, r, j)) return 0;
    for (int j = c; j < c + SHIP; j++) b[r][j] = NAVY_VAL;
    return 1;
}

// Posiciona navio vertical, se possível
int place_vertical_if_ok(int b[N][N], int r, int c) {
    if (r + SHIP > N) return 0;
    for (int i = r; i < r + SHIP; i++) if (!is_free(b, i, c)) return 0;
    for (int i = r; i < r + SHIP; i++) b[i][c] = NAVY_VAL;
    return 1;
}

// Posiciona navio na diagonal principal (↘)
int place_diag_downright_if_ok(int b[N][N], int r, int c) {
    if (r + SHIP > N || c + SHIP > N) return 0;
    for (int k = 0; k < SHIP; k++) if (!is_free(b, r + k, c + k)) return 0;
    for (int k = 0; k < SHIP; k++) b[r + k][c + k] = NAVY_VAL;
    return 1;
}

// Posiciona navio na diagonal secundária (↙)
int place_diag_downleft_if_ok(int b[N][N], int r, int c) {
    if (r + SHIP > N || c - (SHIP - 1) < 0) return 0;
    for (int k = 0; k < SHIP; k++) if (!is_free(b, r + k, c - k)) return 0;
    for (int k = 0; k < SHIP; k++) b[r + k][c - k] = NAVY_VAL;
    return 1;
}

// Função principal
int main() {
    int board[N][N] = {0};

    // Coordenadas pré-definidas para cada navio
    place_horizontal_if_ok(board, 1, 1);
    place_vertical_if_ok(board, 4, 4);
    place_diag_downright_if_ok(board, 6, 0);
    place_diag_downleft_if_ok(board, 0, 9);

    // Exibe o tabuleiro
    printf("Tabuleiro Nivel Aventureiro (0=agua,3=navio):\n");
    print_board(board);
    return 0;
}

