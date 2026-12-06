// TODO: Center everything

#include "raylib.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LETTER_COUNT 3

struct status
{
  int x;
  int y;
  int fsize;
} Prompt;

int main(void)
{
  srand(time(NULL));
  const int min = 1;
  const int max = 100;

  const unsigned short int num = rand() % (max - min + 1) + min;
  // unsigned int attemps = 0;

  char *status = "guess";
  static unsigned short int guess = 0;

  const int screenWidth = 500;
  const int screenHeight = 500;
  Prompt.x = screenWidth / 2 - 70;
  Prompt.y = 100;

  unsigned int letterCount = 0;
  char input[MAX_LETTER_COUNT + 1] = "\0";
  char *endptr;

  SetTargetFPS(60);
  InitWindow(screenWidth, screenHeight, "main");

  while(!WindowShouldClose())
    {

      int key = GetCharPressed();

      while(key > 0)
        {
          if(letterCount < MAX_LETTER_COUNT)
            {
              input[letterCount] = (char)key;
              input[letterCount + 1] = '\0';
              letterCount++;
            }

          key = GetCharPressed();
        }

      if(IsKeyPressed(KEY_BACKSPACE))
        {
          if(letterCount != 0)
            {
              letterCount--;
              input[letterCount] = '\0';
            }
        }

      if(IsKeyPressed(KEY_ENTER))
        {
          guess = strtol(input, &endptr, 10);

          if(guess > num)
            status = "high";
          else if(guess < num && guess != 0)
            status = "low";
          else if(guess == num)
            status = "correct";
          else
            status = "guess";

          input[0] = '\0';
          letterCount = 0;
        }

      BeginDrawing();

      Rectangle textBox = { (screenWidth - 260) / 2.0f, 370, 260, 80 };
      ClearBackground(BLACK);
      DrawRectangleRec(textBox, LIGHTGRAY);
      DrawText(input, textBox.x + 5, textBox.y + 5, 40, MAGENTA);

      if(strcmp(status, "guess") == 0)
        DrawText("Guess!", Prompt.x, Prompt.y, 40, MAGENTA);
      else if(strcmp(status, "high") == 0)
        DrawText("Too High!", Prompt.x, Prompt.y, 40, RED);
      else if(strcmp(status, "low") == 0)
        DrawText("Too Low!", Prompt.x, Prompt.y, 40, YELLOW);
      else if(strcmp(status, "correct") == 0)
        DrawText("You Win!", Prompt.x, Prompt.y, 40, GREEN);

      EndDrawing();
    }

  CloseWindow();
}
