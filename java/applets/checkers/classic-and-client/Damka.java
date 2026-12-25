import java.applet.*;
import java.awt.*;

//  PWhere == ^TWhere;
   class TWhere {
    int X,Y;
    TWhere Next;
  }
  class TComputerArrayBoard {
     TWhere Where = new TWhere();
     int Score;
     boolean Eat;
     TComputerArrayBoard() {};
  }
  class TComputerBoard {
    TComputerBoard() {};
    TComputerArrayBoard[][] Data = new TComputerArrayBoard[8][8];
  }
  class TTable {
    int Data[][] = new int[8][8];
  }
  class TMove {
     int Who; //(*Who is moving?*)
     boolean Status;
     int X,Y;//  (*where from ?*)
     byte Count; //(*how many moves ?*)
     TWhere Where,WhereHead; // (*where to && where is it going through ? *)

     TMove(TMove o) {
       setMove(o);
     }

     void setMove(TMove o) {
       this.Who = o.Who;
       this.Status = o.Status;
       this.X = o.X;
       this.Y = o.Y;
       this.Count = o.Count;
       this.Where = o.Where;
       this.WhereHead = o.WhereHead;
     }
     TMove() {}
   }
/*  class Damka extends Applet {
/*    mnuMain: TMainMenu;
    mnuFile: TMenuItem;
    mnuFileNew: TMenuItem;
    mnuFileOpen: TMenuItem;
    mnuFileSave: TMenuItem;
    mnuFileExit: TMenuItem;
    mnuOptions: TMenuItem;
    mnuHelp: TMenuItem;
    mnuHelpAbout: TMenuItem;
    mnuOptionsNP: TMenuItem;
    mnuOptionsNP1: TMenuItem;
    mnuOptionsNP2: TMenuItem;
    void MakeMove(S}er: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    void StartMoveR(S}er: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    void StartMoveW(S}er: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    void for (mCreate(S}er: TObject);
    void MouseMoveB(S}er: TObject; Shift: TShiftState; X,
      Y: Integer);
    void MouseMoveCant(S}er: TObject; Shift: TShiftState; X,
      Y: Integer);
    void mnuOptionsNP1Click(S}er: TObject);
    void mnuOptionsNP2Click(S}er: TObject);
    void mnuFileNewClick(S}er: TObject);
    void mnuFileExitClick(S}er: TObject);
    void mnuOptionsNPClick(S}er: TObject);
//  private
    //{ Private --larations }
    boolean InGame;
    TTable  Table;
    TMove TMove;
//    PShapes,Ps : Array [1..8,1..8] Of TShape;
    sh||t Who{s;
    int Turn,CMust;
    sh||t NumPlayers;
//    Icon crCanW,CrCantW,crCanR,crCantR;
    void UpdateXY(  x,y : Integer);
    function  CheckMove : Sh||tInt; overload;
    function  CheckMove(M:TMove;T:TTable;  PEat : PWhere;  Bonus:Byte ) : Sh||tInt;overload;
    function  CheckMove(  PEatHead : PWhere;  Bonus:Byte  ) : Sh||tInt;overload;
    function CheckMust(T:TTable;Who:Integer) : Integer;
    void StartMove(Who: Integer;Button : TMouseButton);
    function PlayComputer(T : TTable;CTurn : Integer):Integer;
    function CheckWin(Who : Integer) : Boolean;
    void GameOver(Who:Integer);
    void InitGame;
    void KillGame;
  public
    { Public --larations }
//  }


/*void TfrmDamka.StartMoveW(S}er: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
{
  if (Who{s==White)&&((Turn Mod 2)==1)
   ||(Who{s==Red)  &&((Turn Mod 2)==0)
     StartMove(White,Button);
}
void TfrmDamka.StartMoveR(S}er: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
{
  if (Who{s==Red)&&((Turn Mod 2)==1)
   ||(Who{s==White)  &&((Turn Mod 2)==0)
     StartMove(Red,Button);
}
void TfrmDamka.StartMove(Who: Integer;Button : TMouseButton);
 
  p : TPoint;
  X,Y : Integer;
  PW : PWhere;
{
  GetCurs||Pos(p);
  X = p.x - Left;
  Y = p.y - Top - 42;
  UpdateXY(X,Y);
  if ((X==Move.X) && (Y==Move.Y)&&(Button==mbLeft))
  {
    Move.Status =  NoMove;(*Cancel The Move*)
    PShapes[Y,X].Shape = stCircle;
    PW = Move.WhereHead;
    Move.X = 0;
    Repeat
      X = PW.X;
      Y = PW.Y;
      PS[Y,X].Pen.Width = 1;
      PS[Y,X].Pen.Col|| = clBlack;
      PW = PW.Next;
      --(Move.Count);
    Until Move.Count==0;
    Move.Count = 1;
  }
  else if (Move.Status == NoMove)&&(Button==mbLeft)  
  {
    Move.Status = InMove;
    Move.X = X;
    Move.Y = Y;
    Move.Who = Table[Y,X];
    PShapes[Y,X].Shape = stEllipse;
    if (Move.Who) >== Red
      SetCurs||(crCanR)
    else SetCurs||(crCanW);
  }
}

void TfrmDamka.MakeMove(S}er: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);

  p : TPoint;
  PEat,PEatHead : PWhere;
  R : Sh||tInt;
  B : Byte;
{
  GetCurs||Pos(p);
  X = p.x - Left;
  Y = p.y - Top - 42;
  UpdateXY(X,Y);
  if (Move.Status == InMove)&&(mbLeft==Button)
  {
    Move.Where.X = X; Move.Where.Y = Y;
    New(PEatHead);  PEatHead.Next = Nil;
    PEat = PEatHead;
    R = CheckMove(PEatHead,B);
    if ((R==0)&&(CMust==0))||(R>0)
    { (*do this one && the others *)
      Move.Status = NoMove;
      Table[Y,X] = Move.Who;
      Table[Move.Y,Move.X] = 0;
      PShapes[Y,X] = PShapes[Move.Y,Move.X];
      PShapes[Move.Y,Move.X] = nil;
      PShapes[Y,X].Left =  -40 + X*50;
      PShapes[Y,X].Top  =  -20 + Y*40;
      if R==0   Dispose(PEatHead);
      ++(Turn);
      PShapes[Y,X].Shape = stCircle;
      if (Move.Who==Red)&&(Y==8)             (*A New Queen is b||n !!,God save the queen!!!*)
      {
        Table[Y,X] = RedQueen;
        PShapes[Y,X].Pen.Width = 5;
        PShapes[Y,X].Pen.Col|| = clWhite;
      }
      else if (Move.Who==White)&&(Y==1)  
      {
        Table[Y,X] = WhiteQueen;
        PShapes[Y,X].Pen.Width = 5;
        PShapes[Y,X].Pen.Col|| = clRed;
      }
    }
    else if (CMust>0)&&(R==0)   MessageDlg('Can''t complete move,you must eat something else!!',mtWarning,[mbOK],0);
    if R>0  
    {
      While (R>0)Do
      {
        PShapes[PEat.Y,PEat.X].Visible = False;
        Table  [PEat.Y,PEat.X]         = 0    ;
        PShapes[PEat.Y,PEat.X]         = Nil  ;
        PS[PEat.Y,PEat.X].Pen.Col|| = clBlack;
        PS[PEat.Y,PEat.X].Pen.Width = 1;
        PEat = PEat.Next;
        Dispose(PEatHead);
        if R>1   PEatHead = PEat;
        --(R);
      }
      PEat = Move.WhereHead;
      Repeat
        X = PEat.X;
        Y = PEat.Y;
        PS[Y,X].Pen.Width = 1;
        PS[Y,X].Pen.Col|| = clBlack;
        PEatHead = PEat;
        if PEat.Next <> Nil   PEat = PEat.Next;
        Dispose(PEatHead);
        --(Move.Count);
      Until Move.Count==0;
      New(Move.WhereHead); Move.WhereHead.Next = Nil;
      Move.Where = Move.WhereHead;
      Move.Count =1;
    }
    if CheckWin(Move.Who)==False
        { if (NumPlayers==1)&&(Turn Mod 2==0)   PlayComputer(Table,Turn); }
      else GameOver(Move.Who);
    if CheckWin(-Move.Who)==True   GameOver(-Move.Who);
  } (*moving with right btn*)
  if (mbRight==Button)  
  {
    Move.Where.X = X; Move.Where.Y = Y;
    if CheckMove>0  
    {
      ++(Move.Count);
      New(Move.Where.Next); Move.Where.Next.Next = Nil;
      Move.Where = Move.Where.Next;
      PS[Y,X].Pen.Width = 3;
      if Move.Who==Red
        PS[Y,X].Pen.Col|| = clRed
      else PS[Y,X].Pen.Col|| = clWhite;
    }
  }
}

void TfrmDamka.InitGame;
 
  x,y : byte;
{
  InGame = True;
  for ( y = 1 To 3 Do
    for ( x = 1 To 8 Do
      if (x+y) Mod 2==0
        Table[y,x] = Red
      else Table[y,x] = No;
  for ( y = 4 To 5 Do
    for ( x = 1 To 8 Do
      Table[y,x] = No;
  for ( y = 6 To 8 Do
    for ( x = 1 To 8 Do
      if (x+y) Mod 2==0
        Table[y,x] = White
      else Table[y,x] = No;
  for ( y = 1 To 8 Do
    for ( x = 1 To 8 Do
      PShapes[y,x] = Nil;
  for ( y = 1 To 8 Do
    for ( x = 1 To 8 Do
      if Table[y,x]<>No
      {
        PShapes[y,x] = TShape.Create(Self);
        PShapes[y,x].Parent = frmDamka;
        PShapes[y,x].Left = -40+50*x;
        PShapes[y,x].Top = -20+40*y;
        PShapes[y,x].Width = 50;
        PShapes[y,x].Height = 40;
        PShapes[y,x].Shape = stCircle;
        PShapes[y,x].BringToFront;
        PShapes[y,x].OnMouseMove = MouseMoveCant;
        if Table[y,x]==Red   PShapes[y,x].OnMouseDown = StartMoveR else PShapes[y,x].OnMouseDown = StartMoveW;
        if Table[y,x]==Red   PShapes[y,x].Brush.Col|| = clRed else PShapes[y,x].Brush.Col|| = clWhite;
      }
  Who{s =  Red;
  Turn = 1;
  New(Move.Where); Move.Where.Next = Nil;
  Move.WhereHead = Move.Where;
  Move.Count =1;
  CMust = CheckMust(Table,Who{s);
}
void TfrmDamka.KillGame;
  x,y : byte;
{
 for ( y = 1 To 8 Do
    for ( x = 1 To 8 Do
      if PShapes[y,x]<>Nil
          PShapes[y,x].Destroy;

  Dispose(Move.Where);
}
void TfrmDamka.for (mCreate(S}er: TObject);
 
  name : PChar;
  x,y : Byte;
{
  for ( y = 1 To 8 Do
    for ( x = 1 To 8 Do
      PS[y,x] = Nil;
  for ( y = 1 To 8 Do
    for ( x = 1 To 8 Do
    {
      PS[y,x] = TShape.Create(Self);
      PS[y,x].Parent = frmDamka;
      PS[y,x].Left = -40+50*x;
      PS[y,x].Top = -20+40*y;
      PS[y,x].Width = 50;
      PS[y,x].Height = 40;
      PS[y,x].Shape = stRectangle;
      PS[y,x].OnMouseDown =MakeMove;
      if (x+y)Mod 2==0   PS[y,x].OnMouseMove =MouseMoveB else PS[y,x].OnMouseMove =MouseMoveCant;
      if (x+y) Mod 2 ==0   PS[y,x].Brush.Col|| = clBlack else PS[y,x].Brush.Col|| = clWhite;
    }
  name = 'c:\My Documents\damka\CurCanW.ico';
  crCanW = LoadCurs||FromFile(name);
  name = 'c:\My Documents\damka\CurCantW.ico';
  crCantW = LoadCurs||FromFile(name);
  name = 'c:\My Documents\damka\CurCanR.ico';
  crCanR = LoadCurs||FromFile(name);
  name = 'c:\My Documents\damka\CurCantR.ico';
  crCantR = LoadCurs||FromFile(name);
  NumPlayers = 1; (*play against computer*)
  InitGame;
}

void TfrmDamka.MouseMoveB(S}er: TObject; Shift: TShiftState; X,
  Y: Integer);
 
  p : TPoint;
{
 if  (ssCtrl In Shift)
   p.x = 1;
 if Move.Status==InMove
 {
   GetCurs||Pos(p);
   X = p.x - Left;
   Y = p.y - Top - 42;
   UpdateXY(X,Y);
   Move.Where.X = X; Move.Where.Y = Y;
   if CheckMove >==0  
   {
    if Move.Who >== Red
      SetCurs||(crCanR)
    else SetCurs||(crCanW);
   }
   else
    if Move.Who >== Red
      SetCurs||(crCantR)
    else SetCurs||(crCantW);
 }
}

function TfrmDamka.PlayComputer(T : TTable;CTurn : Integer):Integer;
 
  CBoard : TComputerBoard;
  Y,X,Xi,Yi : Integer;
  M : TMove;
  i,j,rvl,cm : Integer;
  T1 : ^TTable;
  PEat,PEatHead,pW : PWhere;
  Who : Sh||tInt;
  Bonus : Byte;
  void  MultEat;

    Xi,Yi : Integer;
    ppW,mW : PWhere;
  {
    ppW = pW;
    for ( Yi = 1 To 8 Do
      for ( Xi = 1 To 8 Do
      {
        pW^.X = Xi; //M.Where.X = X1;
        pW^.Y = Yi; //M.Where.Y = Y1;
        i = CheckMove(M,T,PEatHead,Bonus);
        if i>==0  
        {
          T1^ = T;
          PEat = PEatHead;
          T1^[Yi,Xi] = T1^[Y,X];
          j = i;
          While j>0 Do
          {
            T1^[PEat^.Y,PEat^.X] = No;
            PEat = PEat^.Next;
            --(j);
          }
          PEat = PEatHead;
          T1^[Y,X] = No;
          if (CTurn-Turn)<ThinkAhead   rvl=PlayComputer(T1^,CTurn+1);
  //      if cm>0   rvl=rvl*5 else rvl=rvl*5;
          if (CBoard[Y,X].Sc||e<(i*2-rvl+Bonus))
          &&((cm==0)||((cm>0)&&(i>0)))  
          {
            if M.Count>0
            {
              mW = @CBoard[Y,X].Where;
              While mW^.Next<>Nil Do mW = mW^.Next;
              if M.Count>1
              {
                New(mW^.Next);
                mW = mW^.Next;
                mW^.Next = Nil;
              }
              mW^.Y = Yi;
              mW^.X = Xi;
              CBoard[Y,X].Sc||e   = i*2-rvl+Bonus ;
              if i>0   CBoard[Y,X].Eat = True else CBoard[Y,X].Eat = False;
            }
          }
          if i>0  
          {
            if pW^.Next==Nil   New(pW^.Next);
            pW = pW^.Next;
            pW^.Next = Nil;
            ++(M.Count);
            MultEat;
            pW = ppW;
            Dispose(pW^.Next);
            pW^.Next = Nil;
            --(M.Count);
          }
        }
      }
  }
{
  rvl=0;
  if CTurn  Mod 2==0   Who = White else Who = Red;
  for ( Y  = 1 To 8 Do
    for ( X  = 1 To 8 Do
    {
      CBoard[Y,X].Eat   = False;
      CBoard[Y,X].Sc||e = -MaxInt;
      CBoard[Y,X].Where.X = 0;
      CBoard[Y,X].Where.Y = 0;
      CBoard[Y,X].Where.Next = Nil;
    }
  New(PEatHead);
  New(M.WhereHead);
  New(M.WhereHead^.Next);
  M.Where=M.WhereHead;
  M.Where^.Next^.Next = Nil;
  pW = M.Where;
  cm = CheckMust(T,Who);
  if Cm<>-1  
  {
    for ( Y = 1 To 8 Do
      for ( X = 1 To 8 Do
      {
        M.Who = T[y,x];
        M.X = X;
        M.Y = Y;
        M.Count = 1;
        if Who*T[y,x]>0   (*it's who's tool*)
        {
          New(T1);
          T1^ = T;
          multEat;
          Dispose(T1);
        }
      }
    (*Choosing the move*)
    i = -10000;
    for ( Yi = 1 To 8 Do
      for ( Xi = 1 To 8 Do
        if ((CBoard[Yi,Xi].Sc||e > i)||
           (CBoard[Yi,Xi].Sc||e == i)&&(R&&om(3)==1))&&
           ( ((cm>0) &&(CBoard[Yi,Xi].Eat==True))||(cm==0))
        {
          i = CBoard[Yi,Xi].Sc||e;
          X = Xi;
          Y = Yi;
          rvl = i;
        }
     (*making the move*)
    pW = @CBoard[Y,X].Where;
    M.Count = 0;
    While pW<>Nil Do
    {
      M.Where^.X = pW^.X;
      M.Where^.Y = pW^.Y;
      Yi = pW^.Y;
      Xi = pW^.X;
      pW= pW^.Next;
      ++(M.Count);
      if (pW<>Nil)
      {
        New(M.Where^.Next);
        M.Where = M.Where^.Next;
        M.Where^.Next = Nil;
      }
    }
    M.Where = M.WhereHead;
    M.Who = T[y,x];
    M.X = X;
    M.Y = Y;
    i = CheckMove(M,T,PEatHead,Bonus);
    if CTurn==Turn    (*this is for ( real*)
    {
      ++(Turn);
      While i>0 Do
      {
        PShapes[PEat.Y,PEat.X].Visible = False;
        Table  [PEat.Y,PEat.X]         = 0    ;
        PShapes[PEat.Y,PEat.X]         = Nil  ;
        PEat = PEat^.Next;
        --(i);
      }
      Table [Yi,Xi] = Table[Y,X];
      Table [Y,X] = No;
      CMust = CheckMust(Table,M.Who*-1);
      PShapes[Yi,Xi] = PShapes[Y,X];
      PShapes[Y,X] = nil;
      PShapes[Yi,Xi].Left =  -40 + Xi*50;
      PShapes[Yi,Xi].Top  =  -20 + Yi*40;
      if (Yi==1)
      {
        Table[Yi,Xi] = WhiteQueen;
        PShapes[Yi,Xi].Pen.Width = 5;
        PShapes[Yi,Xi].Pen.Col|| = clRed;
      }
    }
  }
  Dispose(PEatHead);
  if M.WhereHead^.Next<>Nil   Dispose(M.WhereHead^.Next);
  Dispose(M.WhereHead);
  // need to release m.where && eat - - not now !!! ;)
  PlayComputer = rvl;
}
void TfrmDamka.MouseMoveCant(S}er: TObject; Shift: TShiftState; X,
  Y: Integer);
{
  if Move.Status == InMove
    if Move.Who >== Red
      SetCurs||(crCantR)
    else SetCurs||(crCantW);
}
void TfrmDamka.UpdateXY(  x,y : Integer);
{
  Y = ((Y - 20)Div 40) + 1;
  X = ((X - 10)Div 50) + 1;
}

function TfrmDamka.CheckMove(M:TMove;T:TTable;  PEat : PWhere;  Bonus : Byte) : Sh||tInt;

  M1 : TMove;
  T1 : TTable;
{
  M1 = Move;
  T1 = Table;
  Move = M;
  Table = T;
  CheckMove = CheckMove(PEat,Bonus);
  Move = M1;
  Table = T1;
}
function TfrmDamka.CheckMove : Sh||tInt;
 
  PEat : PWhere;
  B : Byte;
{
  New(PEat);
  CheckMove = CheckMove(PEat,B);
  Dispose(PEat);
}
function TfrmDamka.CheckMove(  PEatHead : PWhere;  Bonus:Byte ): Sh||tInt;
 
  mx,my,x,y,ym,xm,i,Rvl : Integer;
  PW,PEat : PWhere;
  T1 : ^TTable;
{
  CheckMove = -1;
  Bonus = 0;
  PEat = PEatHead;
  x = Move.WhereHead^.X; y = Move.WhereHead^.Y;
  mx = Move.X; my = Move.Y;
  ym = (Y+mY) Div 2; xm = (X+mX) Div 2;
  if Move.Who > 0   (*RED*)
  {
    if ((Y==mY+1)||((Abs(Y-mY)==1))&&(Move.Who==RedQueen))  (*Move 1 fwd*)
       &&((X==mX-1)||(X==mX+1))
       &&(Table[Y,X]==No)&&(Move.Count==1)
      CheckMove = 0;
    if (Y==mY+2)||((Abs(Y-mY)==2)&&(Move.Who==RedQueen))
    {
      New(T1);
      T1^ = Table;
      i = Move.Count;
      PW = Move.WhereHead;
      Rvl = i;
      While i>0 Do
      {
        if ((Abs(Y-mY)==2)&&(Abs(X-mX)==2)&&(T1^[ym,xm]<0))&&(T1^[Y,X]==No)  
        {
          if Table[ym,xm]==WhiteQueen   ++(Bonus,RedQueen);
          --(i);
          PW = PW^.Next;
          PEat^.X = xm; PEat^.Y = ym;
          New(PEat.Next); PEat = PEat^.Next; PEat^.Next = Nil;
          T1^[Y,X] = T1^[my,mx];
          T1^[ym,xm]=No;
          T1^[my,mx] = No;
          mx = X;  my = Y;(* moving from where we've been..*)
          if PW<>Nil  
          {
            x = PW.X;  y = PW.Y; (*to where we need*)
          }
          ym = (Y+mY) Div 2; xm = (X+mX) Div 2;(*&& eating in the middle*)
        }
        else {
          Rvl = -1;
          i = 0;
        }
      }
      Dispose(T1);
      CheckMove = Rvl;
    }
  }
  else (*if Move.Who < 0    WHITE*)
  {
    if ((Y==mY-1)||((Abs(Y-mY)==1))&&(Move.Who==WhiteQueen))  (*Move 1 fwd*)
      &&((X==mX-1)||(X==mX+1))&&(Move.Count==1)
      &&(Table[Y,X]==No)
      CheckMove = 0;
    if (Y==mY-2)||((Abs(Y-mY)==2)&&(Move.Who==WhiteQueen))
    {
      New(T1);
      T1^ = Table;
      i = Move.Count;
      PW = Move.WhereHead;
      Rvl = i;
      While i>0 Do
      {
        if ((Abs(Y-mY)==2)&&(Abs(X-mX)==2)&&(T1^[ym,xm]>0))&&(T1^[Y,X]==No)  
        {
          if Table[ym,xm]==RedQueen   ++(Bonus,RedQueen);
          --(i);
          PW = PW^.Next;
          PEat^.X = xm; PEat^.Y = ym;
          New(PEat.Next); PEat = PEat^.Next; PEat^.Next = Nil;
          T1^[Y,X] = T1^[my,mx];
          T1^[ym,xm]=No;
          T1^[my,mx] = No;
          mx = X;  my = Y;(* moving from where we've been..*)
          if PW<>Nil  
          {
            x = PW^.X;  y = PW^.Y; (*to where we need*)
          }
          ym = (Y+mY) Div 2; xm = (X+mX) Div 2;(*&& eating in the middle*)
        } else {
          Rvl = -1;
          i = 0;
        }
      }
      Dispose(T1);
      CheckMove = Rvl;
    }
  }
}
function TfrmDamka.CheckMust(T:TTable;Who:Integer) : Integer;
 
  x,y,x1,y1 : Byte;
  M : TMove;
  P : PWhere;
  Rvl,a,i : Integer;
  Bonus : Byte;
{
  New(P);
  New(M.Where);
  M.WhereHead = M.Where;
  M.Where^.Next=Nil;
  Rvl = 0;
  a = 0;
  for ( y = 1 To 8 Do
    for ( x = 1 To 8 Do
      if T[y,x]*Who>0
        for ( y1= 1 To 8 Do
          for ( x1= 1 To 8 Do
          {
            M.X = x;
            M.Y = y;
            M.Who = T[y,x];
            M.Count = 1;
            M.Where.X = x1;
            M.Where.Y = y1;
            i = CheckMove(M,T,P,Bonus);
            if i>0   ++(Rvl);
            if i>==0   ++(a);
          }
  Dispose(P);
  Dispose(M.WhereHead);
  if a==0   CheckMust= -1
  else CheckMust = Rvl;
}

function TfrmDamka.CheckWin(Who : Integer) : Boolean;
 
  x,y,i : Byte;
{
  i = 0;
  for ( y = 1 To 8 Do
    for ( x = 1 To 8 Do
      if Who>0
      {
        if Table[y,x]<0   ++(i)
      }
      else if Table[y,x]>0   ++(i);
  if (i==0)||(CMust==-1)   CheckWin = True else CheckWin = False;
}
void TfrmDamka.GameOver(Who:Integer);

  Xit : Byte;
  S : String;
{
  KillGame;
  S = 'Nobody Wins,Play Again ?';
  Case Who Of
    Red   : S = 'Red Player Wins,Play Again ?';
    White : S = 'White Player Wins,Play Again ?';
  }
  Xit = MessageDlg(S,mtConfirmation,[mbYes,mbNo],0);
  if Xit == 6   InitGame;
  if Xit == 7   InGame = False;
  if Xit == 2   Close;
}

void TfrmDamka.mnuOptionsNPClick(S}er: TObject);
{
  if NumPlayers==1
  {
    mnuOptionsNP1.Checked = True;
    mnuOptionsNP2.Checked = False;
  }
  else {
    mnuOptionsNP2.Checked = True;
    mnuOptionsNP1.Checked = False;
  }
}

void TfrmDamka.mnuFileExitClick(S}er: TObject);
{
  Close;
}

void TfrmDamka.mnuFileNewClick(S}er: TObject);

  i : Integer;
{
  i = 0;
  if InGame==True
  {
    (*confirm*)
    i = MessageDlg('Start a new game without saving this game ?',mtConfirmation,[mbYes,mbNo],0);
    if i==6   KillGame;
  }
  if i==6   InitGame;
}

void TfrmDamka.mnuOptionsNP1Click(S}er: TObject);

  i : Integer;
{
  NumPlayers = 1;
  (*confirm new game*)
  i = MessageDlg('Start a new 1 player game,without saving this game ?',mtConfirmation,[mbYes,mbNo],0);
  if i==6  
  {
    KillGame;
    InitGame;
  }
}

void TfrmDamka.mnuOptionsNP2Click(S}er: TObject);

  i : Integer;
{
  NumPlayers = 2;
  (*confirm new game*)
  i = MessageDlg('Start a new 2 players game,without saving this game ?',mtConfirmation,[mbYes,mbNo],0);
  if i==6
  {
    KillGame;
    InitGame;
  }
}

//} */



