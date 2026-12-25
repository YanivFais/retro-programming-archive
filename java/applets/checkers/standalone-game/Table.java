
public class Table {
  final static int White = -1;
  final static int Red = 1;
  final byte RedQueen = 10;
  final byte WhiteQueen = -10;
  final byte No = 0;
  int table[][] = new int[8][8];

  Table() {
    initTable();
  }
  void initTable() {
    for (int y=0;y<3;y++)
      for (int x=0;x<8;x++) {
        if ((y+x)%2==0)
          table[y][x]=Red;
        else table[y][x]=No;
      }
    for (int y=3;y<5;y++)
      for (int x=0;x<8;x++)
          table[y][x]=No;
    for (int y=5;y<8;y++)
      for (int x=0;x<8;x++)  {
        if ((y+x)%2==0)
          table[y][x]=White;
        else table[y][x]=No;
      }
  }
  int checkMove(TMove M,Table T,TWhere PEat,byte  Bonus) {
    Table T1 = new Table();
    T1.copy(this);
    this.copy(T);
    int rvl = checkMove(M,PEat,Bonus);
    this.copy(T1);
    return rvl;
  }
  int checkMove(TMove Move) {
    TWhere PEat;
    byte B=0;
    PEat = new TWhere();
    int rvl = checkMove(Move,PEat,B);
//dispose(PEat);
    return rvl;
  }
  int checkMove(TMove Move,TWhere PEatHead,byte  Bonus) {

    int mX,mY,X,Y,ym,xm,i,Rvl;
    TWhere PW,PEat;
    Table T1=new Table();
    Rvl = -1;
    Bonus = 0;
    PEat = PEatHead;
    X = Move.WhereHead.X; Y = Move.WhereHead.Y;
    mX = Move.X; mY = Move.Y;
    ym = (Y+mY) / 2; xm = (X+mX) / 2;
    if (Move.Who > 0)   //(*RED*)
    {
      if (((Y==mY+1)||((Math.abs(Y-mY)==1))&&(Move.Who==RedQueen))  //(*Move 1 fwd*)
         &&((X==mX-1)||(X==mX+1))
         &&(table[Y][X]==No)&&(Move.Count==1))
        Rvl = 0;
      if ((Y==mY+2)||((Math.abs(Y-mY)==2)&&(Move.Who==RedQueen)))
      {
        T1.copy(this);
        i = Move.Count;
        PW = Move.WhereHead;
        Rvl = i;
        while (i>0)
        {
          if (((Math.abs(Y-mY)==2)&&(Math.abs(X-mX)==2)&&(T1.get(ym,xm)<0))&&(T1.get(Y,X)==No))
          {
            if (table[ym][xm]==WhiteQueen)   (Bonus+=RedQueen);
            --(i);
            PW = PW.Next;
            PEat.X = xm; PEat.Y = ym;
            PEat.Next = new TWhere();
            PEat = PEat.Next; PEat.Next = null;
            T1.kill(ym,xm);
            T1.move(mY,mX,Y,X);
            mX = X;  mY = Y;//(* moving from where we've been..*)
            if (PW!=null)
            {
              X = PW.X;  Y = PW.Y; //(*to where we need*)
            }
            ym = (Y+mY) / 2; xm = (X+mX) / 2;//(*&& eating in the middle*)
          }
          else {
            Rvl = -1;
            i = 0;
          }
        }
  //      Dispose(T1);
        return  Rvl;
      }
    }
    else //(*if Move.Who < 0    WHITE*)
    {
      if (((Y==mY-1)||((Math.abs(Y-mY)==1))&&(Move.Who==WhiteQueen))  //(*Move 1 fwd*)
        &&((X==mX-1)||(X==mX+1))&&(Move.Count==1)
        &&(table[Y][X]==No))
        Rvl = 0;
      if ((Y==mY-2)||((Math.abs(Y-mY)==2)&&(Move.Who==WhiteQueen)))
      {
        T1.copy(this);
        i = Move.Count;
        PW = Move.WhereHead;
        Rvl = i;
        while (i>0)
        {
          if (((Math.abs(Y-mY)==2)&&(Math.abs(X-mX)==2)&&(T1.get(ym,xm)>0))&&(T1.get(Y,X)==No))
          {
            if (table[ym][xm]==RedQueen)   (Bonus+=RedQueen);
            --(i);
            PW = PW.Next;
            PEat.X = xm; PEat.Y = ym;
            PEat.Next = new TWhere();
            PEat = PEat.Next; PEat.Next = null;
            T1.kill(ym,xm);
            T1.move(mY,mX,Y,X);
            mX = X;  mY = Y;//(* moving from where we've been..*)
            if (PW!=null)
            {
              X = PW.X;  Y = PW.Y; //(*to where we need*)
            }
            ym = (Y+mY) / 2; xm = (X+mX) / 2;//(*&& eating in the middle*)
          } else {
            Rvl = -1;
            i = 0;
          }
        }
  //      Dispose(T1);
        return  Rvl;
      }
    }
    return Rvl;
  }
  boolean checkWin(int Who) {
    byte x,y,i;
    i = 0;
    for (y=0;y<8;y++)
      for (x=0;x<8;x++)
        if (Who>0)
        {
          if (table[y][x]<0)   ++(i);
        }
        else if (table[y][x]>0)   ++(i);
    if ((i==0)||(checkMust(Who)==-1))   return true;else return false;
  }
  int checkMust(int Who) {
    if (Who==0) return -1;
    byte x,y,x1,y1;
    TMove M=new TMove();
    TWhere P = new TWhere();
    int Rvl,a,i;
    byte Bonus=0;
    M.Where = new TWhere();
    M.WhereHead = M.Where;
    M.Where.Next=null;
    Rvl = 0;
    a = 0;
    for (y = 0;y<8;y++)
      for (x = 0;x<8;x++)
        if (table[y][x]*Who>0)
          for (y1= 0;y1<8;y1++)
            for ( x1= 0;x1<8;x1++)
            {
              M.X = x;
              M.Y = y;
              M.Who = table[y][x];
              M.Count = 1;
              M.Where.X = x1;
              M.Where.Y = y1;
              i = checkMove(M,P,Bonus);
              if (i>0)   ++(Rvl);
              if (i>=0)   ++(a);
            }
//    Dispose(P);
//    Dispose(M.WhereHead);
    if (a==0)   Rvl= -1;
    return Rvl;
  }
  int get(int y,int x) { return table[y][x]; };
  void setQueen(int y,int x) { table[y][x]*=Math.abs(RedQueen); };
  void move(int y,int x,int y1,int x1) { table[y1][x1]=table[y][x]; table[y][x] = 0; };
  void kill(int y,int x) { table[y][x]=0; };

  void copy(Table T) {
    for (int y=0;y<8;y++)
      for (int x=0;x<8;x++) {
        table[y][x] = T.get(y,x);
      }
  }
}
