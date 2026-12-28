#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

int main(void)
{
  // Create child process using fork
  pid_t blah = fork();
  // prints 2 lines because child is the same as parent. child also prints.
  // from child pov child pid is 0
  printf("Parent pid: %d Child pid: %d\n", getpid(), blah);

  char *argv[] = { "ls", "-la", NULL };
  if(blah == 0)
    execvp(argv[0], argv);

  return 0;
}
