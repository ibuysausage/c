#include "raylib.h"
#include <stdio.h>

int main(void) {
  char hi[100];

  fgets(hi, sizeof(hi), stdout);
  printf("%s", hi);

  InitWindow(500, 500, "main");

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(BLACK);
    DrawText("Congrats! You created your first window!", 40, 100, 20, MAGENTA);
    EndDrawing();
  }

  CloseWindow();

  return 0;
}
