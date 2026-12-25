#include <conio.h>
#include <dos.h>
#include <stdio.h>
void main()
{
  char * s[255];
#define RIGHT             77
#define NO_RIGHT          205
#define UP                72
#define NO_UP             200
#define LEFT              75
#define NO_LEFT           203
#define DOWN              80
#define NO_DOWN           208
#define BREAK             76
#define NO_BREAK          204
#define ESC               129
#define ENTER             28
#define NO_ENTER          156
  s[77] = "RIGHT";s[205] = "NO RIGHT";s[72] = "UP";s[200] = "NO_UP";s[75] = "LEFT";
  s[203] = "NO LEFT";s[80] = "DOWN";s[208] = "NO DOWN";
  FILE * f;
  f = fopen("keyb.dat","w+");
  unsigned char key;
  do {
//    if (kbhit()) {
      delay(20);
      key=inportb(0x60);
      printf("key pressed = %c = %i\n",key,key);
      fprintf(f,"%u %s\n",key,s[key]);
//      getch();
  //  }
  } while (key!=1);
  fclose(f);
}
