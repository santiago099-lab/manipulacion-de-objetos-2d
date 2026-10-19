
#include "raylib.h"
#include "rlgl.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include <fstream>


static const char* FS_GLOW = R"(#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
uniform vec4 colDiffuse;
uniform float time;
out vec4 finalColor;
void main() {
    vec4 c = texture(texture0, fragTexCoord) * colDiffuse * fragColor;
    float pulso = 0.5 + 0.5 * sin(time * 10.0);
    c.rgb = mix(c.rgb, vec3(1.0, 1.0, 0.7), pulso * 0.7);
    finalColor = c;
}
)";


static const char* FS_TINTE = R"(#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
uniform vec4 colDiffuse;
uniform float time;
out vec4 finalColor;
void main() {
    vec4 c = texture(texture0, fragTexCoord) * colDiffuse * fragColor;
    float pulso = 0.5 + 0.5 * sin(time * 5.0);
    c.r = min(1.0, c.r + pulso * 0.5);
    c.g *= (1.0 - pulso * 0.6);
    c.b *= (1.0 - pulso * 0.6);
    finalColor = c;
}
)";


static const char* FS_CIELO = R"(#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
uniform vec4 colDiffuse;
uniform float time;
out vec4 finalColor;
void main() {
    vec2 uv = fragTexCoord;
    uv.x = fract(uv.x + time * 0.01);
    vec4 c = texture(texture0, uv) * colDiffuse * fragColor;
    float brillo = 0.05 * sin(time * 0.8 + fragTexCoord.y * 6.0);
    c.rgb += vec3(brillo * 0.5, brillo * 0.7, brillo);
    finalColor = vec4(c.rgb, 1.0);
}
)";


bool EsJpgDisfrazado(const std::string& ruta) {
    std::ifstream f(ruta, std::ios::binary);
    unsigned char b[2] = { 0, 0 };
    f.read((char*)b, 2);
    return b[0] == 0xFF && b[1] == 0xD8;
}


Texture2D CargarTexturaAvion(std::string& rutaUsada, std::string& aviso) {
    std::string carpetaMain = GetDirectoryPath(__FILE__); 

    std::vector<std::string> rutas = {
        carpetaMain + "/avion.png",
        carpetaMain + "/resources/avion.png",
        carpetaMain + "/avion.png.png",
        carpetaMain + "/resources/avion.png.png",
        "avion.png", "resources/avion.png",
        "../avion.png", "../resources/avion.png",
        "../../avion.png", "../../resources/avion.png"
    };

    Texture2D tex = { 0 };
    rutaUsada = "";
    aviso = "";

    for (const std::string& r : rutas) {
        const char* ruta = r.c_str();
        if (!FileExists(ruta)) continue;

        if (EsJpgDisfrazado(r)) {
            aviso = "avion.png es un JPG por dentro: abrilo con Paint y Guardar como -> PNG";
            continue;
        }

        Image img = LoadImage(ruta);
        if (img.data == nullptr) {
            aviso = "Se encontro avion.png pero no se pudo leer: " + r;
            continue;
        }

        
        ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        Color* px = (Color*)img.data;
        int total = img.width * img.height;
        for (int i = 0; i < total; i++) {
            
            if (px[i].r < 50 && px[i].g < 50 && px[i].b < 60) px[i].a = 0;
        }

        tex = LoadTextureFromImage(img);
        UnloadImage(img);
        rutaUsada = r;
        aviso = "";
        break;
    }

    if (tex.id == 0 && aviso.empty()) {
        aviso = std::string("No se encontro avion.png. Carpeta de trabajo: ") + GetWorkingDirectory();
    }
    return tex;
}


Texture2D GenerarTexturaFondo(int w, int h) {
    Image img = GenImageColor(w, h, BLACK);

    const int CANT_NUBES = 25;
    int nubeX[CANT_NUBES], nubeY[CANT_NUBES], nubeR[CANT_NUBES];
    for (int k = 0; k < CANT_NUBES; k++) {
        nubeX[k] = rand() % w;
        nubeY[k] = rand() % (h * 2 / 3);
        nubeR[k] = 25 + rand() % 35;
    }

    for (int y = 0; y < h; y++) {
        float t = (float)y / (float)(h - 1);
        
        float baseR = 10.0f + t * 20.0f;
        float baseG = 15.0f + t * 90.0f;
        float baseB = 45.0f + t * 150.0f;

        for (int x = 0; x < w; x++) {
            
            float nube = 0.0f;
            for (int k = 0; k < CANT_NUBES; k++) {
                float dx = (x - nubeX[k]) / (nubeR[k] * 1.8f);
                float dy = (y - nubeY[k]) / (float)nubeR[k];
                float d = dx * dx + dy * dy;
                if (d < 1.0f && 1.0f - d > nube) nube = 1.0f - d;
            }
            nube *= 0.55f;

            Color c = {
                (unsigned char)(baseR + (230.0f - baseR) * nube),
                (unsigned char)(baseG + (235.0f - baseG) * nube),
                (unsigned char)(baseB + (250.0f - baseB) * nube),
                255
            };
            ImageDrawPixel(&img, x, y, c);
        }
    }

    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);
    return tex;
}




void DrawCircleV_rlgl(Vector2 center, float radius, Color color) {
    int segments = 36;
    float step = 360.0f / segments;
    rlBegin(RL_TRIANGLES);
    rlColor4ub(color.r, color.g, color.b, color.a);
    for (int i = 0; i < segments; i++) {
        rlVertex2f(center.x, center.y);
        rlVertex2f(center.x + cosf(DEG2RAD * (step * i)) * radius,
            center.y + sinf(DEG2RAD * (step * i)) * radius);
        rlVertex2f(center.x + cosf(DEG2RAD * (step * (i + 1))) * radius,
            center.y + sinf(DEG2RAD * (step * (i + 1))) * radius);
    }
    rlEnd();
}


void DrawAvionRlgl(Vector2 pos, float angle) {
    rlPushMatrix();
    rlTranslatef(pos.x, pos.y, 0.0f);
    rlRotatef(angle, 0.0f, 0.0f, 1.0f);
    rlBegin(RL_TRIANGLES);
    rlColor4f(0.0f, 0.0f, 1.0f, 1.0f);
    rlVertex2f(30.0f, 0.0f); rlVertex2f(-25.0f, -10.0f); rlVertex2f(-25.0f, 10.0f);
    rlColor4f(0.6f, 0.6f, 1.0f, 1.0f);
    rlVertex2f(10.0f, 0.0f); rlVertex2f(-5.0f, 0.0f); rlVertex2f(-5.0f, 30.0f);
    rlVertex2f(10.0f, 0.0f); rlVertex2f(-5.0f, -30.0f); rlVertex2f(-5.0f, 0.0f);
    rlEnd();
    rlPopMatrix();
}


void DrawAvion(Vector2 pos, float angle, bool motorActivo, float escudo,
    Texture2D texAvion, bool parpadeo) {
    const float TAM = 70.0f; 

    
    if (motorActivo) {
        rlPushMatrix();
        rlTranslatef(pos.x, pos.y, 0.0f);
        rlRotatef(angle, 0.0f, 0.0f, 1.0f);
        rlTranslatef(-TAM * 0.45f, 0.0f, 0.0f);
        rlBegin(RL_TRIANGLES);
        rlColor4f(1.0f, 0.5f, 0.0f, 1.0f);
        rlVertex2f(0.0f, 6.0f); rlVertex2f(0.0f, -6.0f); rlVertex2f(-18.0f, 0.0f);
        rlColor4f(1.0f, 1.0f, 0.0f, 0.9f);
        rlVertex2f(0.0f, 3.0f); rlVertex2f(0.0f, -3.0f); rlVertex2f(-11.0f, 0.0f);
        rlEnd();
        rlPopMatrix();
    }

    
    Color tinte = parpadeo ? Fade(WHITE, 0.35f) : WHITE;
    if (texAvion.id != 0) {
        Rectangle src = { 0, 0, (float)texAvion.width, (float)texAvion.height };
        Rectangle dst = { pos.x, pos.y, TAM, TAM };
        Vector2 origen = { TAM / 2.0f, TAM / 2.0f };
        
        DrawTexturePro(texAvion, src, dst, origen, angle + 90.0f, tinte);
    }
    else {
        DrawAvionRlgl(pos, angle);
    }

    
    if (escudo > 0) {
        unsigned char alpha = (unsigned char)(30 + (escudo / 100.0f) * 70);
        DrawCircleV_rlgl(pos, 45.0f, { 100, 200, 255, alpha });
    }
}


void DrawEnemigo(Vector2 pos, float angle) {
    rlPushMatrix();
    rlTranslatef(pos.x, pos.y, 0.0f);
    rlRotatef(angle, 0.0f, 0.0f, 1.0f);
    rlBegin(RL_TRIANGLES);
    rlColor4f(1.0f, 0.2f, 0.2f, 1.0f);
    rlVertex2f(20.0f, 0.0f); rlVertex2f(-10.0f, -12.0f); rlVertex2f(-10.0f, 12.0f);
    rlColor4f(0.6f, 0.0f, 0.0f, 1.0f);
    rlVertex2f(20.0f, 0.0f); rlVertex2f(-10.0f, -6.0f); rlVertex2f(-10.0f, 6.0f);
    rlEnd();
    rlPopMatrix();
}


void DrawBarra(float x, float y, float ancho, float alto, float valor, float maximo,
    Color colorFondo, Color colorBarra, const char* texto) {
    float relleno = (valor / maximo) * ancho;
    if (relleno < 0) relleno = 0;
    DrawText(texto, (int)x, (int)(y - 18), 16, WHITE);
    DrawRectangle((int)x, (int)y, (int)ancho, (int)alto, colorFondo);
    DrawRectangle((int)x, (int)y, (int)relleno, (int)alto, colorBarra);
    DrawRectangleLines((int)x, (int)y, (int)ancho, (int)alto, WHITE);
}


void ReubicarEnemigo(Vector2& pos, Vector2& vel, int w, int h) {
    pos.x = (float)(50 + rand() % (w - 100));
    pos.y = (float)(50 + rand() % (h - 100));
    vel.x = (rand() % 2 == 0 ? 1 : -1) * (1.5f + (rand() % 20) / 10.0f);
    vel.y = (rand() % 2 == 0 ? 1 : -1) * (1.5f + (rand() % 20) / 10.0f);
}


int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "TP3 - Avion con Texturas y Shaders");
    srand((unsigned int)time(nullptr));

    
    std::string rutaAvion, avisoAvion;
    Texture2D texAvion = CargarTexturaAvion(rutaAvion, avisoAvion); 
    Texture2D texFondo = GenerarTexturaFondo(screenWidth, screenHeight); 

   
    Shader shaderGlow = LoadShaderFromMemory(0, FS_GLOW);
    Shader shaderTinte = LoadShaderFromMemory(0, FS_TINTE);
    Shader shaderCielo = LoadShaderFromMemory(0, FS_CIELO);
    int locTiempoGlow = GetShaderLocation(shaderGlow, "time");
    int locTiempoTinte = GetShaderLocation(shaderTinte, "time");
    int locTiempoCielo = GetShaderLocation(shaderCielo, "time");

    Vector2 avionPos = { 400, 300 };
    float   avionAngle = 0;
    const float avionSpeed = 3.0f;
    const float avionGiro = 2.0f;
    bool    motorActivo = true;

    
    const float ESCUDO_MAX = 100.0f;
    const float VIDA_MAX = 100.0f;
    const float DANIO = 20.0f;
    float escudo = ESCUDO_MAX;
    float vida = VIDA_MAX;
    float timerInvulnerable = 0.0f;

    
    Vector2 enemigoPos = { 150, 150 };
    Vector2 enemigoVel = { 2.5f, 1.8f };
    float   enemigoAngle = 0;

    
    Vector2 balaPos = { 0, 0 };
    Vector2 balaVel = { 0, 0 };
    bool    balaActiva = false;
    const float balaSpeed = 10.0f;

    float tiempoJuego = 0.0f;
    int   puntaje = 0;
    bool  juegoTerminado = false;

    rlDisableBackfaceCulling();
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        float t = (float)GetTime();

       
        SetShaderValue(shaderGlow, locTiempoGlow, &t, SHADER_UNIFORM_FLOAT);
        SetShaderValue(shaderTinte, locTiempoTinte, &t, SHADER_UNIFORM_FLOAT);
        SetShaderValue(shaderCielo, locTiempoCielo, &t, SHADER_UNIFORM_FLOAT);

        
        if (!juegoTerminado) {
            tiempoJuego += dt;
            if (timerInvulnerable > 0) timerInvulnerable -= dt;

            
            if (IsKeyDown(KEY_LEFT))  avionAngle -= avionGiro;
            if (IsKeyDown(KEY_RIGHT)) avionAngle += avionGiro;
            if (IsKeyDown(KEY_UP)) {
                avionPos.x += cosf(DEG2RAD * avionAngle) * avionSpeed;
                avionPos.y += sinf(DEG2RAD * avionAngle) * avionSpeed;
                if (avionPos.x < 0) avionPos.x = 0;
                if (avionPos.y < 0) avionPos.y = 0;
                if (avionPos.x > screenWidth)  avionPos.x = (float)screenWidth;
                if (avionPos.y > screenHeight) avionPos.y = (float)screenHeight;
            }

            
            if (IsKeyPressed(KEY_M)) motorActivo = !motorActivo;

            
            if (IsKeyPressed(KEY_SPACE) && !balaActiva) {
                balaActiva = true;
                balaPos = avionPos;
                balaVel = { cosf(DEG2RAD * avionAngle) * balaSpeed,
                            sinf(DEG2RAD * avionAngle) * balaSpeed };
            }

            
            if (balaActiva) {
                balaPos.x += balaVel.x;
                balaPos.y += balaVel.y;
                if (balaPos.x < 0 || balaPos.x > screenWidth ||
                    balaPos.y < 0 || balaPos.y > screenHeight) balaActiva = false;

                float dx = balaPos.x - enemigoPos.x;
                float dy = balaPos.y - enemigoPos.y;
                if (sqrtf(dx * dx + dy * dy) < 22.0f) {
                    balaActiva = false;
                    puntaje++;
                    ReubicarEnemigo(enemigoPos, enemigoVel, screenWidth, screenHeight);
                }
            }

            
            enemigoPos.x += enemigoVel.x;
            enemigoPos.y += enemigoVel.y;
            enemigoAngle += 2.0f;
            if (enemigoPos.x > screenWidth - 20 || enemigoPos.x < 20)  enemigoVel.x *= -1;
            if (enemigoPos.y > screenHeight - 20 || enemigoPos.y < 20) enemigoVel.y *= -1;

            
            float dx = avionPos.x - enemigoPos.x;
            float dy = avionPos.y - enemigoPos.y;
            if (sqrtf(dx * dx + dy * dy) < 45.0f && timerInvulnerable <= 0) {
                timerInvulnerable = 1.5f;
                if (escudo > 0) {
                    escudo -= DANIO;
                    if (escudo < 0) { vida += escudo; escudo = 0; }
                }
                else {
                    vida -= DANIO;
                }
                if (vida <= 0) { vida = 0; juegoTerminado = true; }
                ReubicarEnemigo(enemigoPos, enemigoVel, screenWidth, screenHeight);
            }
        }

        
        if (IsKeyPressed(KEY_R)) {
            avionPos = { 400, 300 }; avionAngle = 0; motorActivo = true;
            escudo = ESCUDO_MAX; vida = VIDA_MAX; timerInvulnerable = 0;
            enemigoPos = { 150, 150 }; enemigoVel = { 2.5f, 1.8f };
            balaActiva = false; tiempoJuego = 0; puntaje = 0;
            juegoTerminado = false;
        }

        
        BeginDrawing();
        ClearBackground(BLACK);

        
        BeginShaderMode(shaderCielo);
        DrawTexture(texFondo, 0, 0, WHITE);
        EndShaderMode();

        
        BeginShaderMode(shaderTinte);
        DrawEnemigo(enemigoPos, enemigoAngle);
        EndShaderMode();

        
        if (balaActiva) {
            BeginShaderMode(shaderGlow);
            DrawCircleV(balaPos, 10.0f, Fade(YELLOW, 0.35f)); 
            DrawCircleV(balaPos, 5.0f, YELLOW);               
            EndShaderMode();
        }

        
        bool parpadeo = timerInvulnerable > 0 && ((int)(t * 10) % 2 == 0);
        DrawAvion(avionPos, avionAngle, motorActivo, escudo, texAvion, parpadeo);

       
        DrawRectangle(0, 0, 320, 170, Fade(BLACK, 0.5f));
        DrawText("LEFT/RIGHT: girar   UP: avanzar", 10, 10, 17, RAYWHITE);
        DrawText("ESPACIO: disparar   M: motor", 10, 30, 17, RAYWHITE);
        DrawText("R: reiniciar", 10, 50, 17, RAYWHITE);
        DrawText(TextFormat("Motor: %s", motorActivo ? "ON" : "OFF"),
            10, 72, 17, motorActivo ? GREEN : RED);
        DrawText(TextFormat("Puntaje: %d", puntaje), 10, 92, 17, YELLOW);
        DrawText(TextFormat("Tiempo: %.1f s", tiempoJuego), 10, 112, 17, YELLOW);
        DrawText("Shaders: Glow (bala) | Tinte (enemigo) | Cielo", 10, 134, 13, LIGHTGRAY);
        if (texAvion.id != 0)
            DrawText("Textura avion: avion.png cargada OK", 10, 150, 13, LIME);
        else {
            DrawText("Textura avion: NO cargada", 10, 150, 13, ORANGE);
            
            DrawRectangle(0, screenHeight - 105, screenWidth, 22, Fade(BLACK, 0.7f));
            DrawText(avisoAvion.c_str(), 8, screenHeight - 101, 14, ORANGE);
        }

        DrawBarra(10, screenHeight - 60, 200, 16, escudo, ESCUDO_MAX, DARKBLUE, SKYBLUE, "ESCUDO");
        DrawBarra(10, screenHeight - 25, 200, 16, vida, VIDA_MAX, MAROON, RED, "VIDA");

        if (juegoTerminado) {
            DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.65f));
            const char* msg = "GAME OVER";
            DrawText(msg, screenWidth / 2 - MeasureText(msg, 60) / 2, screenHeight / 2 - 60, 60, RED);
            const char* fin = TextFormat("Puntaje final: %d", puntaje);
            DrawText(fin, screenWidth / 2 - MeasureText(fin, 28) / 2, screenHeight / 2 + 10, 28, WHITE);
            const char* rei = "Presiona R para reiniciar";
            DrawText(rei, screenWidth / 2 - MeasureText(rei, 24) / 2, screenHeight / 2 + 50, 24, LIGHTGRAY);
        }

        EndDrawing();
    }

    
    if (texAvion.id != 0) UnloadTexture(texAvion);
    UnloadTexture(texFondo);
    UnloadShader(shaderGlow);
    UnloadShader(shaderTinte);
    UnloadShader(shaderCielo);
    CloseWindow();
    return 0;
}