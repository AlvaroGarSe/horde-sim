#include "raylib.h"
#include "sim/simulation.h"
#include <algorithm>

int main()
{
    Simulation sim(10);
    sim.playerX = 1000;
    sim.playerY = 700;
    sim.enemySpeed = 60;

    Enemies& enemies = sim.enemies;
    
    enemies.createEnemy(10, 900, 500);

    InitWindow(1280, 720, "Horde");

    float frameTime = 0;
    float frameAccumulator = 0;
    const float dt = 1.0f / 60.0f;

    SetTargetFPS(144);

    while (!WindowShouldClose())
    {
        frameTime = std::min(GetFrameTime(), 0.25f);
        frameAccumulator += frameTime;  
        // UPDATE
        while (frameAccumulator >= dt) {
            sim.update(dt);
            frameAccumulator -= dt;
        }

        // DRAWING
        BeginDrawing();
        ClearBackground(BLACK);

        const float alpha = frameAccumulator / dt;

        for (int i = 0; i < enemies.count; i++)
        {
            const float drawX = enemies.prevX[i] + (enemies.posX[i] - enemies.prevX[i]) * alpha;
            const float drawY = enemies.prevY[i] + (enemies.posY[i] - enemies.prevY[i]) * alpha;
            DrawCircleV(Vector2(drawX, drawY), 5.0f, RED);
        }
        DrawCircleV(Vector2(sim.playerX, sim.playerY), 5.0f, GREEN);

        DrawFPS(10, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
