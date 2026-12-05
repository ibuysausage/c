#include "raylib.h"

int main (void)
{
  const int screenWidth = 500;
  const int screenHeight = 500;

  InitWindow (screenWidth, screenHeight, "main");

  while (!WindowShouldClose ())
    {
      ClearBackground (BLACK);
    }
}
