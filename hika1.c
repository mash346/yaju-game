#include <raylib.h>

int main(void)
{
    InitWindow(800, 450, "My Game");

    //プレイヤー画像読み込み
    Image playerImage = LoadImage("player.png");

    ImageColorReplace(&playerImage, WHITE, BLANK);

    Texture2D yaju = LoadTextureFromImage(playerImage);

    UnloadImage(playerImage);

    //敵画像読み込み
    Image enemyImage = LoadImage("enemy.png");

    ImageColorReplace(&enemyImage, WHITE, BLANK);

    Texture2D enemy1 = LoadTextureFromImage(enemyImage);

    UnloadImage(enemyImage);

    //背景画像
    Image backgroundImage = LoadImage("background.png");

    Texture2D background = LoadTextureFromImage(backgroundImage);

    UnloadImage(backgroundImage);

    

    int playerX = 375;
    int playerY = 200;

    int enemyX = 100;
    int enemyY = 100;

    int enemy2X = 600;
    int enemy2Y = 300;

    int enemySpeed =2;

    int gameOver = 0;
    int gameStarted = 0;

    // スコア
    float survivalTime = 0.0f;
    int score = 0;

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        
        if (gameStarted == 0 && IsKeyPressed(KEY_SPACE))
    {
        gameStarted = 1;
    }
        // ゲーム中
        if (gameOver == 0 && gameStarted == 1)
        {
            // プレイヤー移動
            if (IsKeyDown(KEY_RIGHT) && playerX < 750)
            {
                playerX += 5;
            }

            if (IsKeyDown(KEY_LEFT) && playerX > 0)
            {
                playerX -= 5;
            }

            if (IsKeyDown(KEY_UP) && playerY > 0)
            {
                playerY -= 5;
            }

            if (IsKeyDown(KEY_DOWN) && playerY < 400)
            {
                playerY += 5;
            }

            // 敵がプレイヤーを追いかける
            if (enemyX < playerX)
            {
                enemyX += enemySpeed;
            }

            if (enemyX > playerX)
            {
                enemyX -= enemySpeed;
            }

            if (enemyY < playerY)
            {
                enemyY += enemySpeed;
            }

            if (enemyY > playerY)
            {
                enemyY -= enemySpeed;
            }
//敵２
            if (enemy2X < playerX)
        {
            enemy2X += 2;
        }   

        if (enemy2X > playerX)
        {
            enemy2X -= 2;
        }

        if (enemy2Y < playerY)
        {
            enemy2Y += 2;
        }

        if (enemy2Y > playerY)
        {
            enemy2Y -= 2;
        }

            // 当たり判定
            if (CheckCollisionRecs(
                (Rectangle){playerX, playerY, 50, 50},
                (Rectangle){enemyX, enemyY, 50, 50}))
            {
                gameOver = 1;
            }
            if (CheckCollisionRecs(
                (Rectangle){playerX, playerY, 50, 50},
                (Rectangle){enemy2X, enemy2Y, 50, 50}))
            {
                gameOver = 1;
            }

             // 生存時間を計測
            survivalTime += GetFrameTime();

            // スコアに変換
            score = (int)survivalTime;

        }

        // Rキーでリスタート
        if (gameOver == 1 && IsKeyPressed(KEY_R))
        {
            playerX = 375;
            playerY = 200;

            enemyX = 100;
            enemyY = 100;

            enemy2X = 600;
            enemy2Y = 300;

            survivalTime = 0.0f;
            score = 0;

            gameOver = 0;
        }

        // 描画
        BeginDrawing();

        ClearBackground(RAYWHITE);
        DrawTexturePro(
        background,
        (Rectangle){0, 0, background.width, background.height},
        (Rectangle){0, 0, 800, 450},
        (Vector2){0, 0},
        0.0f,
        WHITE
    );

        if (gameStarted == 0)
    {
        DrawText("MY GAME", 300, 100, 50, BLACK);
        DrawText("PRESS SPACE TO START", 260, 180, 20, BLACK);
    }

        DrawTexturePro(
    yaju,
    (Rectangle){0, 0, yaju.width, yaju.height},
    (Rectangle){playerX, playerY, 50, 50},
    (Vector2){0, 0},
    0.0f,
    WHITE
);

    DrawTexturePro(
    enemy1,
    (Rectangle){0, 0, enemy1.width, enemy1.height},
    (Rectangle){enemyX, enemyY, 50, 50},
    (Vector2){0, 0},
    0.0f,
    WHITE
);
    DrawTexturePro(
    enemy1,
    (Rectangle){0, 0, enemy1.width, enemy1.height},
    (Rectangle){enemy2X, enemy2Y, 50, 50},
    (Vector2){0, 0},
    0.0f,
    WHITE
);
        DrawText(TextFormat("SCORE: %d", score), 20, 20, 20, BLACK);


        if (gameOver == 1)
        {
            DrawText("GAME OVER", 300, 180, 40, RED);
            DrawText("Press R to Restart", 280, 230, 20, BLACK);
            
        }

        EndDrawing();
    }

    UnloadTexture(yaju);
    UnloadTexture(enemy1);
    UnloadTexture(background);
    CloseWindow();

    return 0;
}