// TODO: Make wind resizble & center text/prompton resize

#include "functions.h"
#include "raylib.h"
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LETTER_COUNT 3

struct status
{
  int x;
  int y;
  int fsize;
  int width;
} Prompt;

int main(void)
{
  unsigned short int num = randNum(1, 100);
  static unsigned short int guess = 0;
  unsigned int attemps = 0;
  unsigned int attemptLow = UINT_MAX;

  int screenWidth = 500;
  int screenHeight = 500;

  unsigned int letterCount = 0;
  char input[MAX_LETTER_COUNT + 1] = "\0";
  char *endptr;

  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  SetTargetFPS(60);

  InitWindow(screenWidth, screenHeight, "GuessingGame");
  SetWindowMinSize(screenWidth, screenHeight);

  bool mouseOnText = false;
  char *status = "guess";
  char *promptText = "Guess!";
  Color promptColor = MAGENTA;

  Prompt.fsize = 45;
  Prompt.width = MeasureText("Guess!", Prompt.fsize);
  Prompt.x = screenWidth / 2 - Prompt.width / 2;
  Prompt.y = 100;

  while(!WindowShouldClose())
    {
      screenWidth = GetScreenWidth();
      screenHeight = GetScreenHeight();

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
              promptText = "Too High!";
              promptColor = RED;
              attemps++;
            }
          else if(guess < num && guess != 0)
            {
              status = "low";
              promptText = "Too Low!";
              promptColor = YELLOW;
              attemps++;
            }
          else if(guess == num)
            {
              status = "correct";
              promptText = "You Win!";
              promptColor = GREEN;
              attemps++;

              if(attemps < attemptLow)
                attemptLow = attemps;
            }
          else
            {
              status = "guess";
              promptText = "Guess!";
              promptColor = MAGENTA;
            }
          Prompt.width
              = MeasureText(TextFormat("%s", promptText), Prompt.fsize);
          Prompt.x = screenWidth / 2 - Prompt.width / 2;

          input[0] = '\0';
          letterCount = 0;
        }

      // The if  statement about just executes changing width
      // & x if enter is pressed
      Prompt.width = MeasureText(TextFormat("%s", promptText), Prompt.fsize);
      Prompt.x = screenWidth / 2 - Prompt.width / 2;

      const char *attemptText = TextFormat("Attempts: %d", attemps);
      const char *attemptHigh = TextFormat("Low-Score: %u", attemptLow);
      int attemptHighWidth = MeasureText(attemptHigh, Prompt.fsize);
      int attemptWidth = MeasureText(attemptText, Prompt.fsize);
      int attemptHighX = screenWidth / 2 - attemptHighWidth / 2;
      int attemptX = screenWidth / 2 - attemptWidth / 2;

      // :skull: idk what kind of abomination this math is.
      // IT WORKS THOUGH CHAT. supposed to be like 2/4 of screen or smth.
      Rectangle inputBox = { screenWidth / 2.0f - screenWidth / 4.0f, 370,
                             screenWidth * 2.0f / 4.0f, 50 };

      if(CheckCollisionPointRec(GetMousePosition(), inputBox))
        mouseOnText = true;
      else
        mouseOnText = false;

      BeginDrawing();

      ClearBackground(BLACK);
      DrawRectangleRec(inputBox, LIGHTGRAY);
      DrawText(input, inputBox.x + 5, inputBox.y + 5, Prompt.fsize, MAGENTA);
      DrawText(TextFormat("%s", promptText), Prompt.x, Prompt.y, Prompt.fsize,
               promptColor);
      /*
if(strcmp(status, "guess") == 0)
DrawText("Guess!", Prompt.x, Prompt.y, Prompt.fsize, MAGENTA);
else if(strcmp(status, "high") == 0)
DrawText("Too High!", Prompt.x, Prompt.y, Prompt.fsize, RED);
else if(strcmp(status, "low") == 0)
DrawText("Too Low!", Prompt.x, Prompt.y, Prompt.fsize, YELLOW);*/
      if(strcmp(status, "correct") == 0)
        {
          DrawText("You Win!", Prompt.x, Prompt.y, Prompt.fsize, GREEN);
          DrawText(attemptText, attemptX, Prompt.y + 50, Prompt.fsize, WHITE);
          DrawText(attemptHigh, attemptHighX, Prompt.y + 100, Prompt.fsize,
                   WHITE);

          Prompt.width = MeasureText("Replay?", Prompt.fsize);

          Prompt.x = screenWidth / 2 - Prompt.width / 2;

          DrawText("Replay?", Prompt.x, inputBox.y, Prompt.fsize, BLUE);
          if(mouseOnText == true && IsMouseButtonDown(MOUSE_BUTTON_LEFT))
            {
              num = randNum(1, 100);
              guess = 0;
              attemps = 0;
              letterCount = 0;
              mouseOnText = false;
              status = "guess";
              Prompt.fsize = 45;
              Prompt.width = MeasureText("Guess!", Prompt.fsize);
              Prompt.x = screenWidth / 2 - Prompt.width / 2;
              Prompt.y = 100;
            }
        }

      EndDrawing();
    }

  CloseWindow();
  return 0;
}
