
#include "raylib.h"
#include "rlgl.h"
#include <cmath>
#include <stdio.h>
#include <stdbool.h>
#include <cstdlib>

void DrawCircleV_rlgl(Vector2 center, float radius, Color color) {
    int segments = 36;
    float step = 360.0f / segments;
    float r = (float)color.r / 255.0f;
    float g = (float)color.g / 255.0f;
    float b = (float)color.b / 255.0f;
    float a = (float)color.a / 255.0f;
    rlBegin(RL_TRIANGLES);
    rlColor4f(r, g, b, a);
    for (int i = 0; i < segments; i++) {
        rlVertex2f(center.x, center.y);
        rlVertex2f(center.x + cosf(DEG2RAD * (step * i)) * radius,
            center.y + sinf(DEG2RAD * (step * i)) * radius);
        rlVertex2f(center.x + cosf(DEG2RAD * (step * (i + 1))) * radius,
            center.y + sinf(DEG2RAD * (step * (i + 1))) * radius);
    }
    rlEnd();
}

void DrawPlane(Vector2 pos, float angle, bool motorActivo, float escudo) {
    Vector2 nose = { 30,  0 };
    Vector2 noseL = { 10, -8 };
    Vector2 noseR = { 10,  8 };
    Vector2 tail = { -25, 0 };

    rlPushMatrix();
    rlTranslatef(pos.x, pos.y, 0.0f);
    rlRotatef(angle, 0.0, 0.0, 1.0);

    if (motorActivo) {
        rlPushMatrix();
        rlTranslatef(-25.0f, 0.0f, 0.0f);
        rlBegin(RL_TRIANGLES);
        rlColor4f(1.0f, 0.5f, 0.0f, 1.0f);
        rlVertex2f(0.0f, 4.0f);
        rlVertex2f(0.0f, -4.0f);
        rlVertex2f(-15.0f, 0.0f);
        rlEnd();
        rlBegin(RL_TRIANGLES);
        rlColor4f(1.0f, 1.0f, 0.0f, 0.8f);
        rlVertex2f(0.0f, 2.0f);
        rlVertex2f(0.0f, -2.0f);
        rlVertex2f(-10.0f, 0.0f);
        rlEnd();
        rlPopMatrix();
    }

    rlBegin(RL_TRIANGLES);
    rlColor4f(0.0, 0.0, 0.0, 1.0);
    rlVertex2f(5.0, 0.0);
    rlVertex2f(-5.0, -5.0);
    rlVertex2f(-5.0, 5.0);
    rlEnd();

    rlBegin(RL_TRIANGLES);
    rlColor4f(0.0, 0.0, 1.0, 1.0);
    rlVertex2f(nose.x, nose.y);
    rlVertex2f(noseL.x, noseL.y);
    rlVertex2f(noseR.x, noseR.y);
    rlEnd();
    rlBegin(RL_QUADS);
    rlColor4f(0.0, 0.0, 1.0, 1.0);
    rlVertex2f(noseL.x, noseL.y);
    rlVertex2f(tail.x, tail.y - 10);
    rlVertex2f(tail.x, tail.y + 10);
    rlVertex2f(noseR.x, noseR.y);
    rlEnd();

    rlBegin(RL_TRIANGLES);
    rlColor4f(0.5, 0.5, 1.0, 1.0);
    rlVertex2f(noseR.x, noseR.y);
    rlVertex2f(0.0, noseR.y);
    rlVertex2f(0.0, 30.0);
    rlEnd();

    rlPushMatrix();
    rlScalef(1.0, -1.0, 1.0);
    rlBegin(RL_TRIANGLES);
    rlColor4f(0.7, 0.7, 1.0, 1.0);
    rlVertex2f(noseR.x, noseR.y);
    rlVertex2f(0.0, noseR.y);
    rlVertex2f(0.0, 30.0);
    rlEnd();
    rlPopMatrix();

    rlPushMatrix();
    rlScalef(2.0, 1.0, 1.0);
    DrawCircleV_rlgl({ 0, 0 }, 8.0, { 200, 200, 0, 255 });
    rlPopMatrix();

    rlPushMatrix();
    rlTranslatef(nose.x - 2.0f, 0.0f, 0.0f);
    DrawCircleV_rlgl({ 0, 0 }, 4.0f, { 255, 255, 150, 255 });
    rlPopMatrix();

    if (escudo > 0) {
        unsigned char alpha = (unsigned char)(40 + (escudo / 100.0f) * 120);
        Color colorEscudo = { 100, 200, 255, alpha };
        DrawCircleV_rlgl({ 0, 0 }, 38.0f, colorEscudo);
    }

    rlBegin(RL_QUADS);
    rlColor4f(0.0, 0.0, 0.0, 1.0);
    rlVertex2f(5.0, 5.0);
    rlVertex2f(5.0, -5.0);
    rlVertex2f(-5.0, -5.0);
    rlVertex2f(-5.0, 5.0);
    rlEnd();

    rlPopMatrix();
}

void DrawEnemigo(Vector2 pos, float angle) {
    rlPushMatrix();
    rlTranslatef(pos.x, pos.y, 0.0f);
    rlRotatef(angle, 0.0, 0.0, 1.0);
    rlBegin(RL_TRIANGLES);
    rlColor4f(1.0, 0.0, 0.0, 1.0);
    rlVertex2f(20.0, 0.0);
    rlVertex2f(-10.0, -12.0);
    rlVertex2f(-10.0, 12.0);
    rlEnd();
    rlBegin(RL_TRIANGLES);
    rlColor4f(0.6, 0.0, 0.0, 1.0);
    rlVertex2f(20.0, 0.0);
    rlVertex2f(-10.0, -6.0);
    rlVertex2f(-10.0, 6.0);
    rlEnd();
    rlPopMatrix();
}


void DrawBala(Vector2 pos) {
    DrawCircleV_rlgl(pos, 5.0f, { 255, 255, 0, 255 });
}


void DrawBarra(float x, float y, float ancho, float alto,
    float valor, float maximo, Color colorFondo, Color colorBarra, const char* label) {
    DrawRectangle((int)x, (int)y, (int)ancho, (int)alto, colorFondo);
    float fill = (valor / maximo) * ancho;
    if (fill < 0) fill = 0;
    DrawRectangle((int)x, (int)y, (int)fill, (int)alto, colorBarra);
    DrawRectangleLines((int)x, (int)y, (int)ancho, (int)alto, WHITE);
    DrawText(label, (int)x, (int)(y - 18), 16, WHITE);
}

void ResetJuego(Vector2& tankPos, float& tankAngle, bool& motorActivo,
    float& escudo, float& vida,
    Vector2& enemigoPos, Vector2& enemigoVel, float& enemigoAngle,
    bool& balaActiva, int screenWidth, int screenHeight) {
    tankPos = { 400, 300 };
    tankAngle = 0;
    motorActivo = true;
    escudo = 100.0f;
    vida = 100.0f;
    enemigoPos = { 150, 150 };
    enemigoVel = { 2.5f, 1.8f };
    enemigoAngle = 0;
    balaActiva = false;
}

int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "TP2 Avion con rlgl");

    srand(42);

    Texture2D texture = LoadTexture("resources/raylib_logo.png");

    Vector2 tankPos = { 400, 300 };
    float   tankAngle = 0;
    float   tankSpeed = 3.0f;
    float   tankTurnSpeed = 1.5f;
    float   turretAngle = 0;
    bool    motorActivo = true;

    float escudoMax = 100.0f;
    float vidaMax = 100.0f;
    float escudo = escudoMax;  
    float vida = vidaMax;    
    float danioPorContacto = 20.0f; 
    float timerInvulnerable = 0.0f; 

    Vector2 enemigoPos = { 150, 150 };
    Vector2 enemigoVel = { 2.5f, 1.8f };
    float   enemigoAngle = 0;

    Vector2 balaPos = { 0, 0 };
    Vector2 balaVel = { 0, 0 };
    bool    balaActiva = false;
    float   balaSpeed = 10.0f;

    float tiempoTotal = 0.0f;
    int   puntaje = 0;
    bool  juegoTerminado = false;

    rlDisableBackfaceCulling();
    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        float dt = GetFrameTime();

        if (!juegoTerminado) {
            tiempoTotal += dt;

            if (timerInvulnerable > 0) timerInvulnerable -= dt;

            if (IsKeyDown(KEY_LEFT))  tankAngle -= tankTurnSpeed;
            if (IsKeyDown(KEY_RIGHT)) tankAngle += tankTurnSpeed;

            if (IsKeyDown(KEY_UP)) {
                tankPos.x += cosf(DEG2RAD * tankAngle) * tankSpeed;
                tankPos.y += sinf(DEG2RAD * tankAngle) * tankSpeed;
                if (tankPos.x > screenWidth)  tankPos.x = screenWidth;
                if (tankPos.x < 0) tankPos.x = 0;
                if (tankPos.y > screenHeight) tankPos.y = screenHeight;
                if (tankPos.y < 0) tankPos.y = 0;
            }

            if (IsKeyDown(KEY_Q)) turretAngle -= tankTurnSpeed;
            if (IsKeyDown(KEY_E)) turretAngle += tankTurnSpeed;
            
            if (IsKeyPressed(KEY_M)) motorActivo = !motorActivo;
           
            if (IsKeyPressed(KEY_SPACE) && !balaActiva) {
                balaActiva = true;
                balaPos = tankPos;
                balaVel.x = cosf(DEG2RAD * tankAngle) * balaSpeed;
                balaVel.y = sinf(DEG2RAD * tankAngle) * balaSpeed;
            }

            if (balaActiva) {
                balaPos.x += balaVel.x;
                balaPos.y += balaVel.y;

                if (balaPos.x < 0 || balaPos.x > screenWidth ||
                    balaPos.y < 0 || balaPos.y > screenHeight) {
                    balaActiva = false;
                }

                float dx = balaPos.x - enemigoPos.x;
                float dy = balaPos.y - enemigoPos.y;
                float dist = sqrtf(dx * dx + dy * dy);
                if (dist < 20.0f) {
                    balaActiva = false;
                    puntaje++;
                    enemigoPos.x = (float)(50 + rand() % (screenWidth - 100));
                    enemigoPos.y = (float)(50 + rand() % (screenHeight - 100));
                    enemigoVel.x = (rand() % 2 == 0 ? 1 : -1) * (1.5f + (rand() % 20) / 10.0f);
                    enemigoVel.y = (rand() % 2 == 0 ? 1 : -1) * (1.5f + (rand() % 20) / 10.0f);
                }
            }

            enemigoPos.x += enemigoVel.x;
            enemigoPos.y += enemigoVel.y;
            enemigoAngle += 2.0f;
            if (enemigoPos.x > screenWidth - 20 || enemigoPos.x < 20) enemigoVel.x *= -1;
            if (enemigoPos.y > screenHeight - 20 || enemigoPos.y < 20) enemigoVel.y *= -1;

            float dxAv = tankPos.x - enemigoPos.x;
            float dyAv = tankPos.y - enemigoPos.y;
            float distAv = sqrtf(dxAv * dxAv + dyAv * dyAv);
            if (distAv < 45.0f && timerInvulnerable <= 0) {
                timerInvulnerable = 1.5f; 

                if (escudo > 0) {
                    escudo -= danioPorContacto;
                    if (escudo < 0) {
                        vida += escudo; 
                        escudo = 0;
                    }
                }
                else {
                    vida -= danioPorContacto;
                }

                if (vida <= 0) {
                    vida = 0;
                    juegoTerminado = true;
                }

                enemigoPos.x = (float)(50 + rand() % (screenWidth - 100));
                enemigoPos.y = (float)(50 + rand() % (screenHeight - 100));
            }
        }

        if (IsKeyPressed(KEY_R)) {
            ResetJuego(tankPos, tankAngle, motorActivo,escudo, vida, enemigoPos, enemigoVel, enemigoAngle,balaActiva, screenWidth, screenHeight);
            tiempoTotal = 0.0f;
            puntaje = 0;
            juegoTerminado = false;
        }

        BeginDrawing();
        ClearBackground(LIME);

        DrawTexture(texture, screenWidth / 2 - texture.width / 2, screenHeight / 2 - texture.height / 2, WHITE);
           
        DrawEnemigo(enemigoPos, enemigoAngle);
        if (balaActiva) DrawBala(balaPos);
        DrawPlane(tankPos, tankAngle, motorActivo, escudo);

        DrawBarra(10, screenHeight - 60, 200, 18,escudo, escudoMax, DARKBLUE, SKYBLUE, "ESCUDO");
            
        DrawBarra(10, screenHeight - 30, 200, 18,vida, vidaMax, MAROON, RED, "VIDA");
            
        DrawRectangle(0, 0, 310, 155, ColorAlpha(BLACK, 0.5f));
        DrawText("LEFT/RIGHT: girar avion", 10, 10, 17, RAYWHITE);
        DrawText("UP: avanzar", 10, 30, 17, RAYWHITE);
        DrawText("Q/E: rotar metralla", 10, 50, 17, RAYWHITE);
        DrawText("M: motor  |  ESPACIO: disparar", 10, 70, 17, RAYWHITE);
        DrawText("R: reiniciar", 10, 90, 17, RAYWHITE);
        DrawText(TextFormat("Motor: %s", motorActivo ? "ON" : "OFF"),10, 110, 17, motorActivo ? GREEN : RED);
        DrawText(TextFormat("Puntaje: %d", puntaje), 10, 128, 17, YELLOW);
        DrawText(TextFormat("Tiempo: %.1f s", tiempoTotal), 10, 146, 17, YELLOW);

        if (juegoTerminado) {
            DrawRectangle(0, 0, screenWidth, screenHeight, ColorAlpha(BLACK, 0.65f));
            const char* msgOver = "GAME OVER";
            int twOver = MeasureText(msgOver, 60);
            DrawText(msgOver, screenWidth / 2 - twOver / 2, screenHeight / 2 - 60, 60, RED);
            DrawText(TextFormat("Puntaje final: %d", puntaje),screenWidth / 2 - 100, screenHeight / 2 + 10, 28, WHITE); 
            DrawText("Presiona R para reiniciar",screenWidth / 2 - 140, screenHeight / 2 + 50, 24, LIGHTGRAY);
        }
        EndDrawing();
    }
    UnloadTexture(texture);
    CloseWindow();
    return 0;
}
