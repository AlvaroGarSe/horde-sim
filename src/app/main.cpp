#include "raylib.h"
#include "sim/simulation.h"

int main()
{
    Simulation sim(10);
    sim.playerX = 1000;
    sim.playerY = 700;
    sim.enemySpeed = 2;

    Enemies& enemies = sim.enemies;
    
    enemies.createEnemy(10, 900, 500);


    InitWindow(1280, 720, "Horde");

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);

        // UPDATE
        sim.update(1.0f / 60.0f);

        DrawCircle((int)enemies.posX[0], (int)enemies.posY[0], 5, RED);
        DrawCircle((int)sim.playerX, (int)sim.playerY, 5, GREEN);

        DrawFPS(10, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
