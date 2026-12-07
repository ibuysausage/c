#include "raylib.h"

int main(void)
{
  InitWindow(600, 600, "main");
  SetTargetFPS(60);

  float cx = GetScreenWidth() / 2.0f;
  float cy = GetScreenHeight() / 2.0f;

  // center y + 100 from top
  // Causes all  points to be 100 from side making it centered
  int space = 130;
  Vector2 v1 = { cx, cy - space };
  Vector2 v2 = { cx - space, cy + space };
  Vector2 v3 = { cx + space, cy + space };

  while(!WindowShouldClose())
    {
      BeginDrawing();
      ClearBackground(WHITE);
      DrawTriangle(v1, v2, v3, YELLOW);
      EndDrawing();
    }

  CloseWindow();
  return 0;
}
