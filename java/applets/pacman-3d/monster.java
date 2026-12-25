class monster {
  final static byte GoUp= 0;
  final static byte GoDown= 1;
  final static byte GoLeft= 2;
  final static byte GoRight= 3;
  final static int  Path = -1;
  int x,y;
  byte direction=1;
  long pX,pY;
  long newX,newY;
  monster(int x,int y,int [] map) {
    this.x = x;
    this.y = y;
    pX = newX = x*65536;
    pY = newY = y*65536;
    findNextMove(map);
  }

  long updateX(int perK) {
    return ((long)(pX+((newX-pX)*perK)/1000));
  }
  long updateY(int perK) {
    return ((long)(pY+((newY-pY)*perK)/1000));
  }
  void move(int[] map,long nPx,long nPy) {
    move(map,direction);
    pX = newX;
    pY = newY;
    newX = (x*65536+32768);
    newY = (y*65536+32768);
//    System.out.print(x);
//    System.out.print(",");
//    System.out.println(y);
    findNextMove(map);
  }
  void findNextMove(int[] map) {
    byte newDirection;
    boolean[] canMove = new boolean[4];
    byte a=0;
    for (byte i=0;i<4;i++)
      if (checkMove(map,i)==i) {
        canMove[i] = true;
        a++;
      }
      else canMove[i]=false;
    do {
      newDirection = (byte)(Math.random()*4);
      if ((a>1)&&(newDirection==notWhere(direction))) newDirection = direction;
    } while ((canMove[newDirection]==false));
    direction = newDirection;
  }
  void move(int[] map,byte where) {
//    System.out.println(where);
    switch (where) {
      case GoUp   :  y--;                 break;
      case GoDown :  y++;                 break;
      case GoLeft :  x++;                 break;
      case GoRight : x--;                 break;
    }
  }
  byte checkMove(int[] map,byte where) {
//    System.out.println(where);
    boolean good=false;
    switch (where) {
      case GoUp   : if (map[((y-1)<<8)+x]==Path) good = true;
                    break;
      case GoDown : if (map[((y+1)<<8)+x]==Path) good = true;
                     break;
      case GoLeft : if (map[(y<<8)+x+1]==Path)   good = true;
                     break;
      case GoRight : if (map[(y<<8)+x-1]==Path)  good = true;
                     break;
    }
    if (good) return where;else return (-1);
  }
  long oldDistance(int X,int Y) {
    return ((x-X)*(x-X)+(y-Y)*(y-Y));
  }
  long newDistance(int X,int Y) {
    switch (direction) {
      case GoUp   : return ((y-1-Y)*(y-1-Y)+(x-X)*(x-X));
      case GoDown : return ((y+1-Y)*(y+1-Y)+(x-X)*(x-X));
      case GoLeft : return ((y-Y)*(y-Y)+(x-X+1)*(x-X+1));
      case GoRight: return ((y-Y)*(y-Y)+(x-X-1)*(x-X-1));
    }
    return ((x-X)*(x-X)+(y-Y)*(y-Y));
  }

  byte notWhere(byte where) {
    if ((where==GoUp)||(where==GoLeft)) return ((byte)(where+1));
    else return ((byte)(where-1));
  }
}

