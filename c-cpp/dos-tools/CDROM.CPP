#include <dos.h>
#include <iostream.h>
#include <stdio.h>
void main(void)
{
 void vlmset(void);
 unsigned char letter(void);
 int mscdver1(void);
 int mscdver2(void);
 int drvchk(void);
 void initcd(void);
 void playcd(void);
 int instcheck(void);
 cout << "numbers of cd roms installed:" << instcheck() << "\n";
 if (drvchk()==0) cout << "drive o.k\n" ;else cout << "drive not o.k\n";
 cout << mscdver1() << "." << mscdver2() << "\n";
 cout << letter() << ":\n";
 vlmset();
 initcd();
 playcd();
}
void vlmset(void)
{
   union REGS ireg;       /*es:bx*/
   ireg.x.ax = 0x150e;
   ireg.x.bx=0x01;
   ireg.h.dh=0x01;
   ireg.h.dl=0x01;
   ireg.x.cx=4;
   int86(0x2f, &ireg, &ireg);
}
unsigned char letter(void)
{
   union REGS ireg;       /*es:bx*/
   ireg.x.ax = 0x150d;
   ireg.x.bx=0;
   unsigned int _es *ptr =(unsigned int _es *) ireg.x.bx;
   int86(0x2f, &ireg, &ireg);
   return *ptr+65;
}
int mscdver1(void)
{
   union REGS ireg;       /*es:bx*/
   ireg.x.ax = 0x150c;
   int86(0x2f, &ireg, &ireg);
   return _BH;
}
int mscdver2(void)
{
   union REGS ireg;       /*es:bx*/
   ireg.x.ax = 0x150c;
   int86(0x2f, &ireg, &ireg);
   return _BL;
}
int drvchk(void)
{
   union REGS ireg;       /*es:bx*/
   ireg.x.ax = 0x150b;
   ireg.x.cx = 4;
   int86(0x2f, &ireg, &ireg);
   if (_BX==0xadad) return 0; else return 1;
}
int instcheck(void)
{
   union REGS ireg;       /*es:bx*/
   ireg.x.ax = 0x1500;
   ireg.x.bx = 0x0000;
   int86(0x2f, &ireg, &ireg);
   return ireg.x.bx;
}
void initcd(void)
{
   union REGS ireg;       /*es:bx*/
   ireg.x.bx = 2000; _BX=2000;
   ireg.x.ax = 0x1510;
   ireg.x.cx = 4;
   unsigned char _es *ptr =(unsigned char _es *) ireg.x.bx;
   ptr+=0;
   *ptr=3;
   ptr+=1;
   *ptr=0x00;
   ptr+=1;
   *ptr=0x00;
   int86(0x2f, &ireg, &ireg);
}
void playcd(void)
{
   union REGS ireg;       /*es:bx*/
   ireg.x.bx = 2000; _BX=2000;
   ireg.x.ax = 0x1510;
   ireg.x.cx = 4;
   unsigned char _es *ptr =(unsigned char _es *) ireg.x.bx;
   ptr+=0;
   *ptr=255;
   ptr+=1;
   *ptr=0xff;
   ptr+=1;
   *ptr=0x84;
   int86(0x2f, &ireg, &ireg);
}



