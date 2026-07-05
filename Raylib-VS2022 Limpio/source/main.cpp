#include "raylib.h"
#include "rlgl.h"
#include <cmath>
#include <stdio.h>

void DrawCircleLinesV(Vector2 center, float radius, Color color) {
    DrawCircleLines((int)center.x, (int)center.y, radius, color);
}

float distanciaRombo(Vector2 a, Vector2 b) {
    return fabsf(a.x - b.x) + fabsf(a.y - b.y);
}

int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "TP1 - Triangulo con Metrica del Rombo");
  
    Vector2 startingPositions[3] = { { 400.0f, 150.0f }, { 300.0f, 300.0f }, { 500.0f, 300.0f } };
    Vector2 trianglePositions[3] = { startingPositions[0], startingPositions[1], startingPositions[2] };

    int  triangleIndex = -1; 
    bool linesMode = false;

    float handleRadius = 8.0f;
   
    Color coloresTriangulo[4] = { RED, BLUE, GREEN, PURPLE };
    int   colorActual = 0;
   
    Color coloresFondo[3] = { RAYWHITE, DARKGRAY, BEIGE };
    int   fondoActual = 0;

    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        if (IsKeyPressed(KEY_SPACE)) linesMode = !linesMode;
       
        if (IsKeyPressed(KEY_R)) {
            trianglePositions[0] = startingPositions[0];
            trianglePositions[1] = startingPositions[1];
            trianglePositions[2] = startingPositions[2];
        }
       
        if (IsKeyPressed(KEY_C)) {
            colorActual = (colorActual + 1) % 4;
        }
       
        if (IsKeyPressed(KEY_F)) {
            fondoActual = (fondoActual + 1) % 3;
        }

        int mouseX = GetMousePosition().x;
        int mouseY = GetMousePosition().y;
        Vector2 mousePos = GetMousePosition();
      
        float distRomboVertice0 = distanciaRombo(mousePos, trianglePositions[0]);
        
        for (int i = 0; i < 3; i++) {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                float distR = distanciaRombo(mousePos, trianglePositions[i]);
                if (distR < handleRadius) {
                    triangleIndex = i;
                    break;
                }
            }
        }

        if (triangleIndex != -1) {
            Vector2* position = &trianglePositions[triangleIndex];
            if ((mousePos.x > 0) && (mousePos.x < screenWidth))  position->x = mousePos.x;
            if ((mousePos.y > 0) && (mousePos.y < screenHeight)) position->y = mousePos.y;
        }
       
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) triangleIndex = -1;

        BeginDrawing();
        ClearBackground(coloresFondo[fondoActual]);

        
        if (linesMode) {
            rlBegin(RL_LINES);
            rlColor4f(1.0, 0.0, 0.0, 1.0);
            rlVertex2f(trianglePositions[0].x, trianglePositions[0].y);
            rlColor4f(0.0, 1.0, 0.0, 1.0);
            rlVertex2f(trianglePositions[1].x, trianglePositions[1].y);

            rlColor4f(0.0, 1.0, 0.0, 1.0);
            rlVertex2f(trianglePositions[1].x, trianglePositions[1].y);
            rlColor4f(0.0, 0.0, 1.0, 1.0);
            rlVertex2f(trianglePositions[2].x, trianglePositions[2].y);

            rlColor4f(0.0, 0.0, 1.0, 1.0);
            rlVertex2f(trianglePositions[2].x, trianglePositions[2].y);
            rlColor4f(1.0, 0.0, 0.0, 1.0);
            rlVertex2f(trianglePositions[0].x, trianglePositions[0].y);
            rlEnd();
        }
        else {
            Color c = coloresTriangulo[colorActual];
            DrawTriangle(trianglePositions[0], trianglePositions[1], trianglePositions[2], c);
        }
       
        for (int i = 0; i < 3; i++) {
           
            float distR = distanciaRombo(mousePos, trianglePositions[i]);
            if (distR < handleRadius) {
                DrawCircleV(trianglePositions[i], handleRadius, ColorAlpha(DARKGRAY, 0.5f));
            }

            if (i == triangleIndex) DrawCircleV(trianglePositions[i], handleRadius, DARKGRAY);

            Color colorVertice = (i == 0) ? BLUE : DARKGRAY;
            DrawCircleLinesV(trianglePositions[i], handleRadius, colorVertice);
        }
       
        DrawRectangle(5, 5, 400, 120, ColorAlpha(BLACK, 0.4f));
        DrawText(TextFormat("Dist. Rombo al vertice azul: %.1f", distRomboVertice0),10, 10, 18, BLUE);  
        DrawText("MOUSE: Click y arrastrar un vertice", 10, 35, 16, LIGHTGRAY);
        DrawText("R: Resetear vertices", 10, 55, 16, LIGHTGRAY);
        DrawText("ESPACIO: Alternar linea/relleno", 10, 75, 16, LIGHTGRAY);
        DrawText("C: Cambiar color del triangulo", 10, 95, 16, LIGHTGRAY);
        DrawText("F: Cambiar color del fondo", 10, 115, 16, LIGHTGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}