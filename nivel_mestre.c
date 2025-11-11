/* ============================================================
   ARQUIVO: nivel_mestre.c
   OBJETIVO:
     - Criar um tabuleiro 10x10.
     - Gerar 3 matrizes de habilidade:
         * Cone (expandindo para baixo)
         * Cruz (linha e coluna centrais)
         * Octaedro (forma de losango)
     - Sobrepor essas áreas no tabuleiro.
     - Exibir as áreas afetadas.

   REPRESENTAÇÃO:
     0 = água
     3 = navio
     5 = área afetada (poder/habilidade)

   ============================================================ */

#include <stdio.h>
#include <stdlib.h>

#define N 10
#define AFFECTED 5
#define NAVY_VAL 3

// Imprime o tabuleiro
void print_board(int b[N][N]) {
    for (int i=0;i<N;i++){
        for (int j=0;j<N;j++) printf("%d ", b[i][j]);
        printf("\n");
    }
}

// Cria forma de "cone" com expansão vertical
void build_cone(int m[][7], int size) {
    int c = size/2;  // centro da matriz
    for (int i=0;i<size;i++){
        for (int j=0;j<size;j++){
            // quanto mais embaixo, mais largo
            m[i][j] = (j >= c - i && j <= c + i) ? 1 : 0;
        }
    }
}

// Cria forma de "cruz"
void build_cross(int m[][7], int size) {
    int c = size/2;
    for (int i=0;i<size;i++)
        for (int j=0;j<size;j++)
            m[i][j] = (i==c || j==c) ? 1 : 0;
}

// Cria forma de "octaedro" (losango)
void build_octa(int m[][7], int size) {
    int c = size/2;
    for (int i=0;i<size;i++)
        for (int j=0;j<size;j++)
            m[i][j] = (abs(i-c)+abs(j-c) <= c) ? 1 : 0;
}

// Sobrepõe uma habilidade no tabuleiro
void overlay(int b[N][N], int m[][7], int size, int r, int c) {
    int h = size/2;
    for (int i=0;i<size;i++){
        for (int j=0;j<size;j++){
            if (m[i][j]==1){
                int br = r + (i - h);
                int bc = c + (j - h);
                // dentro dos limites
                if (br>=0&&br<N&&bc>=0&&bc<N) {
                    if (b[br][bc]==0) b[br][bc]=AFFECTED;
                }
            }
        }
    }
}

// Função principal
int main() {
    int board[N][N] = {0};
    int cone[7][7], cross[7][7], octa[7][7];

    // Criação das 3 matrizes
    build_cone(cone,7);
    build_cross(cross,7);
    build_octa(octa,7);

    // Aplicação no tabuleiro (centros pré-definidos)
    overlay(board, cone, 7, 1, 4);
    overlay(board, cross, 7, 5, 5);
    overlay(board, octa, 7, 8, 2);

    printf("Tabuleiro Nivel Mestre (0=agua,3=navio,5=afetado):\n");
    print_board(board);
    return 0;
}

