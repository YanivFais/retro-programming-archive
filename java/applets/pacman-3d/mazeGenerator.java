class mazeGenerator {
  final static int  Wall= 0;
  final static int  Path= -1;
  final static int  Begin= 1;  // index of texture marks begin
  final static int  End= 0;  // index of texture marks end
  final static int  MazeMaxX= 256;
  final static int  MazeMaxY= 256;
  final static int  GoUp= 0;
  final static int  GoDown= 1;
  final static int  GoLeft= 2;
  final static int  GoRight= 3;
  final int numWallTextures=11;
  final int numFloorTextures=9;

  int MazeX=8,MazeY=8,XMazeBegin,YMazeBegin;
  int[] map,floorMap;
//  int[]floorMap;
  int[] ceilingMap;

  void SetSquare(int X,int Y,int Val) { map[(Y<<8)+X] = Val; }
  int RandomDirection() { return (int)(Math.random()*4); }
  int RandomDig(int max) { return (int)(2 * Math.random()*((max >> 1)-1)+1); }

  boolean LegalPath(int x,int y,int MazeAction)
  {
    switch (MazeAction) {
      case GoUp :    if (y > 2) {
         		 if (map[((y-2)<<8)+x] >= Wall) return true;else return false;
                         }
      			 else return false;
      case GoDown  : if (y < MazeY-1 -2) {
      			 if (map[((y+2)<<8)+x] >= Wall) return true; else return false;
                         }
      			 else return false;
      case GoLeft  : if (x > 2) {
      			 if (map[(y<<8) + x-2] >= Wall) return true;else return false;
                         }
      			 else return false;
      case GoRight : if (x < MazeX -2) {
         	       if (map[(y <<8)+x+2] >= Wall) return true;else return false;
                       }
	               else return false;
    }
    return false;
  }

  void BuildPath(int X,int Y, int MazeAction,int RWall,int LWall,int WPath)
  {
    boolean[] Unused=new boolean[4] ; // hold 0 | 1 for Direction Go??
    switch (MazeAction) {
      case GoUp  :
		  SetSquare(X, Y-1, WPath);
		  SetSquare(X, Y-2, WPath);
		  SetSquare(X-1, Y-1, LWall);
		  SetSquare(X-1, Y-2, LWall);
		  SetSquare(X+1, Y-1, RWall);
		  SetSquare(X+1, Y-2, RWall);
  		  Y-=2;
		break;
      case GoDown :
		  SetSquare(X, Y+1, WPath);
		  SetSquare(X, Y+2, WPath);
		  SetSquare(X-1, Y+1, RWall);
		  SetSquare(X-1, Y+2, RWall);
		  SetSquare(X+1, Y+1, LWall);
		  SetSquare(X+1, Y+2, LWall);
		  (Y+=2);
		break;
      case GoLeft:
		  SetSquare(X-1, Y, WPath);
		  SetSquare(X-2, Y, WPath);
		  SetSquare(X-1, Y-1, LWall);
		  SetSquare(X-2, Y-1, LWall);
		  SetSquare(X-1, Y+1, RWall);
		  SetSquare(X-2, Y+1, RWall);
		  (X-=2);
		break;
       case GoRight:
		  SetSquare(X+1, Y, WPath);
		  SetSquare(X+2, Y, WPath);
		  SetSquare(X+1, Y-1, RWall);
		  SetSquare(X+2, Y-1, RWall);
		  SetSquare(X+1, Y+1, LWall);
		  SetSquare(X+2, Y+1, LWall);
		  X+=2;
		break;
    }
    Unused[GoUp] = true;Unused[GoDown] = true;Unused[GoLeft] = true;Unused[GoRight] = true;
    do	{                             /* Check direction for legality */
      int NMazeAction = RandomDirection();
      if (Unused[NMazeAction])      /* If so, extend in that direction */
      {
	Unused[NMazeAction] = false;  // no more
	if (LegalPath(X, Y, NMazeAction)) {
	  if (NMazeAction==MazeAction) BuildPath(X, Y, NMazeAction,RWall,LWall,WPath);
          else                         BuildPath(X, Y, NMazeAction,(int)(Math.random()*(numWallTextures-2)+2),(int)(Math.random()*(numWallTextures-2)+2),(int)(Math.random()*(-numFloorTextures)-numWallTextures));
        }
      }
    } while ((Unused[0])||(Unused[1])||(Unused[2])||(Unused[3]));   /* All legal moves are exhausted */
  }
  void createMaze(int x,int y)
  {
    int X, Y ;
    int MazeAction;
    MazeX = x; MazeY = y; MazeY++;
    for (Y = 0; Y<MazeMaxY;Y++)
      for (X = 0;X<MazeMaxX;X++)
      	SetSquare(X, Y, numWallTextures-1);
    Y = RandomDig(MazeY);
    X = RandomDig(MazeX);
    SetSquare(X, Y, Path);
    do {
      MazeAction = RandomDirection();
    } while (!LegalPath(X, Y, MazeAction));
    BuildPath(X, Y, MazeAction,(int)(Math.random()*(numWallTextures-2)+2),(int)(Math.random()*(numWallTextures-2)+2),(int)(Math.random()*(-numFloorTextures)-numWallTextures));
//    BuildPath(X, Y, MazeAction);
    do {
      XMazeBegin = X = RandomDig(MazeX-1);
      if (map[(1<<8)+XMazeBegin]>=0) YMazeBegin = 2;else YMazeBegin=1;
    } while (map[(YMazeBegin<<8)+XMazeBegin]>=0);
    SetSquare(XMazeBegin, YMazeBegin-1, Begin);
    for (Y=MazeY,X=x;(Y>0)&&(X==x);Y--)
      for (X=0;X<x;X++)
        if (map[(Y<<8)+X]<0) X=x+1;
    Y++;
    do {
       X = RandomDig(MazeX-1);
//      YMazeEnd = Y;
    } while ((map[(Y<<8)+X]>=0));
    SetSquare(X, Y+1, End);
    MazeY--;
    int floor = (int)(Math.random()*this.numFloorTextures)+this.numWallTextures;
    int ceiling = (int)(Math.random()*this.numFloorTextures)+this.numWallTextures;
    for (Y=0;Y<256;Y++)
      for (X=0;X<256;X++) {
        if (map[(Y<<8)+X]<0) {
          this.ceilingMap[(Y<<8)+X] = ceiling;
          this.floorMap[(Y<<8)+X] = floor;
          this.map[(Y<<8)+X] = -1;
        }
        else {
          this.ceilingMap[(Y<<8)+X] = ceiling;
          this.floorMap[(Y<<8)+X] = floor;
        }
    }

  }


  public int[] mapGen(int MazeX,int MazeY,int[] map,int[] ceilingMap,int[] floorMap) {
/*    int xpos,ypos,width,height,ystart,yend,tileColour,cx,cy;
    for (cy=0; cy<256; cy++)
      for (cx=0; cx<256; cx++)
        map[(cx<<8)+cy]=-1;

    for (counter=0; counter<300; counter++) {
      xpos=(int)(Math.random()*200);
      ypos=(int)(Math.random()*200);

      width=(int)(Math.random()*50);
      height=(int)(Math.random()*50);

      tileColour=(int)(Math.random()*15);

      for (cx=xpos; cx<(xpos+width); cx++) {
        map[(ypos<<8)+cx]=tileColour;
        map[((ypos+height)<<8)+cx]=tileColour;
      }
      for (cy=ypos; cy<(ypos+height); cy++) {
        map[(cy<<8)+xpos]=tileColour;
        map[(cy<<8)+xpos+width]=tileColour;
      }
    }

    for (counter=0; counter<1500; counter++) {
      xpos=(int)(Math.random()*255);
      ystart=(int)(Math.random()*255);
      do {
	yend=(int)(Math.random()*255);
      } while ((ystart>yend) || ((yend-ystart)>18));
      for (cy=ystart; cy<yend; cy++)
        map[(cy<<8)+xpos]=-1;
      xpos=(int)(Math.random()*255);
      ystart=(int)(Math.random()*255);
      do {
	yend=(int)(Math.random()*255);
      } while ((ystart>yend) || ((yend-ystart)>15));
      for (cy=ystart; cy<yend; cy++)
        map[(xpos<<8)+cy]=-1;
      }

      for (counter=0; counter<256; counter++) {
        map[(counter<<8)+0]=1;
        map[(counter<<8)+255]=1;
        map[counter]=1;
        map[(255<<8)+counter]=1;
      }*/
      this.map = map;
      this.ceilingMap = ceilingMap;
      this.floorMap = floorMap;
      createMaze(MazeX,MazeY);
/*    do {
      XMazeBegin =  ((int)(Math.random()*128))+1;
      YMazeBegin = ((int)(Math.random()*2))+1;
    } while (map[(YMazeBegin<<8)+XMazeBegin]>=0);*/
    return map;
  }

}