#include <stdio.h>

int main(void)
{
  int i = 10;
  int *pi = &i;

  printf("%p", pi);
  return 0;
}
