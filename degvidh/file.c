#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

int main(void)
{
    srand(time(NULL));
    const int screenWidth = 800;
    const int screenHeight = 800;

    InitWindow(screenWidth, screenHeight, "Snake Game by degvidh");
    SetTargetFPS(90);               // Set our game to run at 60 frames-per-second

    // game parameters

    int direction = 0; 
    float timer = 0;
    float moveInterval = 0.4f;
    int step = 40;

    // snake

    Rectangle snake[400];

    snake[0] = (Rectangle){400, 400, 40, 40};

    int length = 1;

    // food

    Rectangle food = {
        GetRandomValue(0, 19) * 40,
        GetRandomValue(0, 19) * 40,
        40, 40
    };

    // colors

    Color snakeColor = {129, 178, 154, 255};
    Color bgColor    = {232, 239, 223, 255};
    Color foodColor  = {242, 156, 156, 255};

    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        BeginDrawing();

            // changing bg color like in opengl tbr
            ClearBackground(bgColor);
            // the score text 
            DrawText(TextFormat("Score: %d", length), 10, 10, 40, foodColor);

            // direction you are allowed to go

            if (IsKeyPressed(KEY_D) && direction != 1)
                direction = 0;

            if (IsKeyPressed(KEY_A) && direction != 0)
                direction = 1;

            if (IsKeyPressed(KEY_W) && direction != 3)
                direction = 2;

            if (IsKeyPressed(KEY_S) && direction != 2)
                direction = 3;

            // the moving logic

            timer += GetFrameTime();

            if (timer >= moveInterval)
            {
                timer -= moveInterval;

                // Remember the tail's previous position
                Rectangle oldTail = snake[length - 1];

                // Move every body segment forward
                for (int i = length - 1; i > 0; i--)
                {
                    snake[i] = snake[i - 1];
                }

                // Move the head
                if (direction == 0)
                    snake[0].x += step;

                if (direction == 1)
                    snake[0].x -= step;

                if (direction == 2)
                    snake[0].y -= step;

                if (direction == 3)
                    snake[0].y += step;

                // Check if the head ate food
                if (CheckCollisionRecs(snake[0], food))
                {
                    // Add a new segment at the old tail
                    if (length < 400)
                    {
                        snake[length] = oldTail;
                        length++;
                    }

                    // Generate new food
                    food.x = GetRandomValue(0, 19) * step;
                    food.y = GetRandomValue(0, 19) * step;
                }
            }

            if (snake[0].x < 0 || snake[0].y < 0 || snake[0].x + 45 > screenWidth || snake[0].y + 45 > screenHeight) {
                printf("Game Over :(");
                return 0;
            }

            if (CheckCollisionRecs(snake[0], food))
            {
                length++;
                food.x = GetRandomValue(0, screenWidth / step - 1) * step;
                food.y = GetRandomValue(0, screenHeight / step - 1) * step;
            }

            for (int i = 0; i < length; i++){
                DrawRectangleRounded(snake[i], 0.3f, 8, snakeColor);
            }

            DrawRectangleRounded(food, 0.99f, 8, foodColor);

        EndDrawing();
    }

    CloseWindow();        // Close window and OpenGL context

    return 0;
}