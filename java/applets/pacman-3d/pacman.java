
import java.applet.*;
import java.awt.*;
import java.net.*;
import java.awt.image.*;
import java.awt.event.*;
import java.util.Vector;

public final class pacman extends Applet implements Runnable, KeyListener
{
  final static int  Wall= 0;  //also in maze generator
  final static int  Path= -1;
  final static int  Begin= 1;  // index of texture marks begin
  final static int  End= 0;  // index of texture marks end
  final static int  MazeMaxX= 256;
  final static int  MazeMaxY= 256;
  final static int  GoUp= 0;
  final static int  GoDown= 1;
  final static int  GoLeft= 2;
  final static int  GoRight= 3;  //yeahh till here in maze generator

  final static int  numEatSecs = 10;
  int eatSecs;

  final static byte GoAwayImage1 = 3;
  final static byte GoHomeImage1 = 2;
  final static byte GoHomeImage2 = 2;
  final static byte GoAwayEatImage1 = 5;
  final static byte GoHomeEatImage1 = 4;

  final static double D1D1 = 65536;
  final static long D1D1l = 65536;

  final static long fullCircle=360;//Math.PI*2;
  final static long quarterCircle = fullCircle/4;
  final static long eightsCircle = fullCircle/8;

  long multiplier;


  final int numWallTextures=11; //defined also in mazeGenerator
  final int numFloorTextures=9;  //defined also in mazeGenerator
  final int numObjectTextures=6;
  final int maxNumMonsters=10;
        int numMonsters = 4;
        int numFood     =4;

  Graphics myGraphics;
  monster[] monsters=new monster[maxNumMonsters];
  mazeGenerator createMaze = new mazeGenerator();
  gameStatus gameStatusDialog;

  int numObjects=1000;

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
//int lightMap[];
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
//  int blockLightRecord[];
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

  int[] floorTexture;
  int[] ceilingTexture;

  int pixel;
  int tileOffset;
  int oldTileOffset=666;
  int pixelOffset;

  boolean drawingFloor;
  int pixelsSkipped;
   //maze data
  int MazeX=8,MazeY=8;
  boolean showMap = false,mapShown=false;
  int mapX=0,mapY=0;
  boolean gameOver = false;
  long secs = 0;
  // math
  long[] Sine,Cose;
  //for objects
  ODrawData[] v;
  int numODraw = 0;
  int[] objectsMap;
  byte[] objectType;
  boolean eating=false;
  long points = 0;

  //sound
  boolean useSound = true;
  AudioClip startGameSound;
  AudioClip endGameSound;
  AudioClip deadSound;
  AudioClip eatNormalSound;
  AudioClip eatTimeDoneSound;
  AudioClip eatStartSound;
  AudioClip eatMonsterSound;
  AudioClip gameOverSound;
  AudioClip errorSound;

  public pacman() { // required for netscape compatibility
  }

  public String getAppletInfo() {
    return "Java 3d Pac Man\nYaniv Fais 2000 http://www.geocities.com/yf1yf1yf1/\n";  }

/*void createLightMap() {
    PixelGrabber convertor;
    int[] tempTextureData=new int[256*256];

    Image lightMapImage=getImage(getCodeBase(),"graphics/lights.jpg");
    MediaTracker watch=new MediaTracker(this);
    watch.addImage(lightMapImage,1);

    try {
      watch.waitForAll();
    }
    catch (InterruptedException i) {
      System.out.println("Image loading interrupted");
      if (useSound) errorSound.play();
      Thread.currentThread().stop();
    }

    convertor=new PixelGrabber(lightMapImage,0,0,256,256,tempTextureData,0,256);
    try {
      convertor.grabPixels();
    }
    catch (InterruptedException i) {
      System.out.println("Pixel grabber interrupted");
      if (useSound) errorSound.play();
    }

    int doc;
    for (doc=0; doc<65536; doc++) {
      lightMap[doc]=(tempTextureData[doc]&255)+64;
      if (lightMap[doc]>255)
        lightMap[doc]=255;
    }


  }*/

  public void loadTextureSet(int numTextures, String filename, int[][] destArray) {
    loadTextureSet(numTextures, filename, destArray,0);
  }
  public void loadTextureSet(int numTextures, String filename, int[][] destArray,int off) {
    Image tempTexture;
    int[] tempTextureData=new int[64*64];
    PixelGrabber textureGrabber;

    for (counter=0; counter<numTextures; counter++) {

      getAppletContext().showStatus("[java pacman] Loading "+filename+" #"+(counter+1)+"/"+numTextures);
      tempTexture=getImage(getCodeBase(),/*"graphics/"+*/filename+counter+".jpg");
      MediaTracker watch=new MediaTracker(this);
      watch.addImage(tempTexture,1);
      gameStatusDialog.goOn();
      try {
      	watch.waitForAll();
      }
      catch (InterruptedException i) {
	System.out.println("Image loading interrupted");
        if (useSound) errorSound.play();
	Thread.currentThread().stop();
      }

      if (watch.isErrorAny()==true) {
	System.out.println("Problems loading texture");
        if (useSound) errorSound.play();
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
        if (useSound) errorSound.play();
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
            if (useSound) errorSound.play();
          }
        }
      }
    }
  }

  public void renderBufferVLine(int texture[],int screenX,int height, int textureX, boolean transparent) {
//    int light=(lightLevel<<8)+128;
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

  public boolean checkDrawObject(int screenX, int height,int distance ) {
    if (height>0) {
      if ( ((screenX+(height/2)) >=0) && ((screenX-(height/2)) <appletWidth))  {
        int currentScreenX=screenX-height/2;
        if (currentScreenX<0) currentScreenX = 0;
        if (zBuffer[currentScreenX]>distance)
          return true;
      }
    }
    return false;
  }
  public void drawObject(int screenX, int height, int distance,int object) {
    int textureX;
    int currentTextureX=0;
    int textureXStep =(64<<16)/height;
    int endScreenX=screenX+(height/2);
    int currentScreenX=screenX-height/2;

//    System.out.println("drawingO");
    if (endScreenX>appletWidth)
      endScreenX=appletWidth;

    if (currentScreenX<0) {
      currentTextureX-=(textureXStep*currentScreenX);
      currentScreenX=0;
    }
    while (currentScreenX<endScreenX) {
      if (zBuffer[currentScreenX]>distance)
        renderBufferVLine(objectTextureData[object],currentScreenX, height,currentTextureX>>16,true);
      currentScreenX++;
      currentTextureX+=textureXStep;
    }
  }


  public void drawFloor() {
//    int light=0;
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
//              light=(lightMap[tileOffset]<<8)+128;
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
                        false);
//                        blockLightRecord[screenX]);
    }

        // calculate and draw objects
    this.numODraw=0;
    for (counter=0; counter<numObjects; counter++) {
        ax=(long)((objectXpos[counter]-startRayXpos));
        az=(long)((objectZpos[counter]-startRayYpos));
        tz = (long)((ax/D1D1)*Sine[D2D(copyOfPlayerDirection)]+(az/D1D1)*Cose[D2D(copyOfPlayerDirection)]);
        if ((tz>0) && (tz<furthestWall)) {
          tx = (long)((ax/D1D1)*Cose[D2D(copyOfPlayerDirection)] - (az/D1D1)*Sine[D2D(copyOfPlayerDirection)]);
          sx = (int)((appletWidth/2)-(tx*(appletWidth/2))/tz);
          if (checkDrawObject(sx,(int)((33280*appletHeight)/tz),(int)tz)) {
            v[numODraw++].set(ax,az,tz,tx,sx,objectType[counter]);
          }
        }
      }
    qsort(0,numODraw-1);
    if (numODraw>8) System.out.println(numODraw);
    for (counter=0;counter<numODraw;counter++) {
      ODrawData dd = (ODrawData)v[counter];
      ax = dd.ax;
      az = dd.az;
      tz = dd.tz;
      tx = dd.tx;
      sx = dd.sx;
      drawObject(sx,(int)((33280*appletHeight)/tz),(int)tz,
        /*lightMap[ (((int)objectZpos[counter]&0xFFFF0000)>>8) + ((int)objectXpos[counter]>>16)],*/dd.object);
//    System.out.println(tz);
    }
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
//          blockLightRecord[screenX]=lightMap[((intersectionY&0xFFFF0000)>>8) + (intersectionX>>16)];
        }
	else
	  intersectionX+=65536;
	}
        else {
	  currentRayYpos=intersectionY;
          currentRayXpos+=(YHops*XHopSize) >>16;
          if (map[((intersectionY>>16)<<8)+((intersectionX>>16)-1)]>-1) {
            blockHit=map[((intersectionY>>16)<<8)+((intersectionX>>16)-1)]*2;
//            blockLightRecord[screenX]=lightMap[((intersectionY&0xFFFF0000)>>8) + (intersectionX>>16)];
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
//          blockLightRecord[screenX]=lightMap[((intersectionY&0xFFFF0000)>>8) + (intersectionX>>16)];
        }
	else
	  intersectionX+=65536;
      }
      else {
	currentRayYpos=intersectionY;
        currentRayXpos+=(YHops*XHopSize) >>16;
        if (map[(((intersectionY>>16)-1)<<8)+((intersectionX>>16)-1)]>-1) {
          blockHit=map[(((intersectionY>>16)-1)<<8)+((intersectionX>>16)-1)]*2;
//          blockLightRecord[screenX]=lightMap[((intersectionY&0xFFFF0000)>>8) + (intersectionX>>16)];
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
//          blockLightRecord[screenX]=lightMap[((intersectionY&0xFFFF0000)>>8) + (intersectionX>>16)];
        }
        else
   	  intersectionX-=65536;
      }
      else {
        currentRayYpos=intersectionY;
        currentRayXpos+=(YHops*XHopSize) >>16;
        if (map[((intersectionY>>16)<<8)+(intersectionX>>16)]>-1) {
          blockHit=map[((intersectionY>>16)<<8)+(intersectionX>>16)]*2;
//          blockLightRecord[screenX]=lightMap[((intersectionY&0xFFFF0000)>>8) + (intersectionX>>16)];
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
//          blockLightRecord[screenX]=lightMap[((intersectionY&0xFFFF0000)>>8) + (intersectionX>>16)];
        }
        else
     	 intersectionX-=65536;
      }
      else {
        currentRayYpos=intersectionY;
        currentRayXpos+=(YHops*XHopSize) >>16;
        if (map[(((intersectionY>>16)-1)<<8)+(intersectionX>>16)]>-1) {
          blockHit=map[(((intersectionY>>16)-1)<<8)+(intersectionX>>16)]*2;
//          blockLightRecord[screenX]=lightMap[((intersectionY&0xFFFF0000)>>8) + (intersectionX>>16)];
        }
        else
  	  intersectionY-=65536;
      }
    }
  }

  public void destroy() {
    myGraphics.dispose();
    gameStatusDialog.destroy();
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

    Object ap = getParent();
    while (! (ap instanceof Frame))
      ap = ((Component)ap).getParent();
    Frame F = (Frame) ap;
    gameStatusDialog  = new gameStatus(F,"Game Status:",numFloorTextures+numObjectTextures+numWallTextures+2);
    gameStatusDialog.show();

    startGameSound = this.getAudioClip(getCodeBase(),"sound/kansas.au");
    endGameSound = this.getAudioClip(getCodeBase(),"sound/Hrescue.au");
    deadSound = this.getAudioClip(getCodeBase(),"sound/Hdead.au");
    eatNormalSound = this.getAudioClip(getCodeBase(),"sound/eatNormal.au");
    eatTimeDoneSound = this.getAudioClip(getCodeBase(),"sound/canEat.au");
    eatStartSound = this.getAudioClip(getCodeBase(),"sound/Charge.au");
    eatMonsterSound = this.getAudioClip(getCodeBase(),"sound/yea.au");
    gameOverSound = this.getAudioClip(getCodeBase(),"sound/gameOver.au");
    errorSound = this.getAudioClip(getCodeBase(),"sound/error.au");

    gameStatusDialog.goOn();
    getAppletContext().showStatus("[java pacman] One moment...");

    addKeyListener(this);

    myGraphics=getGraphics();
    appletWidth=getSize().width;
    appletHeight=getSize().height-15;
    multiplier=(long)(33280*appletWidth/2*1.4/D1D1);

    initSineCose(360);

    renderBuffer=new int[appletWidth*Math.abs(appletHeight)];

    map=new int[65536];
//    lightMap=new int[65536];
    floorMap=new int[65536];
    ceilingMap=new int[65536];
    gameStatusDialog.goOn();

  //  blockLightRecord=new int[appletWidth];
    blockHitRecord=new int[appletWidth];
    blockDistanceRecord=new int[appletWidth];
    textureXRecord=new int[appletWidth];

    loadTextures();
//  createLightMap();


    objectsMap = new int[65536];

    distanceAdjuster=new long[appletWidth];

    myColorModel=new IndexColorModel(16, 256*256, paletteReds,paletteGreens,paletteBlues);
    zBuffer=new int[appletWidth];
    gameStatusDialog.setDone();
    initGame();
    requestFocus();
  }

  public void initGame() {
    Object ap = getParent();
    while (! (ap instanceof Frame))
      ap = ((Component)ap).getParent();
    Frame F = (Frame) ap;
    gameInfo newGame = new gameInfo(F,"New Game",secs,MazeX,MazeY,numMonsters,points);

    if (newGame.go()==2) {
      MazeX = newGame.getMazeX();
      MazeY = newGame.getMazeY();
      numMonsters = newGame.getNumMonsters();
    }
    else {
      System.out.println("חרקיקי");
      destroy();
      if (useSound) gameOverSound.play();
      gameStatusDialog.setOver();
      return;
    }
    System.out.println("init game");
    if (useSound) startGameSound.play();
    gameOver = false;
    eating = false;
    points = 0;
    secs = 0;
    eatSecs = 0;
    if (renderer!=null) renderer=null;
    map = createMaze.mapGen(MazeX,MazeY,map,ceilingMap,floorMap);
    counter = 0;
    numObjects = 0;
    for (int y=0;y<MazeY;y++)
      for (int x=0;x<MazeX;x++)
        if ((this.map[(y<<8)+x]==Path)) {
          objectsMap[(y<<8)+x] = (0);
          numObjects++;
        }
        else  objectsMap[(y<<8)+x] = -1;
    for (int i=0;i<numFood;i++) {
      int y,x;
      do {
        y = (int)(Math.random()*this.MazeY);
        x = (int)(Math.random()*this.MazeX);
      } while (map[(y<<8)+x]!=Path);
      objectsMap[(y<<8)+x] = 1;
      numObjects++;
    }

    for (int i=0;i<numMonsters;i++) {
      boolean done = false;
      while (!done) {
        int x =(int)( Math.random()*255);
        int y = (int)(Math.random()*255);
        if (map[(y<<8)+x]==Path) {
         monsters[i] = new monster(x,y,map);
         numObjects++;
         done = true;
        }
      }
    }
    objectXpos=new long[numObjects];
    objectZpos=new long[numObjects];
    objectType = new byte[numObjects];
    newObjects();
    v = new ODrawData[numObjects];
    for (counter=0;counter<numObjects;counter++) {
      v[counter] = new ODrawData(0L,0L,0L,0L,0,(byte)0);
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


    getAppletContext().showStatus("[java pacman] number crunching...");
//    createShadeTable(shadeTable,myColorModel, 0,0,0);

    getAppletContext().showStatus("[java pacman] starting...");


        // init end

    playerXpos=(65536*createMaze.XMazeBegin)+32768;
    playerYpos=(65536*createMaze.YMazeBegin)+32768;
    playerDirection=fullCircle/4+1;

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

    newtime=((System.currentTimeMillis()/1000)*1000)+1000;
    int pY = (int)(playerYpos/65536);
    int pX = (int)(playerXpos/65536);
    byte specialEaten=0;
    while (!gameOver) {
      long oldPlayerXpos=playerXpos,oldPlayerYpos = playerYpos;
      long time = System.currentTimeMillis();
      if (time>=newtime) {
        if (eating) {
          eatSecs++;
          drawPoints();
        }
        if (eatSecs>numEatSecs) {
          eating = false;
          eatSecs = 0;
          specialEaten = 0;
          System.out.println("done eating");
          if (useSound) eatTimeDoneSound.play();
          drawPoints();
        }
        if (!eating) getAppletContext().showStatus("[java pacman] "+frames+ "FPS");
        else         getAppletContext().showStatus("[java pacman] "+frames+ "FPS eating,time left:"+(numEatSecs-eatSecs)+" seconds.");
	frames=0;
	newtime+=1000;
        secs++;
        monstersMove((int)(time%1000));
        mapShown=false;
      }

      else monstersUpdate((int)(time%1000));

      checkMonsters(pX,pY);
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

      pY = (int)(playerYpos/65536);
      pX = (int)(playerXpos/65536);
      int counter = objectsMap[(pY<<8)+pX];
      if (counter>=0) {
        if (counter == 1) {
          points+=2500*(specialEaten+1);
          drawPoints();
          eatSecs = -5*specialEaten;  //this is a lot of time
          specialEaten++;
          eating=true;
          System.out.println("wann'a grab lunch ?...");
          if (useSound) eatStartSound.play();
        }
        else if (useSound) eatNormalSound.play();

        objectsMap[(pY<<8)+pX] = -1;
        newObjects();
        monstersMove((int)(time%1000));
        System.out.println("yum...");
        points+=1000;
        drawPoints();
      }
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
    if ((useSound)&&(points>0)) endGameSound.play();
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
      for (counter=0;counter<numObjects;counter++) {
        if (objectType[counter]==0) {
          g.setColor(Color.white);
          g.fillArc((int)((objectXpos[counter]>>16)-mapX)*Xw+2,(int)((objectZpos[counter]>>16)-mapY)*Yw+2,Xw-4,Yw-4,0,360);
        }
        else if (objectType[counter]==1) {
          g.setColor(Color.orange);
          g.fillRect((int)((objectXpos[counter]>>16)-mapX)*Xw+2,(int)((objectZpos[counter]>>16)-mapY)*Yw+2,Xw-4,Yw-4);
        }
      }
      g.setColor(Color.cyan);
      for (counter=0;counter<numMonsters;counter++) {
        g.fillArc((int)(monsters[counter].x-mapX)*Xw,(int)(monsters[counter].y-mapY)*Yw,Xw,Yw,0,360);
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
  void newObjects() {
    int counter = 0;
    for (int y=0;y<MazeY;y++)
      for (int x=0;x<MazeX;x++)
        if ((objectsMap[(y<<8)+x]>=0)) {
          objectZpos[counter  ] = y*65536+32768;
          objectXpos[counter  ] = x*65536+32768;
          objectType[counter++  ] = (byte) objectsMap[(y<<8)+x];
//          objectsMap[(y<<8)+x] = (counter++);
        }
    for (int i=0;i<numMonsters;i++) {
      objectZpos[counter  ] = monsters[i].y*65536+32768;
      objectXpos[counter  ] = monsters[i].x*65536+32768;
      objectType[counter++] = GoHomeImage1;
    }
    numObjects = counter;
  }
  void qsort(int low,int high) {
    int l=low,r=high;
    ODrawData D;
    boolean i=false;
    if (low<high)
      while (l!=r) {
        long L = ((ODrawData)v[l]).tz;
        long R = ((ODrawData)v[r]).tz;
        if (L<R) {

          D = v[l];
          v[l]=v[r];
          v[r]=D;
          i = !i;
        }
        if (i) r--;else l++;
        if (l>low) qsort(low,l-1);
        if (r<high) qsort(r+1,high);
      }
  }
  void monstersMove(int time) {
/*    byte pDirection;
    if ((playerDirection>45)&&(playerDirection<135)) pDirection = GoLeft;
    else if ((playerDirection>135)&&(playerDirection<225)) pDirection = GoUp;
    else if ((playerDirection>225)&&(playerDirection<315)) pDirection = GoRight;
    else                                                   pDirection = GoDown;
    System.out.println(pDirection);*/
    for (int i=0;i<numMonsters;i++) {
       byte direction = monsters[i].direction;
       monsters[i].move(map,objectXpos[numObjects-numMonsters+i],objectZpos[numObjects-numMonsters+i]);
       objectZpos[numObjects-numMonsters+i] = monsters[i].updateY(time);
       objectXpos[numObjects-numMonsters+i] = monsters[i].updateX(time);
       int y = monsters[i].y,x=monsters[i].x,px=(int)(playerXpos/65536),py=(int)(playerYpos/65536);
       if (monsters[i].oldDistance(px,py)>monsters[i].newDistance(px,py))
//         objectType[numObjects-numMonsters+i]= (objectType[numObjects-numMonsters+i]== GoHomeImage1) ? GoHomeImage2 : GoHomeImage1;
           objectType[numObjects-numMonsters+i] = (eating) ? GoHomeEatImage1 : GoHomeImage1;
       else
         objectType[numObjects-numMonsters+i] = (eating) ? GoAwayEatImage1 : GoAwayImage1;
/*       if ((pDirection==GoUp)) {  // look up
         if (direction==GoUp) objectType[numObjects-numMonsters+i]=GoAwayImage1;
         if (direction==GoDown) objectType[numObjects-numMonsters+i]=GoHomeImage1;
         if (direction==GoLeft) objectType[numObjects-numMonsters+i]=GoRightImage1;
         if (direction==GoRight) objectType[numObjects-numMonsters+i]=GoLeftImage1;
       }
       else if ((pDirection==GoDown)) {  // look down
         if (direction==GoUp) objectType[numObjects-numMonsters+i]=GoHomeImage1;
         if (direction==GoDown) objectType[numObjects-numMonsters+i]=GoAwayImage1;
         if (direction==GoLeft) objectType[numObjects-numMonsters+i]=GoLeftImage1;
         if (direction==GoRight) objectType[numObjects-numMonsters+i]=GoRightImage1;
       }
       else if ((pDirection==GoLeft)) {  // look left
         if (direction==GoUp) objectType[numObjects-numMonsters+i]=GoLeftImage1;
         if (direction==GoDown) objectType[numObjects-numMonsters+i]=GoRightImage1;
         if (direction==GoLeft) objectType[numObjects-numMonsters+i]=GoAwayImage1;
         if (direction==GoRight) objectType[numObjects-numMonsters+i]=GoHomeImage1;
       }
       else if ((pDirection==GoRight)) {  // look left
         if (direction==GoUp) objectType[numObjects-numMonsters+i]=GoRightImage1;
         if (direction==GoDown) objectType[numObjects-numMonsters+i]=GoLeftImage1;
         if (direction==GoLeft) objectType[numObjects-numMonsters+i]=GoHomeImage1;
         if (direction==GoRight) objectType[numObjects-numMonsters+i]=GoAwayImage1;
       }
   /*    if ((y>py)&&(x>px)) {
         if (direction==GoUp) objectType[numObjects-numMonsters+i]=GoLeftImage1;
         if (direction==GoDown) objectType[numObjects-numMonsters+i]=GoRightImage1;
         if (direction==GoLeft) objectType[numObjects-numMonsters+i]=GoAwayImage1;
         if (direction==GoRight) objectType[numObjects-numMonsters+i]=GoHomeImage1;
       }
       else if ((y>py)&&(x<px)) {
         if (direction==GoUp) objectType[numObjects-numMonsters+i]=GoRightImage1;
         if (direction==GoDown) objectType[numObjects-numMonsters+i]=GoLeftImage1;
         if (direction==GoLeft) objectType[numObjects-numMonsters+i]=GoHomeImage1;
         if (direction==GoRight) objectType[numObjects-numMonsters+i]=GoAwayImage1;
       }
       else if ((y<py)&&(x>px)) {
         if (direction==GoUp) objectType[numObjects-numMonsters+i]=GoHomeImage1;
         if (direction==GoDown) objectType[numObjects-numMonsters+i]=GoAwayImage1;
         if (direction==GoLeft) objectType[numObjects-numMonsters+i]=GoLeftImage1;
         if (direction==GoRight) objectType[numObjects-numMonsters+i]=GoRightImage1;
       }
       else if ((y<py)&&(x<px)) {
         if (direction==GoUp) objectType[numObjects-numMonsters+i]=GoHomeImage1;
         if (direction==GoDown) objectType[numObjects-numMonsters+i]=GoAwayImage1;
         if (direction==GoLeft) objectType[numObjects-numMonsters+i]=GoRightImage1;
         if (direction==GoRight) objectType[numObjects-numMonsters+i]=GoLeftImage1;
       }
       else  if ((y==py)&&(x<px)) {
         if (direction==GoUp) objectType[numObjects-numMonsters+i]=GoLeftImage1;
         if (direction==GoDown) objectType[numObjects-numMonsters+i]=GoRightImage1;
         if (direction==GoLeft) objectType[numObjects-numMonsters+i]=GoHomeImage1;
         if (direction==GoRight) objectType[numObjects-numMonsters+i]=GoAwayImage1;
       }
       else if ((y==py)&&(x>px)) {
         if (direction==GoUp) objectType[numObjects-numMonsters+i]=GoRightImage1;
         if (direction==GoDown) objectType[numObjects-numMonsters+i]=GoLeftImage1;
         if (direction==GoLeft) objectType[numObjects-numMonsters+i]=GoAwayImage1;
         if (direction==GoRight) objectType[numObjects-numMonsters+i]=GoHomeImage1;
       }
       else if ((x==py)&&(y>py)) {
         if (direction==GoUp) objectType[numObjects-numMonsters+i]=GoAwayImage1;
         if (direction==GoDown) objectType[numObjects-numMonsters+i]=GoHomeImage1;
         if (direction==GoLeft) objectType[numObjects-numMonsters+i]=GoLeftImage1;
         if (direction==GoRight) objectType[numObjects-numMonsters+i]=GoRightImage1;
       }
       else if ((x==px)&&(y<py)) {
         if (direction==GoUp) objectType[numObjects-numMonsters+i]=GoHomeImage1;
         if (direction==GoDown) objectType[numObjects-numMonsters+i]=GoAwayImage1;
         if (direction==GoLeft) objectType[numObjects-numMonsters+i]=GoRightImage1;
         if (direction==GoRight) objectType[numObjects-numMonsters+i]=GoLeftImage1;
       }
       else objectType[numObjects-numMonsters+i]=1;*/
    }
  }
  void monstersUpdate(int time) {
    for (int i=0;i<numMonsters;i++) {
      objectZpos[numObjects-numMonsters+i] = monsters[i].updateY(time);
      objectXpos[numObjects-numMonsters+i] = monsters[i].updateX(time);
    }
  }
  void checkMonsters(int x,int y) {
    for (int i=0;i<numMonsters;i++) {
      if ((x==monsters[i].x)&&(y==monsters[i].y)) {
        if (eating) {
          for (int j=i+1;j<numMonsters;j++)
            monsters[j-1] = monsters[j];
          numMonsters--;
          points+=4000;
          drawPoints();
          if (useSound) eatMonsterSound.play();
          newObjects();
        }
        else {
          gameOver = true;
          points=points*-1-1000;
          if (useSound) deadSound.play();
        }
      }
    }
  }
  void drawPoints() {
    myGraphics.setColor(Color.white);
    myGraphics.fillRect(0,appletHeight,appletWidth,20);
    myGraphics.setColor(Color.blue);
    this.myGraphics.drawString("Points:"+String.valueOf(points),5,appletHeight+15);
    if (eating) {
      this.myGraphics.drawString("Eating monsters,time left:"+String.valueOf(10-eatSecs),100,appletHeight+15);
    }
  }
}


