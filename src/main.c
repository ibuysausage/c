#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

int main(void)
{
  FILE *del;
  char contents[50];
  char path[50];
  char *home = getenv("HOME");
  sprintf(path, "%s/.cache/del.txt", home);
  del = fopen(path, "r");

  while(fgets(contents, sizeof(contents), del) != NULL)
    printf("%s", contents);
  fclose(del);

  return 0;
}
