#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

int main(void)
{
  pid_t blah = fork();
  printf("%d % d\n", getpid(), blah);
  return 0;
}
