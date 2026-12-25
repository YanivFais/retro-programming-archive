#include <stdio.h>
#include <dos.h>
#include <bios.h>
int jx,jy,k;
typedef struct {
    int sw1,sw2;
    int x,y;
    int cenx,ceny;
    } joy_stick;

joy_stick joy;

#define keypressed (bioskey(1) != 0)
#define kb_clear() while keypressed bioskey(0);

#include <stdio.h>
#include <dos.h>
#include <bios.h>


joy_stick joy;

void GotoXY(int x,int y)
{
    union REGS r;
    /* Set XY position */
    r.h.ah = 2;
    r.h.bh = 0;            /* Assume Video Page 0 */
    r.h.dh = (char) y;
    r.h.dl = (char) x;
    intdos(&r,&r);
}
void disp_stick(int line,joy_stick *joy)
{
    GotoXY(0,line);
    printf("sw1 %d sw2 %d\n",joy -> sw1,joy -> sw2);
    GotoXY(0,line+1);
    printf("x %4d y %4d\n",joy -> x,joy -> y);
}
void read_stick(int stick,joy_stick *joy)
{
    int k,jx,jy;
    int c,m1,m2,m3,m4,m5;

    /* Define masks for the chosen joystick */
    if (stick == 1) m4 = 1; else
    if (stick == 2) m4 = 4; else
	printf("Invalid stick %d\n",stick);
    m5 = m4 << 1;
    m1 = m4 << 4;
    m2 = m5 << 4;
    m3 = m4 + m5;

    /* Trigger joystick */
    outportb(0x201,0xff);
    c = inportb(0x201);
    /* Read switch settings */
    joy -> sw1 = (c & m1) == 0;
    joy -> sw2 = (c & m2) == 0;
    /* Get X and Y positions */
    for (k = 0; (c & m3) != 0; k++) {
	if ((c & m4) != 0) jx = k;
	if ((c & m5) != 0) jy = k;
	c = inportb(0x201);
    }
    joy -> x = jx - (joy -> cenx);
    joy -> y = jy - (joy -> ceny);
}

/*int choose_stick(joy_stick *joy)
{
    int init_swa,init_swb,swa,swb;
    int c,retval;

    printf("Center joystick and press fire, or press any key\n");
    kb_clear();
    outportb(0x201,0xff);
    c = inportb(0x201);
    init_swa = c & 0x30;
    init_swb = c & 0xc0;
    do {
       outportb(0x201,0xff);
       c = inportb(0x201);
       swa = c & 0x30;
       swb = c & 0xc0;
    } while ((swa == init_swa) && (swb == init_swb) && !keypressed);
	if (swa != init_swa) {
       printf("Joystick 1 selected\n");
       retval = 1;
    }
    joy -> x = jx - (joy -> cenx);
    joy -> y = jy - (joy -> ceny);
    return retval;
} */

int choose_stick(joy_stick *joy)
{
    int init_swa,init_swb,swa,swb;
    int c,retval;

    printf("Center joystick and press fire, or press any key\n");
    kb_clear();
    outportb(0x201,0xff);
    c = inportb(0x201);
    init_swa = c & 0x30;
    init_swb = c & 0xc0;
    do {
       outportb(0x201,0xff);
       c = inportb(0x201);
       swa = c & 0x30;
       swb = c & 0xc0;
    } while ((swa == init_swa) && (swb == init_swb) && !keypressed);
	if (swa != init_swa) {
       printf("Joystick 1 selected\n");
       retval = 1;
  k=1;
  if (k != 0)
  while (!keypressed) {
	read_stick(k,&joy);
	disp_stick(0,&joy);
   }
}
}
main()
{
  choose_stick(&joy);
}


