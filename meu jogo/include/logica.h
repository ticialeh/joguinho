#ifndef LOGICA_H
#define LOGICA_H

#include "raylib.h"

// Estrutura do Jogo
typedef struct {
    int grade[9][9];      // Tabuleiro do Sudoku
    int nivel;            // 1 = 3x3, 2 = 6x6, 3 = 9x9
    int frequenciaAlvo;   // Frequência que o hacker está usando
    bool resolvido;       // Se o jogador venceu
} CyberGame;

// Funções principais
void InicializarJogo(CyberGame *g);
void DesenharGrade(CyberGame *g, int x, int y);
int VerificarPalpite(int palpite, int alvo);

#endif