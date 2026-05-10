#include "logica.h"
#include <stdlib.h>
#include <time.h>

void InicializarJogo(CyberGame *g) {
    srand(time(NULL));
    g->nivel = 1; // Começa com 3x3
    g->frequenciaAlvo = (rand() % 899) + 100; // Frequência entre 100 e 999
    g->resolvido = false;

    // Inicializa a grade com zeros
    for(int i=0; i<9; i++) {
        for(int j=0; j<9; j++) {
            g->grade[i][j] = 0;
        }
    }
}

// Lógica de desenhar a grade na tela
void DesenharGrade(CyberGame *g, int x, int y) {
    int celulaTamanho = 40;
    int limite = g->nivel * 3;

    for (int i = 0; i < limite; i++) {
        for (int j = 0; j < limite; j++) {
            // Desenha os quadrados verdes do terminal hacker
            DrawRectangleLines(x + (i * celulaTamanho), y + (j * celulaTamanho), celulaTamanho, celulaTamanho, GREEN);
            
            // Se tiver número (lógica futura), desenha aqui
            if (g->grade[i][j] != 0) {
                DrawText(TextFormat("%d", g->grade[i][j]), x + (i * celulaTamanho) + 15, y + (j * celulaTamanho) + 10, 20, WHITE);
            }
        }
    }
}

int VerificarPalpite(int palpite, int alvo) {
    if (palpite == alvo) return 0;  // Correto
    if (palpite < alvo) return -1; // Muito Baixo
    return 1;                      // Muito Alto
}