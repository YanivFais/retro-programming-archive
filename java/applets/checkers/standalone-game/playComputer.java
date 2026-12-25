
public class playComputer {
    final byte ThinkAhead = 3;
    final static int White = -1;
    final static int Red = 1;
    final byte RedQueen = 10;
    final byte WhiteQueen = -10;

    TComputerBoard CBoard = new TComputerBoard();
    Table T1=new Table();
    TWhere PEat,PEatHead = new TWhere(),pW;
    TMove M = new TMove();
    int Y,X,cm=0;

    Table T;
    int CTurn,Turn,WhoBegins;

    playComputer() {
    }

    void  multEat() {
      int Xi,Yi,i,j,rvl=0;
      byte Bonus=0;
      TWhere ppW,mW;
      ppW = pW;
      for ( Yi = 0;Yi<8;Yi++)
        for ( Xi = 0;Xi<8;Xi++)
        {
          pW.X = Xi; //M.Where.X = X1;
          pW.Y = Yi; //M.Where.Y = Y1;
          i = T.checkMove(M,PEatHead,Bonus);
          if (i>=0)
          {
            T1.copy(T);  //copy
            T1.move(Y,X,Yi,Xi);
            PEat = PEatHead;
            j = i;
            while (j>0)
            {
              T1.kill(PEat.Y,PEat.X);
              PEat = PEat.Next;
              --(j);
            }
            PEat = PEatHead;
            if ((CTurn-Turn)<ThinkAhead)   {
              playComputer CPU = new playComputer();
              rvl=CPU.Think(T1,CTurn+1,Turn,WhoBegins);
            }
  //        if cm>0   rvl=rvl*5 else rvl=rvl*5;
            if ((CBoard.Data[Y][X].Score<(i*2-rvl+Bonus))
            &&((cm==0)||((cm>0)&&(i>0))))
            {
              if (M.Count>0)
              {
                mW = CBoard.Data[Y][X].Where;
                while (mW.Next!=null)  mW = mW.Next;
                if (M.Count>1)
                {
                  mW.Next = new TWhere();
                  mW = mW.Next;
                  mW.Next = null;
                }
                mW.Y = Yi;
                mW.X = Xi;
                CBoard.Data[Y][X].Score   = i*2-rvl+Bonus ;
                if (i>0)   CBoard.Data[Y][X].Eat = true; else CBoard.Data[Y][X].Eat = false;
              }
            }
            if (i>0)
            {
              if (pW.Next==null) pW.Next = new TWhere();
              pW = pW.Next;
              pW.Next = null;
              ++(M.Count);
              multEat();
              pW = ppW;
//              Dispose(pW^.Next);
              pW.Next = null;
              --(M.Count);
            }
          }
        }
    }

  int Think(Table Tg,int CTurnG,int TurnG,int WhoBeginsG ) {
    int Xi,Yi;
    int Who=White,rvl,i;
    byte Bonus=0;
    T = Tg;
    CTurn = CTurnG;
    Turn = TurnG;
    WhoBegins = WhoBeginsG;
    rvl=0;
    if (((CTurn%2==0)&&(WhoBegins==Red))||((CTurn%2==1)&&(WhoBegins==White))) Who = White;
    if (((CTurn%2==1)&&(WhoBegins==Red))||((CTurn%2==0)&&(WhoBegins==White))) Who = Red;
    try {
    for (Y=0;Y<8;Y++)
      for (X=0;X<8;X++)
      {
        CBoard.Data[Y][X] = new TComputerArrayBoard();
        CBoard.Data[Y][X].Eat   = false;
        CBoard.Data[Y][X].Score = -Integer.MAX_VALUE;
        CBoard.Data[Y][X].Where.X = 0;
        CBoard.Data[Y][X].Where.Y = 0;
        CBoard.Data[Y][X].Where.Next = null;
      }
    } catch (ArrayIndexOutOfBoundsException a) { System.out.println("at cboard");};
    M.WhereHead = new TWhere();
    M.WhereHead.Next = new TWhere();
    M.Where=M.WhereHead;
    M.Where.Next.Next = null;
    pW = M.Where;
    cm = T.checkMust(Who);
    if (cm!=-1)
    {
      try {
      for (Y = 0;Y<8;Y++)
        for ( X = 0;X<8;X++)
        {
          M.Who = T.get(Y,X);
          M.X = X;
          M.Y = Y;
          M.Count = 1;
          if (Who*T.get(Y,X)>0)   //(*it's who's tool*)
          {
            T1.copy(T);
            multEat();
//            Dispose(T1);
          }
        }
      } catch (ArrayIndexOutOfBoundsException a) {System.out.println("lc mult eat");};
  //    (*Choosing the move*)
      i = -10000;
      try {
      for ( Yi = 0;Yi<8;Yi++)
        for ( Xi = 0;Xi<8;Xi++)
          if ( (CBoard.Data[Yi][Xi].Score > i)   //should add random at next line
          ||( (CBoard.Data[Yi][Xi].Score == i)&& ( ((cm>0) &&(CBoard.Data[Yi][Xi].Eat==true))||(cm==0))))
          {
//            System.out.println("choose-"+Yi+","+Xi+"="+CBoard.Data[Yi][Xi].Score);
            i = CBoard.Data[Yi][Xi].Score;
            X = Xi;
            Y = Yi;
            rvl = i;
          }
    } catch (ArrayIndexOutOfBoundsException a) {System.out.println("at choose");};
//       (*making the move*)
      try {
      pW = CBoard.Data[Y][X].Where;
    } catch (ArrayIndexOutOfBoundsException a) {System.out.println("at pW");};

      M.Count = 0;
      while (pW!=null)
      {
        M.Where.X = pW.X;
        M.Where.Y = pW.Y;
        Yi = pW.Y;
        Xi = pW.X;
        pW = pW.Next;
        ++(M.Count);
        if (pW!=null)
        {
          M.Where.Next = new TWhere();
          M.Where = M.Where.Next;
          M.Where.Next = null;
        }
      }
      M.Where = M.WhereHead;
      M.Who = T.get(Y,X);
      M.X = X;
      M.Y = Y;
      i = T.checkMove(M,PEatHead,Bonus);
      if (CTurn==Turn)    //(*this is for ( real*)
      {

      }
    }
//    Dispose(PEatHead);
//    if M.WhereHead^.Next<>Nil   Dispose(M.WhereHead^.Next);
//    Dispose(M.WhereHead);
    // need to release m.where && eat - - not now !!! ;)
    return  rvl;
  }

  TMove getMove() { return M; };
  TWhere getEat() { return PEatHead; };

}