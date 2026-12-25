#include <alloc.h>
#include <mcga.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <io.h>
#include <dir.h>
#include <fcntl.h>
void main(void)
{
  find_t dir;
  unsigned int i;
  setgraphmode(19);
  _dos_findfirst("c:\\files\\graphics\\anipro\\cel\\*.cel",0x3f,&dir);
  while (errno==0) {
    void *ptr=(char *)farmalloc(64000);
    LoadCEL(dir.name,ptr);
    Dispcel(0,0,ptr);
    getch();
    clearscreen(0);
    free(ptr);
    _dos_findnext(&dir);
  }
  setgraphmode(3);

}
