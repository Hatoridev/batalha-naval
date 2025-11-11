/* ============================================================
   ARQUIVO: nivel_novato.c
   OBJETIVO:
     - Criar um tabuleiro 10x10 (valores inteiros).
     - Posicionar DOIS navios de tamanho 3:
         * Um horizontal.
         * Um vertical.
     - Validar se as posições são válidas (sem sair da matriz).
     - Exibir o tabuleiro no final.

   REPRESENTAÇÃO:
     0 = água
     3 = navio

   ============================================================ */

#include <stdio.h>

#define N 10        // tamanho do tabuleiro
#define SHIP 3      // tamanho do navio
#define NAVY_VAL 3  // valor usado para marcar um navio

/* ------------------------------------------------------------
   Função: print_board
   Objetivo: imprime o tabuleiro linha por linha.
   ------------------------------------------------------------ */
void print_board(int b[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", b[i][j]);
        }
        printf("\n");
    }
}

/* ------------------------------------------------------------
   Funções de verificação: checam se é possível posicionar
   o navio nas direções horizontal e vertical.
   ------------------------------------------------------------ */
int can_place_horizontal(int b[N][N], int r, int c, int len) {
    if (c + len > N) return 0;  // sairia da borda direita
    for (int j = c; j < c + len; j++)
        if (b[r][j] != 0) return 0; // célula ocupada
    return 1;
}

int can_place_vertical(int b[N][N], int r, int c, int len) {
    if (r + len > N) return 0; // sairia da borda inferior
    for (int i = r; i < r + len; i++)
        if (b[i][c] != 0) return 0; // célula ocupada
    return 1;
}

/* ------------------------------------------------------------
   Funções de posicionamento: escrevem o valor do navio (3)
   nas células desejadas.
   ------------------------------------------------------------ */
void place_horizontal(int b[N][N], int r, int c, int len) {
    for (int j = c; j < c + len; j++) b[r][j] = NAVY_VAL;
}

void place_vertical(int b[N][N], int r, int c, int len) {
    for (int i = r; i < r + len; i++) b[i][c] = NAVY_VAL;
}

/* ------------------------------------------------------------
   Função principal: define posições, valida e imprime.
   ------------------------------------------------------------ */
int main() {
    int board[N][N] = {0};  // inicializa com zeros

    // Coordenadas escolhidas (poderiam vir de input)
    int h_row = 2, h_col = 2; // início do navio horizontal
    int v_row = 5, v_col = 7; // início do navio vertical

    // Validação e posicionamento
    if (!can_place_horizontal(board, h_row, h_col, SHIP)) {
        printf("Erro: nao foi possivel posicionar navio horizontal.\n");
        return 1;
    }
    place_horizontal(board, h_row, h_col, SHIP);

    if (!can_place_vertical(board, v_row, v_col, SHIP)) {
        printf("Erro: nao foi possivel posicionar navio vertical.\n");
        return 1;
    }
    place_vertical(board, v_row, v_col, SHIP);

    // Exibição final
    printf("Tabuleiro Nivel Novato (0=agua,3=navio):\n");
    print_board(board);

    return 0;
}

