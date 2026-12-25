#include <io.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <xms.h>
#include <fli.h>
#include <mcga.h>

  int
  Counter;                                       /* General purpose counter */
  char
  SpeedString[2];              /* String used to parse the -sNN command */
  int MCGACheck=0;


void main(int argc,char *argv[])
{
  printf("\nFLI-Player v1.1 by Yaniv Fais\n");
  if (argc==1)                           /* if no input parameters then write the 'usage text' */
  {
    printf("USAGE: FLIPLAY <options> <filename>\n");
    printf("                   ³         ÀÄÄ  Filename of .FLI file\n");
    printf("                   ÀÄÄÄÄÄÄÄÄÄÄÄÄ  -d   = Do not use XMS\n");
    printf("                                  -n   = No checking of MCGA mode support\n");
    printf("                                  -sNN = Set playspeed to NN video ticks (0-99)\n");
    printf("                                         ( NN=70 ÷ frame delay of 1 second )\n");
    exit(0);
  }

  FLI flif(argv[argc-1]);
  if (flif.status()==FileNotFLI) printf("file is not a FLI\n");
  if (flif.status()==FileOpenError) printf("error opening file\n");
  if (flif.status()!=NoError) return;
  int Speed=-1;
  Counter=1;
  while (((argv[Counter][0])=='-')&&(argc>=Counter))  /* search through the input parameters to assemble them */
  {
     if (strstr(strupr(argv[Counter]),"-N")!=NULL)  /* do not check for a vga card present */
       MCGACheck=1;//false
     else
       if (strstr(strupr(argv[Counter]),"-S")!=NULL) /* speed override has been specified */
       {
	 SpeedString[0]=*((argv[Counter])+3);  /* cut out the NN parameter */
	 SpeedString[1]=*((argv[Counter])+4);  /* cut out the NN parameter */
	 if ((SpeedString[0]<48)&&(SpeedString[0]>57)
	 ||  (SpeedString[1]<48)&&(SpeedString[1]>57))
	 {
	   printf("ERROR! Can not parse speed %s \n",SpeedString);
	   exit(0);
	 }
	 Speed=(SpeedString[1])-48;  /* take the first number, in ASCII, and convert it to a standard number */
	 if (strlen(SpeedString)==2)     /* if there is two numbers then multiply the first with 10 and add the next */
	   Speed=Speed*10+((SpeedString[2])-48);
	 Speed*=(4608/70);        /* convert the speed to number of clock tics */
	 flif.setspeed(Speed);
       }
   (Counter++);
  }

  SCREEN mcga;
  if ((MCGACheck==0)&&(ModeSupport(0x13)==1))
	mcga.init(MCGA);
  else
  {
    printf("ERROR! Video mode 013h - 320x200x256 colors - is not supported.\n");
    exit(0);
  }
  flif.play(0);

}
