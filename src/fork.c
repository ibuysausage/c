// TODO: proper wait and error handling

#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
  // Create child process using fork
  pid_t blah = fork();
  // prints 2 lines because child is the same as parent. child also prints.
  // from child pov child pid is 0
  printf("Parent pid: %d Child pid: %d\n", getpid(), blah);

  // Remember pid is 0 if it is run from child.
  if(blah == -1)
    {
      return 1;
    }
  else if(blah == 0)
    {
      execlp("ls", "ls", "-la", NULL);
      _exit(1);
      // exec REPLACES THE WHOLE process so it replaces all the memory.
      // so this printf is gone.
      // This is only running in the child because it is in the if blah == 0.
      // If it is moved out it will work because the parent will run it.
      printf("HIII");
    }

  return 0;
}
