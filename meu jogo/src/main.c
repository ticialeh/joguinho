#include "raylib.h"
#include "logica.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    // 1. Configuração da Janela (O Front)
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "CYBERCORE: HACKER ATTACK");
    SetTargetFPS(60);

    CyberGame jogo;
    InicializarJogo(&jogo);

    char inputBuffer[10] = "\0";
    int textoLen = 0;
    char statusMsg[50] = "SISTEMA OPERACIONAL: AGUARDANDO ENTRADA";
    Color statusColor = GREEN;

    while (!WindowShouldClose()) {
        // 2. Lógica de Input (Captura o que o usuário digita no teclado)
        int key = GetCharPressed();
        while (key > 0) {
            if ((key >= '0') && (key <= '9') && (textoLen < 5)) {
                inputBuffer[textoLen] = (char)key;
                inputBuffer[textoLen + 1] = '\0';
                textoLen++;
            }
            key = GetCharPressed();
        }

        if (IsKeyPressed(KEY_BACKSPACE) && textoLen > 0) {
            textoLen--;
            inputBuffer[textoLen] = '\0';
        }

        // Ao apertar ENTER, verifica a frequência
        if (IsKeyPressed(KEY_ENTER)) {
            int palpite = atoi(inputBuffer);
            int resultado = VerificarPalpite(palpite, jogo.frequenciaAlvo);

            if (resultado == 0) {
                sprintf(statusMsg, "HACKER BLOQUEADO! FREQUENCIA %d OK", palpite);
                statusColor = SKYBLUE;
                jogo.resolvido = true;
            } else if (resultado == -1) {
                sprintf(statusMsg, "ERRO: FREQUENCIA BAIXA DEMAIS!");
                statusColor = RED;
            } else {
                sprintf(statusMsg, "ERRO: FREQUENCIA MUITO ALTA!");
                statusColor = RED;
            }
            textoLen = 0; inputBuffer[0] = '\0';
        }

        // 3. Desenho do Jogo (O que aparece na tela)
        BeginDrawing();
            ClearBackground(BLACK);

            // Cabeçalho Hacker
            DrawText("ALERTA DE INTRUSAO: FIREWALL ATIVO", 150, 40, 25, RED);
            DrawLine(50, 80, 750, 80, GREEN);

            // Desenha a grade do Sudoku (Canto esquerdo)
            DesenharGrade(&jogo, 100, 150);
            DrawText("GRADE DE SEGURANCA", 100, 120, 15, GREEN);

            // Painel de Frequência (Canto direito)
            DrawText("DIGITE A FREQUENCIA ALVO:", 450, 150, 20, GREEN);
            DrawRectangleLines(450, 180, 250, 50, GREEN);
            DrawText(inputBuffer, 460, 190, 35, WHITE);

            // Mensagens de Status e Dicas Lógicas
            DrawText(statusMsg, 100, 500, 20, statusColor);
            
            DrawRectangleLines(450, 300, 300, 100, DARKGREEN);
            DrawText("DICA LOGICA (DECODIFICADOR):", 460, 310, 15, GREEN);
            if (jogo.nivel == 1) DrawText("(P ^ Q) -> Frequencia > 100", 460, 340, 18, GRAY);
            if (jogo.nivel == 2) DrawText("~(P v Q) -> Frequencia Par", 460, 360, 18, GRAY);

            DrawText("Pressione ESC para sair", 600, 570, 10, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}