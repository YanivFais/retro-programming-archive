unit UnitSnake;

interface

uses
  Windows, Messages, SysUtils, Classes, Graphics, Controls, Forms, Dialogs,
  ExtCtrls, StdCtrls, ComCtrls, ImgList, Menus, Buttons,INIFiles,MMSystem;

Const
  GUp = 1;
  GDown = 2;
  GRight = 3;
  GLeft = 4;
  MaxX = 50;
  MaxY = 40;
type
  PBPart = ^TBPart;
  TBPart = Record
      X,Y : ShortInt;
  End;
  THighScore = Record
    Name : String[8];
    Score : String[6];
    Date : String[10];
  End;

  TSnakeForm = class(TForm)
    Screen: TPaintBox;
    TimerGo: TTimer;
    TrackBarLevel: TTrackBar;
    LabelLevel: TLabel;
    LabelNumPoints: TLabel;
    MainMenu: TMainMenu;
    mnuFile: TMenuItem;
    mnuFileNew: TMenuItem;
    mnuFileExit: TMenuItem;
    mnuFileOpen: TMenuItem;
    mnuFileSave: TMenuItem;
    mnuHelp: TMenuItem;
    mnuHelpContents: TMenuItem;
    mnuHelpAbout: TMenuItem;
    TopRecordsMenuItem: TMenuItem;
    MenuImageList: TImageList;
    SaveDialog: TSaveDialog;
    OpenDialog: TOpenDialog;
    btnPause: TSpeedButton;
    procedure SnakeKeyDown(Sender: TObject; var Key: Word;
      Shift: TShiftState);
    procedure SnakeFormCreate(Sender: TObject);
    procedure Draw;
    procedure Go(Where : Byte);
    procedure SnakeFormDraw(Sender: TObject);
    procedure TimePass(Sender: TObject);
    procedure LevelChange(Sender: TObject);
    procedure mnuFileNewClick(Sender: TObject);
    procedure mnuFileExitClick(Sender: TObject);
    procedure mnuFileOpenClick(Sender: TObject);
    procedure mnuFileSaveClick(Sender: TObject);
    procedure mnuHelpAboutClick(Sender: TObject);
    procedure TopRecordsMenuItemClick(Sender: TObject);
    procedure SKP(Sender: TObject; var Key: Char);
    procedure mnuHelpContentsClick(Sender: TObject);
    procedure btnPauseClick(Sender: TObject);
    procedure SnakeFormClose(Sender: TObject; var Action: TCloseAction);
    procedure DelayTimer(Sender: TObject);
  private
    { Private declarations }
    BParts : Array[1..MaxY*MaxX] Of TBPart;
    FoodX,FoodY : Integer;
    Number,Status : Integer;
    Fail,GamePause,GameOver : Boolean;
    Points : LongInt;
  public
    { Public declarations }
  end;

var
  SnakeForm: TSnakeForm;
  HighScoreArray : Array [0..9] Of THighScore;
  INIFile : TINIFile;

implementation

uses UnitAbout, UnitBest, UnitLose;


{$R *.DFM}

procedure TSnakeForm.SnakeKeyDown(Sender: TObject; var Key: Word;
  Shift: TShiftState);
begin
  If (GamePause=False) Then
  Begin
    TimerGo.Interval := 1005-TrackBarLevel.Position;
    Case Ord(Key) Of
      37 : Go(GLeft);
      38 : Go(GUp  );
      39 : Go(GRight);
      40 : Go(GDown);
    End;
  End;
  Draw;
end;

procedure TSnakeForm.SnakeFormCreate(Sender: TObject);
var
 i : Integer;
Begin
     for i := 0 to 9 do
     begin
          HighScoreArray[i].Name := '--------';
          HighScoreArray[i].Date := '----/--/--';
          HighScoreArray[i].Score := '------';
     end;

     INIFile := TIniFile.Create('c:\my documents\snake\SNAKE.Ini');

     for i := 0 to 9 do
     begin
          HighScoreArray[i].Name := INIFile.ReadString(IntToStr(i), 'Name', '--------');
          HighScoreArray[i].Date := INIFile.ReadString(IntToStr(i), 'Date', '----/--/--');
          HighScoreArray[i].Score := INIFile.ReadString(IntToStr(i), 'Score', '------');
     end;
  mnuFileNewClick(Sender);
end;

procedure TSnakeForm.Draw;
var
  Rect : TRect;
  i : Integer;
begin
  ActiveControl := Nil;
  Screen.Canvas.Brush.Color := clBlack;
  Rect.Left := 0;
  Rect.Top := 0;
  Rect.Right := Width;
  Rect.Bottom := Height;
  Screen.Canvas.FillRect(Rect);
  Screen.Canvas.Brush.Color := clRed;
  Rect.Left := FoodX*10;
  Rect.Top := FoodY*10;
  Rect.Right := FoodX*10+10;
  Rect.Bottom := FoodY*10+10;
  Screen.Canvas.FillRect(Rect);
  Screen.Canvas.Brush.Color := clWhite;
  For i := 1 To Number Do
  Begin
    Rect.Left := BParts[i].X*10;
    Rect.Top := BParts[i].Y*10;
    Rect.Right := BParts[i].X*10+9;
    Rect.Bottom := BParts[i].Y*10+9;
    Screen.Canvas.FillRect(Rect);
  End;
end;
procedure TSnakeForm.Go(Where : Byte);
Var
  NewRecordPos : Byte;
  function MakeNewRecord:Boolean;
  var
     i : integer;
     oldvalue : integer;
  begin
     MakeNewRecord := FALSE;
     if Points = 0 then exit;
     for i := 0 to 9 do
     begin
          if HighScoreArray[i].Score = '------' then
          begin
               MakeNewRecord := TRUE;
               NewRecordPos := i;
               exit;
          end;
          oldvalue := StrToInt(HighScoreArray[i].Score);
          if oldvalue < Points then
          begin
               MakeNewRecord := TRUE;
               NewRecordPos := i;
               exit;
          end;
     end;
  end;

  procedure UpdateHighScore;
  var
     i : integer;
     InputString : string;
  begin
     InputString:= InputBox('You make a new record', 'Please input your NAME', 'Unknown');
     for  i := 9 downto NewRecordPos+1 do
     begin
          HighScoreArray[i].Name := HighScoreArray[i-1].Name;
          HighScoreArray[i].Date := HighScoreArray[i-1].Date;
          HighScoreArray[i].Score := HighScoreArray[i-1].Score;
     end;
     HighScoreArray[NewRecordPos].Name := InputString;
     HighScoreArray[NewRecordPos].Date := DateToStr(Date);
     HighScoreArray[NewRecordPos].Score := IntToStr(Points);
  end;
Var
  x1,y1,xx1,yy1,xm,ym,i : Integer;
  Eat : Boolean;
Begin
  Eat := False;
  Case Where Of
    GRight : If(Status<>GLeft) Then
    Begin
      If (BParts[1].X+2>MaxX)
      Then Fail:=True
      Else Begin
        x1 := BParts[1].X;
        y1 := BParts[1].Y;
        Inc(BParts[1].X);
        xm := BParts[1].X;
        ym := BParts[1].Y;
        If (xm=FoodX)And(ym=FoodY) Then Eat := True;
        For i := 2 To Number Do
        Begin
          xx1 := x1;
          yy1 := y1;
          x1 := BParts[i].X;
          y1 := BParts[i].Y;
          BParts[i].X := xx1;
          BParts[i].Y := yy1;
          If (BParts[i].X=xm)And(BParts[i].Y=ym) Then Fail := True;
        End;
        Status := GRight;
      End;
    End;
    GLeft : If (Status<>GRight) Then
    Begin
      If (BParts[1].X-1<0)
      Then Fail := True
      Else Begin
        x1 := BParts[1].X;
        y1 := BParts[1].Y;
        Dec(BParts[1].X);
        xm := BParts[1].X;
        ym := BParts[1].Y;
        If (xm=FoodX)And(ym=FoodY) Then Eat := True;
        For i:=2 To Number Do
        Begin
          xx1 := x1;
          yy1 := y1;
          x1 := BParts[i].X;
          y1 := BParts[i].Y;
          BParts[i].X := xx1;
          BParts[i].Y := yy1;
          If (BParts[i].X=xm)And(BParts[i].Y=ym) Then Fail := True;
        End;
        Status := GLeft;
      End;
    End;
    GUp   : If(Status<>GDown ) Then
    Begin
      If (BParts[1].Y-1<0)
      Then Fail:=True
      Else Begin
        x1 := BParts[1].X;
        y1 := BParts[1].Y;
        Dec(BParts[1].Y);
        xm := BParts[1].X;
        ym := BParts[1].Y;
        If (xm=FoodX)And(ym=FoodY) Then Eat := True;
        For i := 2 To Number Do
        Begin
          xx1 := x1;
          yy1 := y1;
          x1 := BParts[i].X;
          y1 := BParts[i].Y;
          BParts[i].X := xx1;
          BParts[i].Y := yy1;
          If (BParts[i].X=xm)And(BParts[i].Y=ym) Then Fail := True;
        End;
        Status := GUp;
      End;
    End;
    GDown : If(Status<>GUp) Then
    Begin
      If (BParts[1].Y+2>MaxY)
      Then Fail:=True
      Else Begin
        x1 := BParts[1].X;
        y1 := BParts[1].Y;
        Inc(BParts[1].Y);
        xm := BParts[1].X;
        ym := BParts[1].Y;
        If (xm=FoodX)And(ym=FoodY) Then Eat := True;
        For i := 2 To Number Do
        Begin
          xx1 := x1;
          yy1 := y1;
          x1 := BParts[i].X;
          y1 := BParts[i].Y;
          BParts[i].X := xx1;
          BParts[i].Y := yy1;
          If (BParts[i].X=xm)And(BParts[i].Y=ym) Then Fail := True;
        End;
        Status := GDown;
      End;
    End;
  End;
  If Eat=True Then
  Begin
    PlaySound('HIT', hInstance, SND_RESOURCE or SND_ASYNC);
    Inc(Number);
    BParts[Number].X := x1;
    BParts[Number].Y := y1;
    Repeat
      FoodX :=Random(MaxX);
      FoodY :=Random(MaxY);
      i := 1;
      Eat := False;
      Repeat
        If (FoodX=BParts[i].X)Or(FoodY=BParts[i].Y) Then Eat:=True;
        Inc(i);
      Until (i=Number)Or(Eat=True);
    Until Eat=False;
    Inc(Points,(1005-TimerGo.Interval)Div 5);
    LabelNumPoints.Caption := IntToStr(Points);
  End;
  If Fail=True Then
  Begin
    GamePause := True;
    GameOver := True;
    LoseForm.Go(Points);
    If MakeNewRecord Then UpdateHighScore;
  End;
End;

procedure TSnakeForm.SnakeFormDraw(Sender: TObject);
begin
  Draw;
end;

procedure TSnakeForm.TimePass(Sender: TObject);
begin
  If GamePause=False Then Go(Status);
  Draw;
end;


procedure TSnakeForm.LevelChange(Sender: TObject);
begin
  TimerGo.Interval := 1005-TrackBarLevel.Position;
  ActiveControl := Nil;
end;

procedure TSnakeForm.mnuFileNewClick(Sender: TObject);
Var
  i : Byte;
begin
  Randomize;
  GamePause := False;
  GameOver := False;
  Width := 505;
  Height := 485;
  Points := 0;
  LabelNumPoints.Caption := IntToStr(Points);
  FoodX := 20;
  FoodY := 10;
  For i := 1 To 5 Do
  Begin
    BParts[i].Y := 20;
    BParts[i].X := 25-i;
  End;
  Number := 5;
  Status := GRight;
  Fail := False;
  Draw;
end;

procedure TSnakeForm.mnuFileExitClick(Sender: TObject);
begin
  Close;
end;

procedure TSnakeForm.mnuFileOpenClick(Sender: TObject);
Var
  Source,Count,x,L : Integer; { handles }
  S,FN : String;
  GP : Boolean;
begin
  L := TimerGo.Interval;
  GP := GamePause;
  GamePause := True;
  If OpenDialog.Execute Then
  Begin
    try
      FN := OpenDialog.FileName;
      Source := FileOpen(FN, fmShareDenyWrite); { open source file }
      if Source > 0 then
      begin
        Count := FileRead(Source,S,6);
        If (S='SNAKE')And(Count>0) Then
        Begin
          FileRead(Source,Number,2);
          FileRead(Source,Points,4);
          FileRead(Source,Status,2);
          FileRead(Source,FoodX,2);
          FileRead(Source,FoodY,2);
          FileRead(Source,L,2);
          FileRead(Source,BParts,2*Number);
          LabelNumPoints.Caption := IntToStr(Points);
          TimerGo.Interval := L;
          TrackBarLevel.Position := 1000-L;
        End;
      End;
    finally
      FileClose(Source); { close the source file }
    end;
  end;
  GamePause := GP;
end;

procedure TSnakeForm.mnuFileSaveClick(Sender: TObject);
Var
  Dest,L : Integer; { handles }
  Destination: TFileName; { holder for expanded destination name }
  S,FN : String;
  GP : Boolean;
begin
  L := TimerGo.Interval;
  GP := GamePause;
  GamePause := True;
  If SaveDialog.Execute Then
  Begin
    try
      FN := SaveDialog.FileName;
      s := 'SNAKE';
      Dest := FileCreate(FN); { open source file }
      FileClose(Dest); { close the source file }
      Dest := FileOpen(FN,fmOpenWrite);
      if Dest > 0 then
      begin
        FileWrite(dest,S,6);
        FileWrite(dest,Number,2);
        FileWrite(dest  ,Points,4);
        FileWrite(dest  ,Status,2);
        FileWrite(dest  ,FoodX,2);
        FileWrite(dest  ,FoodY,2);
        FileWrite(dest  ,L,2);
        FileWrite(dest  ,BParts,2*Number);
      end;
    finally
      FileClose(Dest); { close the source file }
     End;
  End;
  GamePause := GP;
end;

procedure TSnakeForm.mnuHelpAboutClick(Sender: TObject);
Var GP : Boolean;
begin
  GP := GamePause;
  GamePause := True;
  AboutForm.ShowModal;
  GamePause := GP;
end;

procedure TSnakeForm.TopRecordsMenuItemClick(Sender: TObject);
Var
  GP : Boolean;
  i,j : Integer;
  Labels : Array [0..9,1..3] Of TLabel;
begin
  GP := GamePause;
  GamePause := True;
  for i := 0 To 9 Do
  Begin
    Labels[i,1] := TLabel.Create(self);
    Labels[i,1].Top := i * 20+60;
    Labels[i,1].Left := 20;
    Labels[i,1].Parent := BestForm;
    Labels[i,1].Transparent := True;
    Labels[i,1].Font.Size := 10;
    Labels[i,1].Caption := HighScoreArray[i].Name;
    Labels[i,2] := TLabel.Create(self);
    Labels[i,2].Top := i * 20+60;
    Labels[i,2].Left := 110;
    Labels[i,2].Parent := BestForm;
    Labels[i,2].Transparent := True;
    Labels[i,2].Font.Size := 10;
    Labels[i,2].Caption := HighScoreArray[i].Date;
    Labels[i,3] := TLabel.Create(self);
    Labels[i,3].Top := i * 20+60;
    Labels[i,3].Left := 200;
    Labels[i,3].Parent := BestForm;
    Labels[i,3].Transparent := True;
    Labels[i,3].Font.Size := 10;
    Labels[i,3].Caption := HighScoreArray[i].Score;
  End;
  BestForm.ShowModal;
  For i:= 0 To 9 Do
    For j := 1 To 3 Do
      Labels[i,j].Free;
  GamePause := GP;
end;

procedure TSnakeForm.SKP(Sender: TObject; var Key: Char);
Var Shift : TShiftState;
  KeyW : Word;
begin
  KeyW:=Ord(Key);
  SnakeKeyDown(Sender,KeyW,Shift);
end;


procedure TSnakeForm.mnuHelpContentsClick(Sender: TObject);
Var v,g:Boolean;f:LongInt;
begin
  v := True;
  g:=OnHelp(200,-5,v);
end;

procedure TSnakeForm.btnPauseClick(Sender: TObject);
begin
  If (GameOver=False) Then
    If (GamePause = False) Then
    Begin
      btnPause.Caption := 'Resume';
      GamePause := True;
    End
    Else Begin
      btnPause.Caption := 'Pause';
      GamePause := False;
    End;
end;

procedure TSnakeForm.SnakeFormClose(Sender: TObject;
  var Action: TCloseAction);
Var
  i : Integer;
begin
 for i := 0 to 9 do
 begin
      INIFile.WriteString(IntToStr(i), 'Name', HighScoreArray[i].Name);
      INIFile.WriteString(IntToStr(i), 'Date', HighScoreArray[i].Date);
      INIFile.WriteString(IntToStr(i), 'Score', HighScoreArray[i].Score);
 end;
 INIFile.Free;

end;

procedure TSnakeForm.DelayTimer(Sender: TObject);
begin
  If   TimerGo.Enabled=True
  Then TimerGo.Enabled:=False
  Else Begin
    TimerGo.Enabled:=True;
    Enabled := False;
  End;
end;

end.

