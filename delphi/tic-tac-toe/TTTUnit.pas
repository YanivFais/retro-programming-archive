unit TTTUnit;

interface

uses
  Windows, Messages, SysUtils, Classes, Graphics, Controls, Forms, Dialogs,
  Menus, ExtCtrls , Strings, StdCtrls,Buttons,ComCtrls;
Const
 TpX = 1;
 TpO = 2;
 TpN = 0;

Type
  TWinType = Byte;  (*TpN..TpO*)
  TBoard = Array [1..3,1..3] Of TWinType;
  TUndo1 = Record
             Where : TPoint;
           End;
  PTUndo = ^TUndo;
  TUndo = Record
            Where : TPoint;
            Next,Prev : PTUndo;
          End;

  TMainTTTForm = class(TForm)
    MainMenu: TMainMenu;
    mnuFile: TMenuItem;
    mnuFileNew: TMenuItem;
    Image1: TImage;
    Image2: TImage;
    Image3: TImage;
    Image4: TImage;
    Image5: TImage;
    Image6: TImage;
    Image7: TImage;
    Image8: TImage;
    Image9: TImage;
    mnuFileExit: TMenuItem;
    mnuOptions: TMenuItem;
    mnuOptionsWB: TMenuItem;
    mnuOptionsWBPlrX: TMenuItem;
    mnuOptionsWBPlrO: TMenuItem;
    mnuOptionsNP: TMenuItem;
    mnuOptionsNP1Plr: TMenuItem;
    mnuOptionsNP2Plr: TMenuItem;
    SaveDialog: TSaveDialog;
    OpenDialog: TOpenDialog;
    mnuFileSave: TMenuItem;
    mnuFileOpen: TMenuItem;
    mnuOptionsUndo: TMenuItem;
    procedure Played1(Sender:TObject);
    procedure Played2(Sender:TObject);
    procedure Played3(Sender:TObject);
    procedure Played4(Sender:TObject);
    procedure Played5(Sender:TObject);
    procedure Played6(Sender:TObject);
    procedure Played7(Sender:TObject);
    procedure Played8(Sender:TObject);
    procedure Played9(Sender:TObject);
    procedure Played (Place : Byte);
    function  CheckWin : TWinType;
    procedure mnuFileExitClick(Sender: TObject);
    procedure Init;
    procedure InitGame;
    procedure mnuOptionsWBPlrXClick(Sender: TObject);
    procedure mnuOptionsWBPlrOClick(Sender: TObject);
    procedure mnuOptionsNP1PlrClick(Sender: TObject);
    procedure mnuOptionsNP2PlrClick(Sender: TObject);
    procedure mnuFileNewClick(Sender: TObject);
    procedure GameEnd(Who:Byte);
    procedure mnuFileOpenClick(Sender: TObject);
    procedure mnuFileSaveClick(Sender: TObject);
    procedure mnuOptionsUndoClick(Sender: TObject);
    procedure FormCreate(Sender: TObject);
  private
    { Private declarations }
    UndoHead : TUndo;
    Undo : PTUndo;
    UndoAble : Boolean;
    Win :  TWinType;
    Turn : Byte;(*1..10;*)
    WhoBegins : Byte;(*TpX..TpO;*)
    NumPlayers : Byte;(*1..2;*)
    WB : Byte;(*TpX..TpO;*)
    NP : Byte;(*1..2;*)
    Images : Array [1..3,1..3] Of ^TImage;
    Board : TBoard;
    picNames : Array [0..2] Of String;
    Playing : Boolean;
    procedure CpuPlay;
    Function WhosTurn(TTurn:Byte) : TWinType;
    Function WhosWin(TTurn:Byte) : Integer;
   { Procedure SaveGame(F : String);}
  public
    { Public declarations }
  end;

var
  MainTTTForm: TMainTTTForm;

implementation

{$R *.DFM}
Uses EndGame;

procedure TMainTTTForm.Init;
Begin
  WhoBegins := TpO;
  NumPlayers := 1;
  WB := TpO;
  NP := 1;
  UndoHead.Prev := Nil;
  UndoHead.Where.X := 0;
  UndoHead.Where.Y := 0;
  Undo := @UndoHead;
  InitGame;
End;
procedure TMainTTTForm.InitGame;
Var
  x , y : Byte;
begin
  for y := 1 To 3 Do
    for x := 1 To 3 Do
      Board[y,x] := TpN;
  While Undo<>@UndoHead Do
  Begin
    Undo := Undo^.Prev;
    Dispose(Undo^.Next);
  End;
  Undo := @UndoHead;
  UndoAble := False;
  mnuOptionsUndo.Enabled := False;
  Playing := True;
  WhoBegins := WB;
  NumPlayers := NP;
  Turn := 1;
  Win := TpN;
  picNames[0] := 'c:\My Documents\TTT\empty.bmp';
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
      Images[Y,X].Picture.Bitmap := Image1.Picture.Bitmap;
  If (NumPlayers=1)And(WhosTurn(Turn)=TpX) And(Win=TpN) Then
     CpuPlay;
End;

procedure TMainTTTForm.Played(Place : Byte);
Var
  X,Y : Byte;
Begin
  If Playing Then
  Begin
    Y := (Place - 1) Div 3    + 1 ;
    X := (Place - 1) Mod 3    + 1 ;
    If Board[Y,X] = TpN Then
    Begin
      Board[Y,X] := WhosTurn(Turn);
      Images[Y,X].Picture.LoadFromFile(picNames[Board[Y,X]]);
      New(Undo^.Next);
      Undo^.Next^.Prev := Undo;
      Undo := Undo.Next;
      Undo.Where.x := X;
      Undo.Where.y := Y;
      UndoAble := True;
      mnuOptionsUndo.Enabled := True;
      Win := CheckWin;
      Inc(Turn);
      If (Win<>TpN)Or(Turn=10)
      Then GameEnd(Win)
      Else If (NumPlayers=1)And(WhosTurn(Turn)=TpX) And(Win=TpN) Then
        CpuPlay;
    End;
  End;
End;

function TMainTTTForm.CheckWin : TWinType;
Var
  i : Byte;
  W : TWinType;
Begin
  i := 1;
  W := TpN;
  While (W = TpN) And (i < 4 ) Do
  Begin
    If (Board[1,i]=Board[2,i]) And (Board[3,i]=Board[1,i]) And (Board[1,i]<>TpN) Then
      W := Board[1,i];
    Inc(i);
  End;
  i := 1;
  While (W = TpN) And ( i < 4 ) Do
  Begin
    If (Board[i,1]=Board[i,2]) And (Board[i,3]=Board[i,1])And(Board[i,1]<>TpN) Then
      W := Board[i,1];
    Inc(i);
  End;
  If (Board[1,1]=Board[2,2]) And (Board[3,3]=Board[1,1])And(Board[1,1]<>TpN)  Then
    W := Board[1,1];
  If (Board[1,3]=Board[2,2]) And (Board[3,1]=Board[2,2])And(Board[2,2]<>TpN)  Then
    W := Board[3,1];
  CheckWin := W;
End;

procedure TMainTTTForm.CpuPlay;
Var
  Xu,Yu : Byte;
  Boards : Array [0..10] Of TBoard;
  Function Must(Var X,Y:Byte;Who:Byte;Board:TBoard) : Byte;
  Var
    Count,i : Byte;
  Begin
    Count := 0;
    For i := 1 To 3 Do
    Begin
      (*Y*)
      If (Board[i,1]=Who)And(Board[i,2]=Who)And(Board[i,3]=TpN) Then
      Begin
        Inc(Count);
        X := 3;
        Y := i;
      End;
      If (Board[i,1]=Who)And(Board[i,3]=Who)And(Board[i,2]=TpN) Then
      Begin
        Inc(Count);
        X := 2;
        Y := i;
      End;
      If (Board[i,2]=Who)And(Board[i,3]=Who)And(Board[i,1]=TpN) Then
      Begin
        Inc(Count);
        X := 1;
        Y := i;
      End;
      (*X*)
      If (Board[1,i]=Who)And(Board[2,i]=Who)And(Board[3,i]=TpN) Then
      Begin
        Inc(Count);
        X := i;
        Y := 3;
      End;
      If (Board[1,i]=Who)And(Board[3,i]=Who)And(Board[2,i]=TpN) Then
      Begin
        Inc(Count);
        X := i;
        Y := 2;
      End;
      If (Board[2,i]=Who)And(Board[3,i]=Who)And(Board[1,i]=TpN) Then
      Begin
        Inc(Count);
        X := i;
        Y := 1;
      End;
    End;
    (*амлсеп*)
    If (Board[1,1]=Who)And(Board[2,2]=Who)And(Board[3,3]=TpN) Then
    Begin
      Inc(Count);
      X := 3;
      Y := 3;
    End;
    If (Board[1,1]=Who)And(Board[3,3]=Who)And(Board[2,2]=TpN) Then
    Begin
      Inc(Count);
      X := 2;
      Y := 2;
    End;
    If (Board[2,2]=Who)And(Board[3,3]=Who)And(Board[1,1]=TpN) Then
    Begin
      Inc(Count);
      X := 1;
      Y := 1;
    End;
    (*амлсеп*)
    If (Board[3,1]=Who)And(Board[2,2]=Who)And(Board[1,3]=TpN) Then
    Begin
      Inc(Count);
      X := 3;
      Y := 1;
    End;
    If (Board[3,1]=Who)And(Board[1,3]=Who)And(Board[2,2]=TpN) Then
    Begin
      Inc(Count);
      X := 2;
      Y := 2;
    End;
    If (Board[1,3]=Who)And(Board[2,2]=Who)And(Board[3,1]=TpN) Then
    Begin
      Inc(Count);
      X := 1;
      Y := 3;
    End;
    Must := Count;
  End;
  Function ChoosePlay(TTurn:Byte) : Integer;
  Var
    Y,X,M : Byte;
    BResult : Array [1..3,1..3] Of Integer;
    Best : Integer;
  Begin
    Best := -10000*WhosWin(TTurn);
    For Y := 1 To 3 Do
      For  X := 1 To 3 Do
        BResult[Y,X] := 0;
    If (TTurn = 10)
    Then Best := -WhosWin(TTurn)(* *1 *)
    Else Begin
(*attack?*)M := Must(X,Y,WhosTurn(TTurn),Boards[TTurn]);
      If (M>0) Then
      Begin
        Best := WhosWin(TTurn)*1000;
        If Turn=TTurn Then  (*should get here*)
        Begin
          Xu := X;
          Yu := Y;
        End;
      End
      Else Begin
(*defend*)M := Must(X,Y,WhosTurn(TTurn+1),Boards[TTurn]);
        Case M Of
          2..9 : Begin
                   Best := WhosWin(TTurn)*-1000;
                   If Turn=TTurn Then  (*shouldn't get here*)
                   Begin
                     Xu := X;
                     Yu := Y;
                   End;
                 End;
          1 : Begin
                If Turn=TTurn Then
                Begin
                  Xu := X;
                  Yu := Y;
                End Else
                Begin
                  Boards[TTurn+1] := Boards[TTurn];
                  Boards[TTurn+1,Y,X] := WhosTurn(TTurn);
                  Best := WhosWin(TTurn)*2 + ChoosePlay(TTurn+1);
                End;
              End;
          0 : Begin
                Y := 0;
                Repeat
                  X := 0;
                  Inc(Y);
                  Repeat
                    Inc(X);
                    If Boards[TTurn,Y,X]=TpN Then
                    Begin
                      Boards[TTurn+1] := Boards[TTurn];
                      If TTurn<9 Then Boards[TTurn+1,Y,X] := WhosTurn(TTurn);
                      BResult[Y,X] := ChoosePlay(TTurn+1);
                    End;
                  Until (X = 3)Or(WhosWin(TTurn)*(BResult[Y,X])>100);
                Until (Y = 3)Or(WhosWin(TTurn)*(BResult[Y,X])>100);
                For Y := 1 To 3 Do
                  For X := 1 To 3 Do
                  If (WhosWin(TTurn)*BResult[Y,X]>=WhosWin(TTurn)*Best)
                  And(Boards[TTurn,Y,X]=TpN) Then
                  Begin
                    Xu := X;
                    Yu := Y;
                    Best := BResult[Y,X];
                  End;
              End;
        End;
      End;
    End;
    ChoosePlay := Best;
  End;
Begin
  Yu := 0;
  Boards[Turn] := Board;
  Boards[Turn+1] := Board;
  ChoosePlay(Turn);
  Board[Yu,Xu] := TpX;
  Images[Yu,Xu].Picture.LoadFromFile(picNames[Board[Yu,Xu]]);
  If Turn>1 Then
  Begin
    New(Undo^.Next);
    Undo^.Next^.Prev := Undo;
    Undo := Undo.Next;
    Undo.Where.x := Xu;
    Undo.Where.y := Yu;
  End;  
  Win := CheckWin;
  Inc(Turn);
  If (Win<>TpN)Or(Turn=10) Then
    GameEnd(CheckWin);
End;

procedure TMainTTTForm.mnuFileExitClick(Sender: TObject);
begin
  Close;
end;


procedure TMainTTTForm.mnuOptionsWBPlrXClick(Sender: TObject);
begin
  WB := TpX;
  mnuOptionsWBPlrX.Checked := True;
  mnuOptionsWBPlrO.Checked := False;
end;

procedure TMainTTTForm.mnuOptionsWBPlrOClick(Sender: TObject);
begin
  mnuOptionsWBPlrO.Checked := True;
  mnuOptionsWBPlrX.Checked := False;
  WB := TpO;
end;

procedure TMainTTTForm.mnuOptionsNP1PlrClick(Sender: TObject);
begin
  NP := 1;
  mnuOptionsNP1Plr.Checked := True;
  mnuOptionsNP2Plr.Checked := False;
  mnuOptionsWBPlrO.Caption := 'Player &O - User';
  mnuOptionsWBPlrX.Caption := 'Player &X - CPU';
end;

procedure TMainTTTForm.mnuOptionsNP2PlrClick(Sender: TObject);
begin
  NP := 2;
  mnuOptionsNP1Plr.Checked := False;
  mnuOptionsNP2Plr.Checked := True;
  mnuOptionsWBPlrO.Caption := 'Player &O';
  mnuOptionsWBPlrX.Caption := 'Player &X';
end;
procedure TMainTTTForm.mnuFileNewClick(Sender: TObject);
begin
  InitGame;
end;

procedure TMainTTTForm.mnuFileOpenClick(Sender: TObject);
Var
  Source,Count,x : Integer; { handles }
  S,FN : String;
begin
  If OpenDialog.Execute Then
  Begin
    try
      FN := OpenDialog.FileName;
      Source := FileOpen(FN, fmShareDenyWrite); { open source file }
      if Source > 0 then
      begin
        Count := FileRead(Source,S,4);
        If (S='TTT')And(Count>0) Then
        Begin
          FileRead(Source,Turn,1);
          FileRead(Source,Win,1);
          FileRead(Source,Playing,1);
          FileRead(Source,WhoBegins,1);
          FileRead(Source,NumPlayers,1);
          FileRead(Source,Board,SizeOf(Board));
          for Count := 1 To 3 Do
            for x     := 1 To 3 Do
              Images[Count,X].Picture.LoadFromFile(picNames[Board[Count,X]]);
        End;
      End;
    finally
      FileClose(Source); { close the source file }
    end;
  end;
end;

procedure TMainTTTForm.mnuFileSaveClick(Sender: TObject);
Var
  Dest : Integer; { handles }
  Destination: TFileName; { holder for expanded destination name }
  S,FN : String;
begin
  If SaveDialog.Execute Then
  Begin
    try
      FN := SaveDialog.FileName;
      s := 'TTT';
      Dest := FileCreate(FN); { open source file }
      FileClose(Dest); { close the source file }
      Dest := FileOpen(FN,fmOpenWrite);
      if Dest > 0 then
      begin
        FileWrite(dest,S,4);
        FileWrite(dest,Turn,1);
        FileWrite(dest,Win,1);
        FileWrite(dest,Playing,1);
        FileWrite(dest,WhoBegins,1);
        FileWrite(dest,NumPlayers,1);
        FileWrite(dest,Board,SizeOf(Board));
      end;
    finally
      FileClose(Dest); { close the source file }
     End;
  End;
end;

procedure TMainTTTForm.Played1(Sender:TObject);
Begin Played(1); End;
procedure TMainTTTForm.Played2(Sender:TObject);
Begin Played(2); End;
procedure TMainTTTForm.Played3(Sender:TObject);
Begin Played(3); End;
procedure TMainTTTForm.Played4(Sender:TObject);
Begin Played(4); End;
procedure TMainTTTForm.Played5(Sender:TObject);
Begin Played(5); End;
procedure TMainTTTForm.Played6(Sender:TObject);
Begin Played(6); End;
procedure TMainTTTForm.Played7(Sender:TObject);
Begin Played(7); End;
procedure TMainTTTForm.Played8(Sender:TObject);
Begin Played(8); End;
procedure TMainTTTForm.Played9(Sender:TObject);
Begin Played(9); End;

Function TMainTTTForm.WhosTurn(TTurn:Byte) : TWinType;
Begin
  If WhoBegins + ((TTurn-1)Mod 2) = WhoBegins
  Then WhosTurn := WhoBegins
  Else If WhoBegins=TpX
       Then WhosTurn := TpO
       Else WhosTurn := TpX;
End;
Function TMainTTTForm.WhosWin(TTurn:Byte) : Integer;
Begin
  If WhosTurn(TTurn) = TpX
  Then WhosWin :=  1
  Else WhosWin := -1;
End;

Procedure TMainTTTForm.GameEnd(Who:Byte);
Var Xit : Byte;
Begin
  Xit := 0;
  With frmEndGame Do
  Begin
    Case Who Of
      TpX : Caption := 'Player X Wins,Play Again ?';
      TpO : Caption := 'Player O Wins,Play Again ?';
      TpN : Caption := 'Nobody Wins,Play Again ?';
    End;
    If (ShowModal <> idRetry) Then
    Begin
      Case Result Of
        1 : InitGame;
        2 : Xit := 2;
        3 : Xit := 3;
      End;
    End;
  End;
  If Xit = 2 Then
  Begin
    Playing := False;
    mnuOptionsUndo.Enabled := False;
  End;
  If Xit = 3 Then Close;
End;


procedure TMainTTTForm.mnuOptionsUndoClick(Sender: TObject);
begin
  If UndoAble Then
  Begin
    If NumPlayers = 1 Then
    Begin
      Turn := Turn - 2;
      Board[Undo^.Where.Y,Undo^.Where.X] := TpN;
      Images[Undo^.Where.Y,Undo^.Where.X].Picture.LoadFromFile(picNames[Board[Undo^.Where.Y,Undo^.Where.X]]);
      Undo := Undo.Prev;
      Dispose(Undo^.Next);
      Undo^.Next := Nil;
      Board[Undo^.Where.Y,Undo^.Where.X] := TpN;
      Images[Undo^.Where.Y,Undo^.Where.X].Picture.LoadFromFile(picNames[Board[Undo^.Where.Y,Undo^.Where.X]]);
      Undo := Undo.Prev;
      Dispose(Undo^.Next);
      Undo^.Next := Nil;
      If Undo=@UndoHead Then UndoAble := False;
      If Not UndoAble Then mnuOptionsUndo.Enabled := False;
    End;
    If NumPlayers = 2 Then
    Begin
      Board[Undo^.Where.Y,Undo^.Where.X] := TpN;
      Images[Undo^.Where.Y,Undo^.Where.X].Picture.LoadFromFile(picNames[Board[Undo^.Where.Y,Undo^.Where.X]]);
      Dec(Turn);
      Undo := Undo.Prev;
      Dispose(Undo^.Next);
      Undo^.Next := Nil;
      If Undo=@UndoHead Then UndoAble := False;
      If Not UndoAble Then mnuOptionsUndo.Enabled := False;
    End;
  End;
end;

procedure TMainTTTForm.FormCreate(Sender: TObject);
begin
  Init;
end;

end.

