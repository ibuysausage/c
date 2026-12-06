#include <stdio.h>
int main(void)
{
  char name[100 + 1] = "\0";

  fgets(name, sizeof(name), stdin);
  printf("%s", name);
  return 0;
}
