/* GifUtil sample program
	(c)Copyright 1993 Sean Wenzel
	Users are given the right to freely use and distibute the source code at
	will as long a credit is given where due */

#include <Gif.h>
#include <images.h>
#include <stdio.h>
#include <dos.h>
#include <conio.h>
#include <grp.h>
extern unsigned _stklen = 655300;
extern unsigned _heaplen = 655300;
void main(unsigned argc,char *argv[])
{
	if (argc != 2)
	{
		printf("use: C:>gif <gifname>[.gif] to run...");
		return;
	}
	GIF TheGif(argv[1]);
	PICTURE pic;
	unsigned seg,off;
	TheGif(seg,off);
	pic(seg,off);
	unsigned x = pic.x();
	unsigned y = pic.y();
	initgraph(x,y,256);
	TheGif.setpalette();
	pic.toraw();
	pic.put(0,0);
	while (!kbhit()) ;


	initgrp(0x3);
	printf("The Graphics Interchange Format(c) is the Copyright property of\n");
	printf("CompuServe Incorporated. GIF(sm) is a Service Mark property of \n");
	printf("CompuServe Incorporated.\n\n");
	printf("Sample program for using GIF.H unit\n");
	printf("(c) Copyright 1993 Sean Wenzel,To C++ By Yaniv Fais\n");
}