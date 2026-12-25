/*
java maze, a fast raycasting engine written in the Java language
version 20000321
Copyright (C) 2000 Jonathan Thomas

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.
This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.
You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

contact me with greetings, comments, (sensible) questions: jht2000@hotmail.com
*/

import java.applet.*;
import java.awt.*;
import java.net.*;
import java.awt.image.*;
import java.awt.event.*;

public final class maze extends Applet implements Runnable, KeyListener
{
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

  final static double D1D1 = 65536;
  final static long D1D1l = 65536;

  final static long fullCircle=360;//Math.PI*2;
  final static long quarterCircle = 90;//fullCircle/4;
  final static long eightsCircle = fullCircle/8;
  long multiplier;
  Graphics myGraphics;

  final int numWallTextures=11;
  final int numFloorTextures=9;
  final int numObjectTextures=1;
  final int numObjects=1000;

  long objectXpos[];
  long objectZpos[];

  Thread renderer;
  Thread title;
  Thread initialiser;

  int counter;

  int nextPaletteEntry=1;
  byte[] paletteReds=new byte[256*256];
  byte[] paletteGreens=new byte[256*256];
  byte[] paletteBlues=new byte[256*256];
  IndexColorModel myColorModel;

  int wallTextureData[][];
  int objectTextureData[][];

  int appletWidth;
  int appletHeight;

  long newtime;

  int map[];
  int lightMap[];
  int floorMap[];
  int ceilingMap[];
  int intersectionX;
  int intersectionY;
  int screenX;

  long playerXpos;
  long playerYpos;

  long XHops;
  long YHops;
  long XHopSize;
  long YHopSize;
  int currentRayXpos;
  int currentRayYpos;
  long startRayXpos;
  long startRayYpos;

  int blockHit;
  int blockDistance;
  int blockLightRecord[];
  int blockHitRecord[];
  int blockDistanceRecord[];
  int textureXRecord[];

  long xMeasure;
  long yMeasure;

  long playerDirection;
  long copyOfPlayerDirection;
  long rayDirection;

  long rotationStep;

  long distanceAdjuster[];

  boolean runningForwards;
  boolean runningBackwards;
  boolean rightStepping;
  boolean leftStepping;
  boolean turningLeft;
  boolean turningRight;
  int frames;

  int renderBuffer[];

  long firstRayXMove;
  long firstRayYMove;
  long lastRayXMove;
  long lastRayYMove;
  int zBuffer[];

	// renderbufferVline

  int offset;
  int endOffset;
  int step;
  int source;
  int colour;
  	// render

  long ax,az;
  long tx,tz;
  int sx,sy;
  int zoneLength;
  long furthestWall;

    // duh

  int floorDestOffset;
  int ceilingDestOffset;

  int floorY;
  int floorX;

  long runStartX;
  long runEndX;
  long runStartY;
  long runEndY;

  long yAtMinX;
  long yAtMaxX;
  long xAtMinY;
  long xAtMaxY;

  int textureXStep; // also used by drawobject
  int textureYStep;

  int textureXpos;
  int textureYpos;

    // drawobject

  int[] shadeTable;
  int[] shadeTable2;

  int[] floorTexture;
  int[] ceilingTexture;

  int pixel;
  int tileOffset;
  int oldTileOffset=666;
  int pixelOffset;

  boolean drawingFloor;
  int pixelsSkipped;
   //maze data
  int XMazeBegin,YMazeBegin,XMazeEnd,YMazeEnd,MazeX=18,MazeY=18;
  boolean showMap = false,mapShown=false;
  int mapX=0,mapY=0;
  boolean gameOver = false;
  long secs = 0;
  // math
  long[] Sine,Cose;

  public maze() { // required for netscape compatibility
  }

  public String getAppletInfo() {
    return "Java maze\nYaniv Fais 1999http://www.geocities.com/yf1yf1/\n";
  }

  void createLightMap() {
    PixelGrabber convertor;
    int[] tempTextureData=new int[256*256];

    Image lightMapImage=getImage(getCodeBase(),/*"graphics/*/"lights.jpg");
    MediaTracker watch=new MediaTracker(this);
    watch.addImage(lightMapImage,1);

    try {
      watch.waitForAll();
    }
    catch (InterruptedException i) {
      System.out.println("Image loading interrupted");
      Thread.currentThread().stop();
    }

    convertor=new PixelGrabber(lightMapImage,0,0,256,256,tempTextureData,0,256);
    try {
      convertor.grabPixels();
    }
    catch (InterruptedException i) {
      System.out.println("Pixel grabber interrupted");
    }

    int doc;
    for (doc=0; doc<65536; doc++) {
      lightMap[doc]=(tempTextureData[doc]&255)+64;
      if (lightMap[doc]>255)
        lightMap[doc]=255;
    }


  }

  void createShadeTable(int[] table, IndexColorModel palette, int disRed,int disGreen, int disBlue) {
    int searchRed,searchGreen,searchBlue;
    int abs_dif,smallest_dif;

    int shade,col,currentCol,smallest_dif_col;
    int destinationOffset;
    int searchCol;

    destinationOffset=0;

    for (shade=0; shade<256; shade++) {
      for (col=0; col<256; col++) {
        searchCol=col-128;
        if (searchCol<0)
          searchCol=256+searchCol;

        searchRed=(disRed+((palette.getRed(searchCol)-disRed)*shade/256));
        searchGreen=(disGreen+((palette.getGreen(searchCol)-disGreen)*shade/256));
        searchBlue=(disBlue+((palette.getBlue(searchCol)-disBlue)*shade/256));

        smallest_dif=768;
        smallest_dif_col=0;

        for (currentCol=0; currentCol<256; currentCol++) {
          abs_dif=Math.abs(palette.getRed(currentCol)-searchRed)+
          Math.abs(palette.getGreen(currentCol)-searchGreen)+
          Math.abs(palette.getBlue(currentCol)-searchBlue);

          if (abs_dif<smallest_dif) {
            smallest_dif=abs_dif;
            smallest_dif_col=currentCol;
          }
        }

        table[destinationOffset]=smallest_dif_col;
        destinationOffset++;
      }

    }
  }

  public void loadTextureSet(int numTextures, String filename, int[][] destArray) {
    loadTextureSet(numTextures, filename, destArray,0);
  }
  public void loadTextureSet(int numTextures, String filename, int[][] destArray,int off) {
    Image tempTexture;
    int[] tempTextureData=new int[64*64];
    PixelGrabber textureGrabber;

    for (counter=0; counter<numTextures; counter++) {

      getAppletContext().showStatus("[java maze] Loading "+filename+" #"+(counter+1)+"/"+numTextures);
      tempTexture=getImage(getCodeBase(),/*"graphics/"+*/filename+counter+".jpg");
      MediaTracker watch=new MediaTracker(this);
      watch.addImage(tempTexture,1);

      try {
      	watch.waitForAll();
      }
      catch (InterruptedException i) {
	System.out.println("Image loading interrupted");
	Thread.currentThread().stop();
      }

      if (watch.isErrorAny()==true) {
	System.out.println("Problems loading texture");
	Thread.currentThread().stop();
      }
      else {
	System.out.println("Texture loaded ok");
      }

      textureGrabber=new PixelGrabber(tempTexture,0,0,64,64,tempTextureData,0,64);
      try {
	textureGrabber.grabPixels();
      }
      catch (InterruptedException i) {
	System.out.println("Pixel grabber interrupted");
      }
      convertPixels(64,64,tempTextureData,destArray[counter+off]);
    }
  }

  public void loadTextures() {
    wallTextureData=new int[numWallTextures+numFloorTextures][64*64];
    objectTextureData=new int[numObjectTextures][64*64];

    loadTextureSet(numObjectTextures,"object",objectTextureData);
    loadTextureSet(numWallTextures,"wall",wallTextureData);
    loadTextureSet(numFloorTextures,"floor",wallTextureData,numWallTextures);
  }

  public void init() {
  }

  public void convertPixels(int width,int height,int[] sourcePixels,int[] destPixels) {
    int currentPixel;
    int currentPaletteEntry=0;
    boolean match;

    byte sourceRed,sourceGreen,sourceBlue;

    for (currentPixel=0;currentPixel<(width*height); currentPixel++) {
      sourceRed=(byte)((sourcePixels[currentPixel]>>16)&248);
      sourceGreen=(byte)((sourcePixels[currentPixel]>>8)&248);
      sourceBlue=(byte)((sourcePixels[currentPixel])&248);

      if ((sourceRed==0) && (sourceBlue==0)&&((sourceGreen==64) ||(sourceGreen==56))) {
      	destPixels[currentPixel]=0; // transparent pixel
      }
      else {
	match=false;
	currentPaletteEntry=0;

	while ((match==false) && (currentPaletteEntry<nextPaletteEntry)) {
      	  if ( (paletteReds[currentPaletteEntry]==sourceRed) &&
	       (paletteGreens[currentPaletteEntry]==sourceGreen) &&
	       (paletteBlues[currentPaletteEntry]==sourceBlue)) {
   	    match=true;
       	    destPixels[currentPixel]=currentPaletteEntry;
  	  }
	  currentPaletteEntry++;
        }

        if (match==false) {
       	  paletteReds[nextPaletteEntry]=sourceRed;
	  paletteGreens[nextPaletteEntry]=sourceGreen;
	  paletteBlues[nextPaletteEntry]=sourceBlue;
	  destPixels[currentPixel]=nextPaletteEntry;
	  nextPaletteEntry++;
	  if (nextPaletteEntry==256*256) {
	    System.out.println("ERROR: Too many colours in textures");
	    Thread.currentThread().stop();
          }
        }
      }
    }
  }

  public void renderBufferVLine(int texture[],int screenX,int height, int textureX, boolean transparent, int lightLevel) {
    int light=(lightLevel<<8)+128;
    textureX=textureX*64;

    if (height>0) {
      step=(64<<16)/height;
      if (height>appletHeight) {
        height=appletHeight;
        source=((64<<16)/2)-(step*(height/2));
        offset=screenX;
        endOffset=screenX+(height*appletWidth);
      }
      else {
        source=0;
        offset=(((appletHeight/2)-(height/2))*appletWidth)+screenX;
         endOffset=offset+(height*appletWidth);
      }
      if (transparent==true) {
        while (offset<endOffset) {
          pixel=texture[textureX+(source>>16)]; // =(source>>16)<<6
          if (pixel!=0)
            renderBuffer[offset]=pixel;//shadeTable[pixel+light];
          offset+=appletWidth;
          source+=step;
        }
      }
      else {
        while (offset<endOffset) {
          renderBuffer[offset]=texture[textureX+(source>>16)];
//          renderBuffer[offset]=shadeTable[texture[textureX+(source>>16)]+light];
                     //renderBuffer[offset]=120;
          offset+=appletWidth;
          source+=step;
        }
      }
    }
  }

  public void drawObject(int screenX, int height, int distance, int light) {
    int currentScreenX;
    int textureXStep;
    int textureX;
    int endScreenX;
    int currentTextureX=0;
    if (height>0) {
      textureXStep=(64<<16)/height;
      currentScreenX=screenX-height/2;
      if ( ((screenX+(height/2)) >=0) && ((screenX-(height/2)) <appletWidth))  {
        	endScreenX=screenX+(height/2);
        if (endScreenX>appletWidth)
    	  endScreenX=appletWidth;

        if (currentScreenX<0) {
    	  currentTextureX-=(textureXStep*currentScreenX);
	  currentScreenX=0;
        }

        while (currentScreenX<endScreenX) {
          if (zBuffer[currentScreenX]>distance)
            renderBufferVLine(objectTextureData[0],currentScreenX, height,currentTextureX>>16,true,light);
          currentScreenX++;
          currentTextureX+=textureXStep;
        }
      }
    }
  }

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
    System.out.println("did maze begin");
    SetSquare(XMazeBegin, YMazeBegin-1, Begin);
    for (Y=MazeY,X=x;(Y>0)&&(X==x);Y--)
      for (X=0;X<x;X++)
        if (map[(Y<<8)+X]<0) X=x+1;
    Y++;
    do {
      XMazeEnd = X = RandomDig(MazeX-1);
      YMazeEnd = Y;
    } while ((map[(YMazeEnd<<8)+XMazeEnd]>=0));
    System.out.println("did maze end");
    SetSquare(XMazeEnd, YMazeEnd+1, End);
    MazeY--;
    for (Y=0;Y<256;Y++)
      for (X=0;X<256;X++) {
        if (map[(Y<<8)+X]<0) {
          this.ceilingMap[(Y<<8)+X] = 16;
          this.floorMap[(Y<<8)+X] = 19;
          this.map[(Y<<8)+X] = -1;
        }
        else {
          this.ceilingMap[(Y<<8)+X] = 16;//(int)(Math.random()*10+10);
          this.floorMap[(Y<<8)+X] = 19;//(int)(Math.random()*10+10);
        }
    }

  }


  public void mapGen() {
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
      createMaze(MazeX,MazeY);
/*    do {
      XMazeBegin =  ((int)(Math.random()*128))+1;
      YMazeBegin = ((int)(Math.random()*2))+1;
    } while (map[(YMazeBegin<<8)+XMazeBegin]>=0);*/
  }

  public void drawFloor() {
    int light=0;
    int mapOffset;
    int textureOffset;
        // calculate starting point from furthestWall
    floorY=(int)((33280*appletHeight)/furthestWall)/2;
    if (floorY<appletHeight) {
      floorDestOffset=(appletWidth*(appletHeight/2))+(floorY*appletWidth);
      ceilingDestOffset=(appletWidth*(appletHeight/2-1))-(floorY*appletWidth);

      for (; floorY<appletHeight/2; floorY++) {
        runStartX=(long)(startRayXpos+Sine[D2D(fullCircle+rayDirection)]*multiplier/floorY);
        runEndX=(long)(startRayXpos+Sine[D2D(rayDirection-quarterCircle)]*multiplier/floorY);
        runStartY=(long)(startRayYpos+Cose[D2D(fullCircle+rayDirection)]*multiplier/floorY);
        runEndY=(long)(startRayYpos+Cose[D2D(rayDirection-quarterCircle)]*multiplier/floorY);
        //these if's make this paint floor all over but it comes out blured(BUG)
        if (runStartX<0) runStartX=1;//startRayXpos+Math.cos(fullCircle+rayDirection)*multiplier/floorY;
        if (runEndX<0) runEndX=1;//startRayXpos+Math.sin(rayDirection-(rotationStep*appletWidth))*multiplier/floorY;
        if (runStartY<0) runStartY=1;//startRayYpos+Math.sin(fullCircle+rayDirection)*multiplier/floorY;
        if (runEndY<0) runEndY=1;//startRayXpos+Math.cos(rayDirection-(rotationStep*appletWidth))*multiplier/floorY;
        if (runStartX>16777216) runStartX=16777216;//startRayXpos+Math.cos(fullCircle+rayDirection)*multiplier/floorY;
        if (runEndX>16777216) runEndX=16777216;//startRayXpos+Math.sin(rayDirection-(rotationStep*appletWidth))*multiplier/floorY;
        if (runStartY>16777216) runStartY=16777216;//startRayYpos+Math.sin(fullCircle+rayDirection)*multiplier/floorY;
        if (runEndY>16777216) runEndY=16777216;//startRayXpos+Math.cos(rayDirection-(rotationStep*appletWidth))*multiplier/floorY;

        textureXStep=(int)((runEndX-runStartX)/appletWidth);
        textureXpos=(int)runStartX;
        textureYStep=(int)((runEndY-runStartY)/appletWidth);
        textureYpos=(int)runStartY;

        if ( (runStartX<0) || (runStartX>16777216) ||
             (runStartY<0) || (runStartY>16777216) ||
             (runEndX<0) || (runEndX>16777216) ||
             (runEndY<0) || (runEndY>16777216) ) {
          yAtMinX=runStartY+((runEndY-runStartY)/(runEndX-runStartX)*(0-runStartX));
          yAtMaxX=runStartY+((runEndY-runStartY)/(runEndX-runStartX)*(16777215-runStartX));
          xAtMinY=runStartX+((runEndX-runStartX)/(runEndY-runStartY)*(0-runStartY));
          xAtMaxY=runStartX+((runEndX-runStartX)/(runEndY-runStartY)*(16777215-runStartY));

          floorDestOffset+=appletWidth;
          ceilingDestOffset-=appletWidth;
        }
        else {
          for (floorX=0; floorX<appletWidth; floorX++) {
            tileOffset=(((textureYpos&0xFFFF0000)>>8)+(textureXpos>>16));
            if (tileOffset!=oldTileOffset) {
              try {
                light=(lightMap[tileOffset]<<8)+128;
                floorTexture=wallTextureData[floorMap[tileOffset]];
                ceilingTexture=wallTextureData[ceilingMap[tileOffset]];
              }
              catch (ArrayIndexOutOfBoundsException e) {System.out.println("error at drawFloorL:tile");};
            }

            pixelOffset=(((textureYpos&64527)>>4))+((textureXpos&65535)>>10);
            try {
              renderBuffer[floorDestOffset]=floorTexture[pixelOffset];
              renderBuffer[ceilingDestOffset]=ceilingTexture[pixelOffset];
            }
            catch (ArrayIndexOutOfBoundsException e) {};//System.out.println("error at drawFloorL:render");};
//            renderBuffer[floorDestOffset]=shadeTable[floorTexture[pixelOffset]+light];
//            renderBuffer[ceilingDestOffset]=shadeTable[ceilingTexture[pixelOffset]+light];

            textureXpos+=textureXStep;
            textureYpos+=textureYStep;

            floorDestOffset++;
            ceilingDestOffset++;
            oldTileOffset=tileOffset;
          }
          ceilingDestOffset-=appletWidth*2;
        }
      }
    }
  }

  public void render() {

    furthestWall=0;

    copyOfPlayerDirection=playerDirection;
    rayDirection=(long)(copyOfPlayerDirection+eightsCircle);
    startRayXpos=playerXpos;
    startRayYpos=playerYpos;
    screenX=0;

        // now calculate walls

    firstRayXMove=(long)(Sine[D2D(fullCircle+(rayDirection))]);
    firstRayYMove=(long)(Cose[D2D(fullCircle+(rayDirection))]);
    lastRayXMove=(long)(Sine[D2D(rayDirection-quarterCircle)]);
    lastRayYMove=(long)(Cose[D2D(rayDirection-quarterCircle)]);

    while (screenX<appletWidth) {
      currentRayXpos=(int)startRayXpos;
      currentRayYpos=(int)startRayYpos;
      XHopSize=(long)( (firstRayXMove+((lastRayXMove-firstRayXMove)*screenX/appletWidth)));
      YHopSize=(long)( (firstRayYMove+((lastRayYMove-firstRayYMove)*screenX/appletWidth)));
      blockHit=-1;

      if (XHopSize>0) {
	if (YHopSize>0)
	  downRight();
	else
	  upRight();
      }
      else {
	if (YHopSize>0)
	  downLeft();
	else
	  upLeft();
      }

      xMeasure=currentRayXpos-startRayXpos;
      yMeasure=currentRayYpos-startRayYpos;
      zBuffer[screenX]=blockDistance=(int)(Math.sqrt((xMeasure*xMeasure)+(yMeasure*yMeasure))/(distanceAdjuster[screenX]/D1D1));
      if (blockDistance>furthestWall)
	furthestWall=blockDistance;

      blockHitRecord[screenX]=blockHit;
      blockDistanceRecord[screenX]=blockDistance;

      if ((blockHit&1)==0)
        textureXRecord[screenX]=((int)currentRayXpos&65535)/1024;
      else
        textureXRecord[screenX]=((int)currentRayYpos&65535)/1024;

      screenX++;
    }

        // calculate and draw the floor

    drawFloor();

        // draw walls

    for (screenX=0; screenX<appletWidth; screenX++) {
      renderBufferVLine(wallTextureData[blockHitRecord[screenX]/2],
                        screenX,
                       (int)((33280*appletHeight)/blockDistanceRecord[screenX]),
                        textureXRecord[screenX],
                        false,
                        blockLightRecord[screenX]);
    }

        // calculate and draw objects

/*    for (counter=0; counter<numObjects; counter++) {
        ax=(long)((objectXpos[counter]-startRayXpos));
        az=(long)((objectZpos[counter]-startRayYpos));
        tz = (long)(ax*Sine[D2D(copyOfPlayerDirection)]+az*Cose[D2D(copyOfPlayerDirection)]);
        if ((tz>0) && (tz<furthestWall)) {
  	  tx = (long)(ax*Cose[D2D(copyOfPlayerDirection)] - az*Sine[D2D(copyOfPlayerDirection)]);
      	  sx = (int)((appletWidth/2)-(tx*(appletWidth/2))/tz);
          drawObject(sx,(int)((33280*appletHeight)/tz),(int)tz,
            lightMap[ (((int)objectZpos[counter]&0xFFFF0000)>>8) + ((int)objectXpos[counter]>>16)]);
        }
      }*/
  }


  public void downRight() {

    intersectionX=(((int)(currentRayXpos)&0xFFFF0000)+65536);
    intersectionY=(((int)(currentRayYpos)&0xFFFF0000)+65536);
    while (blockHit==-1) {
//    XHops=(long)((intersectionX-currentRayXpos)/(XHopSize/(double)D1D1));
//    YHops=(long)((intersectionY-currentRayYpos)/(YHopSize/(double)D1D1));
      XHops=(long)(((intersectionX-currentRayXpos)*D1D1)/(XHopSize));
      YHops=(long)(((intersectionY-currentRayYpos)*D1D1)/(YHopSize));
      if (XHops<YHops) {
	currentRayXpos=intersectionX;
      	currentRayYpos+=(XHops*YHopSize) >>16;
       if (map[(((intersectionY>>16)-1)<<8)+(intersectionX>>16)]>-1) {
          blockHit=map[(((intersectionY>>16)-1)<<8)+(intersectionX>>16)]*2+1;
          blockLightRecord[screenX]=lightMap[((intersectionY&0xFFFF0000)>>8) + (intersectionX>>16)];
        }
	else
	  intersectionX+=65536;
	}
        else {
	  currentRayYpos=intersectionY;
          currentRayXpos+=(YHops*XHopSize) >>16;
          if (map[((intersectionY>>16)<<8)+((intersectionX>>16)-1)]>-1) {
            blockHit=map[((intersectionY>>16)<<8)+((intersectionX>>16)-1)]*2;
            blockLightRecord[screenX]=lightMap[((intersectionY&0xFFFF0000)>>8) + (intersectionX>>16)];
          }
	  else
	    intersectionY+=65536;
	}
      }
  }

  public void upRight() {

    intersectionX=(((int)(currentRayXpos)&0xFFFF0000)+65536);
    intersectionY=(((int)(currentRayYpos)&0xFFFF0000));
    while (blockHit==-1) {
//    XHops=(long)((intersectionX-currentRayXpos)/(XHopSize/(double)D1D1));
//    YHops=(long)((intersectionY-currentRayYpos)/(YHopSize/(double)D1D1));
      XHops=(long)(((intersectionX-currentRayXpos)*D1D1)/(XHopSize));
      YHops=(long)(((intersectionY-currentRayYpos)*D1D1)/(YHopSize));
      if (XHops<YHops) {
      	currentRayXpos=intersectionX;
      	currentRayYpos+=(XHops*YHopSize) >>16;
        if (map[((intersectionY>>16)<<8)+(intersectionX>>16)]>-1) {
          blockHit=map[((intersectionY>>16)<<8)+(intersectionX>>16)]*2+1;
          blockLightRecord[screenX]=lightMap[((intersectionY&0xFFFF0000)>>8) + (intersectionX>>16)];
        }
	else
	  intersectionX+=65536;
      }
      else {
	currentRayYpos=intersectionY;
        currentRayXpos+=(YHops*XHopSize) >>16;
        if (map[(((intersectionY>>16)-1)<<8)+((intersectionX>>16)-1)]>-1) {
          blockHit=map[(((intersectionY>>16)-1)<<8)+((intersectionX>>16)-1)]*2;
          blockLightRecord[screenX]=lightMap[((intersectionY&0xFFFF0000)>>8) + (intersectionX>>16)];
        }
        else
    	  intersectionY-=65536;
      }
    }
  }

  public void downLeft() {

    intersectionX=(((int)(currentRayXpos)&0xFFFF0000));
    intersectionY=(((int)(currentRayYpos)&0xFFFF0000)+65536);
    while (blockHit==-1) {
//    XHops=(long)((intersectionX-currentRayXpos)/(XHopSize/(double)D1D1));
//    YHops=(long)((intersectionY-currentRayYpos)/(YHopSize/(double)D1D1));
      XHops=(long)(((intersectionX-currentRayXpos)*D1D1)/(XHopSize));
      YHops=(long)(((intersectionY-currentRayYpos)*D1D1)/(YHopSize));
      if (XHops<YHops) {
        currentRayXpos=intersectionX;
      	currentRayYpos+=(XHops*YHopSize) >>16;
        if (map[(((intersectionY>>16)-1)<<8)+((intersectionX>>16)-1)]>-1) {
          blockHit=map[(((intersectionY>>16)-1)<<8)+((intersectionX>>16)-1)]*2+1;
          blockLightRecord[screenX]=lightMap[((intersectionY&0xFFFF0000)>>8) + (intersectionX>>16)];
        }
        else
   	  intersectionX-=65536;
      }
      else {
        currentRayYpos=intersectionY;
        currentRayXpos+=(YHops*XHopSize) >>16;
        if (map[((intersectionY>>16)<<8)+(intersectionX>>16)]>-1) {
          blockHit=map[((intersectionY>>16)<<8)+(intersectionX>>16)]*2;
          blockLightRecord[screenX]=lightMap[((intersectionY&0xFFFF0000)>>8) + (intersectionX>>16)];
        }
        else
          intersectionY+=65536;
      }
    }
  }

  public void upLeft() {

    intersectionX=(((int)(currentRayXpos)&0xFFFF0000));
    intersectionY=(((int)(currentRayYpos)&0xFFFF0000));
    while (blockHit==-1) {
//    XHops=(long)((intersectionX-currentRayXpos)/(XHopSize/(double)D1D1));
//    YHops=(long)((intersectionY-currentRayYpos)/(YHopSize/(double)D1D1));
      XHops=(long)(((intersectionX-currentRayXpos)*D1D1)/(XHopSize));
      YHops=(long)(((intersectionY-currentRayYpos)*D1D1)/(YHopSize));
      if (XHops<YHops) {
        currentRayXpos=intersectionX;
      	currentRayYpos+=(XHops*YHopSize) >>16;
        if (map[((intersectionY>>16)<<8)+((intersectionX>>16)-1)]>-1) {
          blockHit=map[((intersectionY>>16)<<8)+((intersectionX>>16)-1)]*2+1;
          blockLightRecord[screenX]=lightMap[((intersectionY&0xFFFF0000)>>8) + (intersectionX>>16)];
        }
        else
     	 intersectionX-=65536;
      }
      else {
        currentRayYpos=intersectionY;
        currentRayXpos+=(YHops*XHopSize) >>16;
        if (map[(((intersectionY>>16)-1)<<8)+(intersectionX>>16)]>-1) {
          blockHit=map[(((intersectionY>>16)-1)<<8)+(intersectionX>>16)]*2;
          blockLightRecord[screenX]=lightMap[((intersectionY&0xFFFF0000)>>8) + (intersectionX>>16)];
        }
        else
  	  intersectionY-=65536;
      }
    }
  }

  public void destroy() {
    myGraphics.dispose();
  }

  public void update(Graphics g) { // required for netscape compatibility
  }

  public void paint(Graphics g) { // required for netscape compatibility
  }

  public void start() {

    if (initialiser==null) {
      initialiser = new Thread(this,"initialiser");
      initialiser.start();
    }

    if (title==null) {
      title = new Thread(this,"titleScreen");
      title.start();
    }
  }

  public void initialiser() {

    getAppletContext().showStatus("[java maze] One moment...");

    addKeyListener(this);

    myGraphics=getGraphics();
    appletWidth=getSize().width;
    appletHeight=getSize().height;
    multiplier=(long)(33280*appletWidth/2*1.4/D1D1);

    initSineCose(360);
    
    renderBuffer=new int[appletWidth*appletHeight];

    map=new int[65536];
    lightMap=new int[65536];
    floorMap=new int[65536];
    ceilingMap=new int[65536];

    blockLightRecord=new int[appletWidth];
    blockHitRecord=new int[appletWidth];
    blockDistanceRecord=new int[appletWidth];
    textureXRecord=new int[appletWidth];

    loadTextures();
    createLightMap();


    objectXpos=new long[numObjects];
    objectZpos=new long[numObjects];
    distanceAdjuster=new long[appletWidth];

    myColorModel=new IndexColorModel(16, 256*256, paletteReds,paletteGreens,paletteBlues);
    shadeTable=new int[65536];
    zBuffer=new int[appletWidth];

    initGame();
    requestFocus();
  }

  public void initGame() {
    Object ap = getParent();
    while (! (ap instanceof Frame))
      ap = ((Component)ap).getParent();
    Frame F = (Frame) ap;
    gameInfo newGame = new gameInfo(F,"New Game",secs,MazeX,MazeY);
    if (newGame.go()==2) {
      MazeX = newGame.getMazeX();
      MazeY = newGame.getMazeY();
    }
    else {
      System.out.println("חרקיקי");
      destroy();
      return;
    }
    System.out.println("init game");
    gameOver = false;
    secs = 0;
    if (renderer!=null) renderer=null;
    System.out.println("killed him!!!");
    mapGen();
    for (counter=0; counter<numObjects; counter++) {
      objectZpos[counter]=(Math.round(Math.random()*255)*65536)+32768;
      objectXpos[counter]=(Math.round(Math.random()*255)*65536)+32768;
    }

    rotationStep=(long)(((double)fullCircle/(appletWidth*4))*D1D1);

    double firstRayXMove=Sine[D2D(fullCircle/8*3)]/D1D1;
    double lastRayXMove=Sine[D2D(fullCircle/8*5)]/D1D1;
    double firstRayYMove=Cose[D2D(fullCircle/8*3)]/D1D1;
    double lastRayYMove=Cose[D2D(fullCircle/8*5)]/D1D1;
    for (counter=0; counter<appletWidth; counter++) {
      double XHopSize1=(firstRayXMove+((lastRayXMove-firstRayXMove)*counter/appletWidth));
      double YHopSize1=(firstRayYMove+((lastRayYMove-firstRayYMove)*counter/appletWidth));
      distanceAdjuster[counter]=(long)(Math.sqrt((XHopSize1*XHopSize1)+(YHopSize1*YHopSize1))*1.4*D1D1);
    }


    getAppletContext().showStatus("[java maze] number crunching...");
//    createShadeTable(shadeTable,myColorModel, 0,0,0);

    getAppletContext().showStatus("[java maze] starting...");


        // init end

    playerXpos=(65536*XMazeBegin)+32768;
    playerYpos=(65536*YMazeBegin)+32768;
    playerDirection=fullCircle/4;

    rightStepping=leftStepping=turningLeft=turningRight=runningForwards=runningBackwards=false;

    if (renderer==null) {
      renderer = new Thread(this,"renderer");
      renderer.start();
    }

  }
  public void run() {
    if (Thread.currentThread().getName().equals("initialiser"))
      initialiser();
    if (Thread.currentThread().getName().equals("renderer"))
      renderer();
    if (Thread.currentThread().getName().equals("titleScreen"))
      title();
  }


  public void title() {
    while (myGraphics==null) {}
    myGraphics.setColor(Color.black);
    myGraphics.fillRect(0,0,appletWidth,appletHeight);
  }

  public void renderer() {
    frames=0;
    MemoryImageSource pictureArray=new MemoryImageSource(appletWidth,  appletHeight, myColorModel,  renderBuffer,  0,  appletWidth);
    pictureArray.setAnimated(true);
    Image displayImage=createImage(pictureArray);

    newtime=System.currentTimeMillis()+1000;
    while (!gameOver) {
      long oldPlayerXpos=playerXpos,oldPlayerYpos = playerYpos;
      if (System.currentTimeMillis()>newtime) {
        getAppletContext().showStatus("[java maze] "+frames+ "FPS");
	frames=0;
	newtime+=1000;
        secs++;
      }

      render();
      pictureArray.newPixels();
      if (!showMap) myGraphics.drawImage(displayImage,0,0,this);
      else          showMazeMap(myGraphics);

      if (turningLeft) {
        playerDirection+=fullCircle/48;
	if (playerDirection>fullCircle)
	  playerDirection-=fullCircle;
      }

      if (turningRight) {
        playerDirection-=fullCircle/48;
	if (playerDirection<0)
	  playerDirection+=fullCircle;
      }

      if (playerDirection%90==0) playerDirection++;
      
      if (rightStepping) {
        playerXpos+=Sine[D2D(playerDirection-(fullCircle/4))]/6;
        playerYpos+=Cose[D2D(playerDirection-(fullCircle/4))]/6;
      }

      if (leftStepping) {
        playerXpos+=Sine[D2D(playerDirection+(fullCircle/4))]/6;
        playerYpos+=Cose[D2D(playerDirection+(fullCircle/4))]/6;
      }

      if (runningForwards) {
        playerXpos+=Sine[D2D(playerDirection)]/6;
        playerYpos+=Cose[D2D(playerDirection)]/6;
      }

      if (runningBackwards) {
        playerXpos-=Sine[D2D(playerDirection)]/6;
        playerYpos-=Cose[D2D(playerDirection)]/6;
      }

      int pY = (int)(playerYpos/65536);  //is actualy /56 << 8
      int pX = (int)(playerXpos/65536);
      if (map[(pY<<8)+pX]>=0) {
        if (map[(pY<<8)+pX]==End) gameOver=true;
        playerXpos=oldPlayerXpos;
        playerYpos=oldPlayerYpos;
        System.out.print("ouch!!,hit a wall...  ");
        System.out.print(pY);
        System.out.print(",");
        System.out.print(pX);
        System.out.print("=");
        System.out.println(map[(pY<<8)+pX]);
      }
      frames++;
    }
    System.out.println("yeh the game is over #I");
    initGame();
  }

  public void stop() {
    if (renderer!=null) {
      renderer.stop();
      renderer=null;
    }
  }

  public void keyPressed(KeyEvent event) {
    int keyPressed=event.getKeyCode();
    mapShown = false;
    switch(keyPressed) {
      case KeyEvent.VK_TAB:  showMap=!showMap;
                           break;
      case KeyEvent.VK_UP:
			runningForwards=true;
			break;
      case KeyEvent.VK_DOWN:
			runningBackwards=true;
			break;
      case KeyEvent.VK_LEFT:
            if (event.isControlDown())
                leftStepping=true;
            else
                turningLeft=true;
			break;
      case KeyEvent.VK_RIGHT:
            if (event.isControlDown())
                rightStepping=true;
            else
                turningRight=true;
			break;
      }
      if ((showMap)&&(event.isShiftDown())) updateMapLocation();
  }

  public void keyTyped(KeyEvent event) {
  }

  public void keyReleased(KeyEvent event) {
    int keyPressed=event.getKeyCode();
    switch (keyPressed) {
      case KeyEvent.VK_UP:   runningForwards=false;             break;
      case KeyEvent.VK_DOWN: runningBackwards=false;            break;
      case KeyEvent.VK_LEFT: turningLeft=leftStepping=false;    break;
      case KeyEvent.VK_RIGHT:turningRight=rightStepping=false;  break;
    }
  }
  public void updateMapLocation() {
    if (runningBackwards)
      if (mapY<256-5-64) mapY+=5;else mapY=256-64;
    if (runningForwards)
      if (mapY>5) mapY-=5;else mapY=0;
    if (turningLeft)
      if (mapX>5) mapX-=5;else mapX=0;
    if (turningRight)
      if (mapX<256-64-5) mapX+=5;else mapX=256-64;
    rightStepping=leftStepping=turningLeft=turningRight=runningForwards=runningBackwards=false;
    mapShown = false;
  }
  public void showMazeMap(Graphics g) {
    if (!mapShown) {
      mapShown = true;
      g.setColor(Color.blue);
      g.fillRect(0,0,appletWidth,appletHeight);
      int Xw = appletWidth/32,Yw = appletHeight/32;
      for (int y=mapY;(y-mapY)*Yw<appletHeight;y++)
        for (int x=mapX;(x-mapX)*Xw<appletWidth;x++)
          if ((y<256)&&(x<256)) {
            if (map[(y<<8)+x]>1 ) g.setColor(Color.red);
            else if (map[(y<<8)+x]==0 ) g.setColor(Color.blue);
            else if (map[(y<<8)+x]==1 ) g.setColor(Color.green);
            else                  g.setColor(Color.black);
            g.fillRect((x-mapX)*Xw,(y-mapY)*Yw,Xw,Yw);
          }
      g.setColor(Color.yellow);
      int playerAngle = (int)(this.playerDirection)-90;
      if (playerAngle<0) playerAngle+=360;
      if (playerAngle<45) g.fillArc((int)(((playerXpos/65536)-mapX)*Xw),(int)((playerYpos/65536)-mapY)*Yw,Xw,Yw,playerAngle+45,270+playerAngle);
      else if (playerAngle>315) g.fillArc((int)(((playerXpos/65536)-mapX)*Xw),(int)((playerYpos/65536)-mapY)*Yw,Xw,Yw,-300+playerAngle,playerAngle-45);
      else g.fillArc((int)(((playerXpos/65536)-mapX)*Xw),(int)((playerYpos/65536)-mapY)*Yw,Xw,Yw,playerAngle+45,270);
    }
  }
  int D2D(long r) {
    if (r<0) r+=360;
    r%=360;
    return (int)r;
  }
  void initSineCose(int num) {
    Sine = new long[num];
    Cose = new long[num];
    double r=0,f=(2*Math.PI)/(num);
    for (int i=0;i<num;i++,r+=f) {
      Sine[i] = (long)(Math.sin(r)*D1D1);
      Cose[i] = (long)(Math.cos(r)*D1D1);
    }
  }
}
