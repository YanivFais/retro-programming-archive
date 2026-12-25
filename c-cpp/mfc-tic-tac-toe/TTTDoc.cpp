// TTTDoc.cpp : implementation of the CTTTDoc class
//

#include "stdafx.h"
#include "TTT.h"

#include "TTTDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTTTDoc

IMPLEMENT_DYNCREATE(CTTTDoc, CDocument)

BEGIN_MESSAGE_MAP(CTTTDoc, CDocument)
	//{{AFX_MSG_MAP(CTTTDoc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTTTDoc construction/destruction

CTTTDoc::CTTTDoc()
{
	// TODO: add one-time construction code here
  WB=WhoBegins = TpO ;
  NP=NumPlayers = 1;
/*  UndoHead.Prev := Nil;
  UndoHead.Where.X := 0;
  UndoHead.Where.Y := 0;
  Undo := @UndoHead;*/
}

CTTTDoc::~CTTTDoc()
{
}

BOOL CTTTDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)
  for (int y = 0;y<3;y++)
    for (int x = 0;x<3;x++)
      Board.D [y][x] = TpN;
/*  While Undo<>@UndoHead Do
  Begin
    Undo := Undo^.Prev;
    Dispose(Undo^.Next);
  End;
  Undo := @UndoHead;
  UndoAble := False;
  mnuOptionsUndo.Enabled := False;*/
  Playing = TRUE;
  WhoBegins = WB;
  NumPlayers = NP;
  Turn = 1;
  Win = TpN;
/*  picNames[0] := 'c:\My Documents\TTT\empty.bmp';
  picNames[1] := 'c:\My Documents\TTT\X.bmp';
  picNames[2] := 'c:\My Documents\TTT\O.bmp';
  Image1.Picture.LoadFromFile(picNames[TpN]);
  Images[1,1] := @Image1;
  Images[1,2] := @Image2;
  Images[1,3] := @Image3;
  Images[2,1] := @Image4;
  Images[2,2] := @Image5;
  Images[2,3] := @Image6;
  Images[3,1] := @Image7;
  Images[3,2] := @Image8;
  Images[3,3] := @Image9;
  for x := 1 To 3 Do
    for y := 1 To 3 Do
      Images[Y,X].Picture.Bitmap := Image1.Picture.Bitmap;*/
  if ((NumPlayers==1)&&(WhosTurn(Turn)==TpX) &&(Win==TpN))
     CpuPlay();

	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CTTTDoc serialization

void CTTTDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
		ar.WriteString("TTT");
        ar >> Turn;
//        ar >>  (char)Win;
		ar.Write(&Win,1);
		ar.Write(&Playing,1);
//        ar >>  Playing; 
		ar.Write(&WhoBegins,1);
//        ar >>  WhoBegins;
        ar >>  NumPlayers;
		for (int y=0;y<3;y++)
  			for (int x=0;x<3;x++)
				ar.Write(&Board.D[y][x],1);
				
	}
	else
	{
		// TODO: add loading code here
		LPTSTR S="";
		ar.ReadString(S,4);
		if (S=="TTT") {
			ar << Turn;
			ar <<  Win;
			ar <<  Playing;
			ar <<  WhoBegins;
			ar <<  NumPlayers;
			for (int y=0;y<3;y++)
  				for (int x=0;x<3;x++)
					ar << Board.D[y][x];
		}
	}
}

/////////////////////////////////////////////////////////////////////////////
// CTTTDoc diagnostics

#ifdef _DEBUG
void CTTTDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CTTTDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CTTTDoc commands

int CTTTDoc::Play(CPoint point)
{
   
  if (Playing==TRUE) {
	     int Y = point.x/100;
		 int X = point.y/100;
		 if (Board.D[Y][X] == TpN ) {
			Board.D[Y][X] = WhosTurn(Turn);
			//Images[Y,X].Picture.LoadFromFile(picNames[Board.D[Y,X]]);
/*			New(Undo^.Next);
			Undo^.Next^.Prev = Undo;
		Undo = Undo.Next;
		Undo.Where.x = X;
		Undo.Where.y = Y;
		UndoAble = True;
	      mnuOptionsUndo.Enabled = True;*/
		    Win = CheckWin();
		    (Turn++);
			if ((Win!=TpN)||(Turn==10)) Win=TpO;//GameEnd(Win);
			else if ((NumPlayers==1)&&(WhosTurn(Turn)==TpX) &&(Win==TpN)) CpuPlay();
		 }
    	return WhosTurn(Turn-1);
	}
	return TpN;
}

TWinType CTTTDoc::CheckWin()
{
  unsigned char i=0;
  TWinType W=TpN;
  while ((W == TpN) && (i < 3 )) {
	  if ((Board.D[0][i]==Board.D[1][i]) && (Board.D[2][i]==Board.D[0][i]) && (Board.D[0][i]!=TpN)) 
        W = Board.D[0][i];
      i++;
  } 
  i = 0;
  while ((W == TpN) && ( i < 3 )) {
	  if ((Board.D[i][0]==Board.D[i][1]) && (Board.D[i][2]==Board.D[i][0])&&(Board.D[i][0]!=TpN)) 
        W = Board.D[i][0];
      i++;
  }
  if ((Board.D[0][0]==Board.D[1][1]) && (Board.D[2][2]==Board.D[0][0])&&(Board.D[0][0]!=TpN)) W = Board.D[0][0];
  if ((Board.D[0][2]==Board.D[1][1]) && (Board.D[2][0]==Board.D[1][1])&&(Board.D[1][1]!=TpN)) W = Board.D[2][0];
  return  W;
}

void CTTTDoc::CpuPlay()
{
 
  // playcpu main
  Yu = 0;
  Boards[Turn] = Board;
  Boards[Turn+1]= Board;
  ChoosePlay(Turn);
  Board.D[Yu][Xu] = TpX;
//  Images[Yu,Xu].Picture.LoadFromFile(picNames[Board.D[Yu,Xu]]);
  if (Turn>1) {
    /*New(Undo^.Next);
    Undo^.Next^.Prev = Undo;
    Undo = Undo.Next;
    Undo.Where.x = Xu;
    Undo.Where.y = Yu;*/
  }  
  Win = CheckWin();
  ++(Turn);
  if ((Win!=TpN)||(Turn==10)) Win=CheckWin();//GameEnd(CheckWin());
}

unsigned char CTTTDoc::Must(unsigned char &X,unsigned char &Y,unsigned char Who,TBoard Board)
 {
   unsigned char Count=0,i ;
   for (i = 0;i<3;i++) {
      //*Y*)
 	  if ((Board.D[i][0]==Who)&&(Board.D[i][1]==Who)&&(Board.D[i][2]==TpN)) {
            Count++;
            X = 2;
            Y = i;
 	  }
       if ((Board.D[i][0]==Who)&&(Board.D[i][2]==Who)&&(Board.D[i][1]==TpN)) {
            (Count++);
            X = 1;
            Y = i;
 	  }
       if ((Board.D[i][1]==Who)&&(Board.D[i][2]==Who)&&(Board.D[i][0]==TpN)) {
             ++Count;
             X = 0;
             Y = i;
 	  }
       //*X*)
 	  if ((Board.D[0][i]==Who)&&(Board.D[1][i]==Who)&&(Board.D[2][i]==TpN)) {
             ++(Count);
             X = i;
             Y = 2;
 	  }
 	  if ((Board.D[0][i]==Who)&&(Board.D[2][i]==Who)&&(Board.D[1][i]==TpN)) {
             ++(Count);
             X = i;
             Y = 1;
 	  }
 	  if ((Board.D[1][i]==Who)&&(Board.D[2][i]==Who)&&(Board.D[0][i]==TpN)) {
             ++(Count);
             X = i;
             Y = 0;
 	  }
   }
     //(*амлсеп*)
   if ((Board.D[0][0]==Who)&&(Board.D[1][1]==Who)&&(Board.D[2][2]==TpN)) {
       ++(Count);
       X = 2;
       Y = 2;
   }
   if ((Board.D[0][0]==Who)&&(Board.D[2][2]==Who)&&(Board.D[1][1]==TpN)) {
      ++(Count);
      X = 1;
      Y = 1;
   }
   if ((Board.D[1][1]==Who)&&(Board.D[2][2]==Who)&&(Board.D[0][0]==TpN)) {
      ++(Count);
      X = 0;
      Y = 0;
   }
   //(*амлсеп*)
   if ((Board.D[2][0]==Who)&&(Board.D[1][1]==Who)&&(Board.D[0][2]==TpN)) {
      ++(Count);
      X = 2;
      Y = 0;
   }
   if ((Board.D[2][0]==Who)&&(Board.D[0][2]==Who)&&(Board.D[1][1]==TpN)) {
      ++(Count);
      X = 1;
      Y = 1;
   }
   if ((Board.D[0][2]==Who)&&(Board.D[1][1]==Who)&&(Board.D[2][0]==TpN)) {
      ++(Count);
      X = 0;
      Y = 2;
   }
   return Count;
 }
short CTTTDoc::ChoosePlay(unsigned char TTurn)
{
  unsigned char  Y,X,M;
  short BResult[3][3],Best;
  Best = -10000*WhosWin(TTurn);
  for (Y = 0;Y<3;Y++)
      for (X = 0;X<3;X++)
         BResult[Y][X] = 0;
  if (TTurn == 10)
      Best = -WhosWin(TTurn);/* *1 */
  else {
/*attack?*/ M = Must(X,Y,WhosTurn(TTurn),Boards[TTurn]);
		if (M>0) {
            Best = WhosWin(TTurn)*1000;
            if (Turn==TTurn) {  /*should get here*/
              Xu = X;
              Yu = Y;
			}
        }
        else {
/*defend*/  M = Must(X,Y,WhosTurn(TTurn+1),Boards[TTurn]);
			  switch (M) {
				case 2 :
				case 3:
				case 4:
				case 5:
				case 6:
				case 7:
				case 8:
				case 9:{
                          Best = WhosWin(TTurn)*-1000;
                          if (Turn==TTurn) {  /*shouldn't get here*/
                             Xu = X;
                             Yu = Y;
						  }
						  break;
				}
				case 1 : {
					if (Turn==TTurn) {
		               Xu = X;
			           Yu = Y;
				    }
					else {
							Boards[TTurn+1] = Boards[TTurn];
							Boards[TTurn+1].D[Y][X] = WhosTurn(TTurn);
							Best = WhosWin(TTurn)*2 + ChoosePlay(TTurn+1);
					}
					break;
				}
				case 0 : {
						for (Y=0;((Y < 3)&&(WhosWin(TTurn)*(BResult[Y][X])<=100));Y++) {
			              for (X=0;((X < 3)&&(WhosWin(TTurn)*(BResult[Y][X])<=100));X++) {
					        if (Boards[TTurn].D[Y][X]==TpN) {
							  Boards[TTurn+1] = Boards[TTurn];
							  if (TTurn<9)  Boards[TTurn+1].D[Y][X] = WhosTurn(TTurn);
							  BResult[Y][X] = ChoosePlay(TTurn+1);
							}
						  } 
						}
					 }
					 for (Y = 0;Y<3;Y++)
						for (X = 0;X<3;X++) {
							if ((WhosWin(TTurn)*BResult[Y][X]>=WhosWin(TTurn)*Best)&&(Boards[TTurn].D[Y][X]==TpN)) {
								Xu = X;
								Yu = Y;
								Best = BResult[Y][X];
							}
						}
				}	
		}
  }
  return  Best;
  
}
short CTTTDoc::WhosWin(unsigned char TTurn)
{
  if (WhosTurn(TTurn) == TpX) return 1; else return -1;
}

TWinType CTTTDoc::WhosTurn(unsigned char TTurn)
{
  if (WhoBegins + ((TTurn-1)% 2) == WhoBegins) return WhoBegins;
  else if (WhoBegins==TpX) return  TpO;else return  TpX;
}

TWinType CTTTDoc::GetYX(const unsigned char y, const unsigned char x)
{
  return Board.D[y][x];
}

void CTTTDoc::SetNP(unsigned char NOP)
{
  NP = NOP;
}

void CTTTDoc::SetWB(TWinType WhB)
{
  WB = WhB;
}
