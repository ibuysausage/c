#include "raylib.h"

int main(void)
{
  const int screenWidth = 500;
  const int screenHeight = 500;

  unsigned int letterCount = 0;
  char input[10 + 1] = "\0";
  SetTargetFPS(60);

  InitWindow(screenWidth, screenHeight, "main");

  while(!WindowShouldClose())
    {

      int key = GetCharPressed();

      while(key > 0)
        {
          input[letterCount] = (char)key;
          input[letterCount + 1] = '\0';
          letterCount++;

          key = GetCharPressed();
        }

      BeginDrawing();
      Rectangle textBox = { screenWidth / 2.0f - 110, 400, 225, 50 };
      ClearBackground(BLACK);
      DrawText("Guess!", 100, 100, 40, MAGENTA);
      DrawRectangleRec(textBox, LIGHTGRAY);
      DrawText(input, 100, 100, 40, MAGENTA);
      EndDrawing();
    }

  CloseWindow();
}
