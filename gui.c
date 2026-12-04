#include "raylib.h"

int main(void) {
  InitWindow(500, 500, "main");

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(BLACK);
    DrawText("Congrats! You created your first window!", 190, 200, 20, MAGENTA);
    EndDrawing();
  }

  CloseWindow();

  return 0;
}
