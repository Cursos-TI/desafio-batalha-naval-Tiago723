#include <stdio.h>
#include <stdlib.h>

// Função para imprimir matriz
void printMatrix(const char* title, int rows, int cols, int matrix[rows][cols]) {
    printf("\n===== %s =====\n", title);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Nível Novato
void nivelNovato() {
    printf("=== Nível Novato ===\n");

    int rows = 5, cols = 5;
    int board[5][5] = {0};

    // Navio vertical (tamanho 3)
    int vStartRow = 1, vStartCol = 2, vSize = 3;

    // Navio horizontal (tamanho 4)
    int hStartRow = 3, hStartCol = 0, hSize = 4;

    printf("Posicionando navio vertical (tam=%d) a partir de (%d,%d):\n", vSize, vStartRow, vStartCol);
    for (int i = 0; i < vSize; i++) {
        int r = vStartRow + i;
        int c = vStartCol;
        board[r][c] = 1;
        printf("  Parte %d -> (%d, %d)\n", i + 1, r, c);
    }

    printf("\nPosicionando navio horizontal (tam=%d) a partir de (%d,%d):\n", hSize, hStartRow, hStartCol);
    for (int j = 0; j < hSize; j++) {
        int r = hStartRow;
        int c = hStartCol + j;
        board[r][c] = 2;
        printf("  Parte %d -> (%d, %d)\n", j + 1, r, c);
    }

    printMatrix("Tabuleiro (Novato) - 0=livre, 1=vertical, 2=horizontal", rows, cols, board);
}

// Funções para o Nível Aventureiro
void posicionarHorizontal(int board[10][10], int row, int colStart, int tamanho) {
    for (int j = 0; j < tamanho; j++) {
        if (colStart + j < 10)
            board[row][colStart + j] = 3;
    }
}

void posicionarVertical(int board[10][10], int col, int rowStart, int tamanho) {
    for (int i = 0; i < tamanho; i++) {
        if (rowStart + i < 10)
            board[rowStart + i][col] = 3;
    }
}

void posicionarDiagonalPrincipal(int board[10][10], int rowStart, int colStart, int tamanho) {
    for (int k = 0; k < tamanho; k++) {
        int r = rowStart + k;
        int c = colStart + k;
        if (r < 10 && c < 10)
            board[r][c] = 3;
    }
}

void posicionarDiagonalSecundaria(int board[10][10], int rowStart, int colStart, int tamanho) {
    for (int k = 0; k < tamanho; k++) {
        int r = rowStart + k;
        int c = colStart - k;
        if (r < 10 && c >= 0)
            board[r][c] = 3;
    }
}

void nivelAventureiro() {
    printf("=== Nível Aventureiro ===\n");

    int board[10][10] = {0};

    posicionarHorizontal(board, 2, 1, 5);
    posicionarVertical(board, 7, 0, 4);
    posicionarDiagonalPrincipal(board, 4, 4, 4);
    posicionarDiagonalSecundaria(board, 0, 9, 3);

    printMatrix("Tabuleiro 10x10 (Aventureiro) - 0=livre, 3=navio", 10, 10, board);
}

// Funções para o Nível Mestre
void habilidadeCone(int N) {
    int m[10][10] = {0};
    int centro = N / 2;

    for (int i = 0; i < N; i++) {
        int ini = centro - i;
        if (ini < 0) ini = 0;
        int fim = centro + i;
        if (fim > N - 1) fim = N - 1;
        for (int j = ini; j <= fim; j++) {
            m[i][j] = 1;
        }
    }

    printMatrix("Habilidade - Cone (1=afetado)", N, N, m);
}

void habilidadeCruz(int N) {
    int m[10][10] = {0};
    int centro = N / 2;

    for (int j = 0; j < N; j++) m[centro][j] = 1;
    for (int i = 0; i < N; i++) m[i][centro] = 1;

    printMatrix("Habilidade - Cruz (1=afetado)", N, N, m);
}

void habilidadeOctaedro(int N) {
    int m[10][10] = {0};
    int centro = N / 2;
    int raio = centro;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int dist = abs(i - centro) + abs(j - centro);
            if (dist <= raio)
                m[i][j] = 1;
        }
    }

    printMatrix("Habilidade - Octaedro (1=afetado)", N, N, m);
}

void nivelMestre() {
    printf("=== Nível Mestre ===\n");
    int N = 5;

    habilidadeCone(N);
    habilidadeOctaedro(N);
    habilidadeCruz(N);
}

int main() {
    nivelNovato();
    nivelAventureiro();
    nivelMestre();

    return 0;
}