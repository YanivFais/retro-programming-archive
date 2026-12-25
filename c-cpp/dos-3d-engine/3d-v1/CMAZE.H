#ifndef __CMAZE_H
	#define __CMAZE_H

#include <stdlib.h>

#define Wall 1
#define Path 0
#define Begin 2
#define End 3
#define MazeMaxX 64
#define MazeMaxY 64
#define Mx MazeX-1
#define My MazeY-1
#define GoUp 0
#define GoDown 1
#define GoLeft 2
#define GoRight 3

	typedef char MazeSquare;
	typedef MazeSquare MazeArray[MazeMaxY][MazeMaxX] ;
	typedef char Direction;

	MazeArray  Maze;
	int XMazeBegin,YMazeBegin,XMazeEnd,YMazeEnd,MazeX,MazeY;
/* Set up maze */
	void CreateMaze(int x,int y);

	// inner functions
	void SetSquare(int X,int Y,char Val) { Maze[Y][X] = Val; }
	Direction RandomDirection(void) { return random(4); }
	int RandomDig(int max) { return 2 * random((max >> 1)-1)+1; }

	int LegalPath(int x,int y,Direction MazeAction)
	{
		switch (MazeAction) {
			case GoUp :    if (y > 2)
					 if (Maze[y-2][x] == Wall) return 1; else return 0;
				 else return 0;
			case GoDown  : if (y < MazeY-1 -2)
					 if (Maze[y+2][x] == Wall) return 1; else return 0;
				 else return 0;
			case GoLeft  : if (x > 2)
					 if (Maze[y][x-2] == Wall) return 1;else return 0;
				 else return 0;
			case GoRight : if (x < MazeX -2)
		       if (Maze[y][x+2] == Wall) return 1;else return 0;
				 else return 0;
		 }
     return 0;
  }

  void BuildPath(int X,int Y, Direction MazeAction)
  {
    char Unused[4] ; // hold 0 | 1 for Direction Go??
		switch (MazeAction) {
      case GoUp  :
		  SetSquare(X, Y-1, Path);
		  SetSquare(X, Y-2, Path);
			Y-=2;
		break;
      case GoDown :
		  SetSquare(X, Y+1, Path);
		  SetSquare(X, Y+2, Path);
		  (Y+=2);
		break;
      case GoLeft:
			SetSquare(X-1, Y, Path);
		  SetSquare(X-2, Y, Path);
		  (X-=2);
		break;
			case GoRight:
			SetSquare(X+1, Y, Path);
		  SetSquare(X+2, Y, Path);
		  X+=2;
		break;
    }
    Unused[GoUp] = 1;Unused[GoDown] = 1;Unused[GoLeft] = 1;Unused[GoRight] = 1;
    do
		{                             /* Check direction for legality */
      MazeAction = RandomDirection();
      if (Unused[MazeAction])      /* If so, extend in that direction */
      {
		Unused[MazeAction] = 0;  // no more
		if (LegalPath(X, Y, MazeAction))
			BuildPath(X, Y, MazeAction);
			}
		} while ((Unused[0]==1)||(Unused[1]==1)||(Unused[2]==1)||(Unused[3]==1));   /* All legal moves are exhausted */
 }
 // end of inner f()'s
	// the main function which puts data in maze[]
void CreateMaze(int x,int y)
{
 void SetSquare(int,int,char);
 Direction RandomDirection(void);
 int RandomDig(int);
 int LegalPath(int,int ,Direction );
 void Buildpath(int,int, Direction );

	int X, Y ;
	Direction MazeAction;
	MazeX = x; MazeY = y; MazeY++;
	randomize();
	for (Y = 0; Y<MazeMaxY;Y++)
		for (X = 0;X<MazeMaxX;X++)
			SetSquare(X, Y, Wall);
	Y = RandomDig(MazeY);
	X = RandomDig(MazeX);
	SetSquare(X, Y, Path);
	do {
		MazeAction = RandomDirection();
	} while (!LegalPath(X, Y, MazeAction));
	BuildPath(X, Y, MazeAction);
	XMazeBegin = X = RandomDig(MazeX-1); YMazeBegin = 0;
	SetSquare(X, 0, Begin);
	MazeY--;
	XMazeEnd = X = RandomDig(MazeX-1); YMazeEnd = MazeY-1;
	SetSquare(X, MazeY-1, End);
}

int CreateMazeFile(char * s,int x,int y)
{
	CreateMaze(x,y);
	FILE *OutF;
	OutF = fopen(s, "w+");
	if (OutF==NULL) return -1;
	for (y=0;y<MazeY;y++) {
		for (x=0;x<MazeX;x++) {
			fprintf(OutF, "%u ", Maze[y][x]);
		}
		fprintf(OutF,"\n");
	}
	fprintf(OutF, "%u %u %u %u %u %u \n",XMazeBegin,XMazeEnd,YMazeBegin,YMazeEnd,MazeX,MazeY);
	fclose(OutF);
	return 0;
}
int LoadMazeFile(char * s)
{
	FILE *OutF;
	OutF = fopen(s, "rt");
	if (OutF==NULL) return -1;
	for(int y=0;y<MazeY;y++)
		for(int x=0;x<MazeX;x++)
			 fscanf(OutF,"%u",&(Maze[y][x]));
	fscanf(OutF, "%u",&XMazeBegin);
	fscanf(OutF, "%u",&XMazeEnd);
	fscanf(OutF, "%u",&YMazeBegin);
	fscanf(OutF, "%u",&YMazeEnd);
	fscanf(OutF, "%u",&MazeX);
	fscanf(OutF, "%u",&MazeY);
	fclose(OutF);
	return 0;
}
#endif
