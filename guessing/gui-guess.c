// TODO: Center box & input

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
  int width;
} Prompt;

int randNum(unsigned int min, unsigned int max)
{
  srand(time(NULL));
  const unsigned short int num = rand() % (max - min + 1) + min;

  return num;
}

int main(void)
{
  const unsigned short int num = randNum(1, 100);

  unsigned int attemps = 0;
  static unsigned short int guess = 0;

  const int screenWidth = 500;
  const int screenHeight = 500;

  unsigned int letterCount = 0;
  char input[MAX_LETTER_COUNT + 1] = "\0";
  char *endptr;

  InitWindow(screenWidth, screenHeight, "main");
  SetWindowState(FLAG_WINDOW_RESIZABLE);
  SetTargetFPS(60);

  char *status = "guess";
  Prompt.fsize = 40;
  Prompt.width = MeasureText("Guess!", Prompt.fsize);
  Prompt.x = screenWidth / 2 - Prompt.width / 2;
  Prompt.y = 100;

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
            {
              status = "high";
              Prompt.width = MeasureText("Too High!", Prompt.fsize);
            }
          else if(guess < num && guess != 0)
            {
              status = "low";
              Prompt.width = MeasureText("Too Low!", Prompt.fsize);
            }
          else if(guess == num)
            {
              status = "correct";
              Prompt.width = MeasureText("You Win!", Prompt.fsize);
            }
          else
            {
              status = "guess";
              Prompt.width = MeasureText("Guess!", Prompt.fsize);
            }

          Prompt.x = screenWidth / 2 - Prompt.width / 2;

          // Finds prompt width for centering

          input[0] = '\0';
          letterCount = 0;

          attemps++;
        }

      BeginDrawing();

      Rectangle textBox = { (screenWidth - 260) / 2.0f, 370, 260, 80 };
      ClearBackground(BLACK);
      DrawRectangleRec(textBox, LIGHTGRAY);
      DrawText(input, textBox.x + 5, textBox.y + 5, 40, MAGENTA);

      if(strcmp(status, "guess") == 0)
        DrawText("Guess!", Prompt.x, Prompt.y, Prompt.fsize, MAGENTA);
      else if(strcmp(status, "high") == 0)
        DrawText("Too High!", Prompt.x, Prompt.y, Prompt.fsize, RED);
      else if(strcmp(status, "low") == 0)
        DrawText("Too Low!", Prompt.x, Prompt.y, Prompt.fsize, YELLOW);
      else if(strcmp(status, "correct") == 0)
        {
          DrawText("You Win!", Prompt.x, Prompt.y, Prompt.fsize, GREEN);
          Prompt.width = MeasureText("Attemps:   ", Prompt.fsize);
          Prompt.x = screenWidth / 2 - Prompt.width / 2;
          DrawText(TextFormat("Attempts: %d", attemps), Prompt.x,
                   Prompt.y + 50, Prompt.fsize, WHITE);
        }

      EndDrawing();
    }

  CloseWindow();
}
