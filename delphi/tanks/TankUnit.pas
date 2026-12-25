unit TankUnit;

interface

uses
  Windows, Messages, SysUtils, Classes, Graphics, Controls, Forms, Dialogs,
  ExtCtrls, StdCtrls,MMSystem;

const
  Change = 0.2;
type
  TTank = Record
    x,y,speed,Angle : Integer;
    Color : TColor;
    Name : String;
  End;
  TfrmTank = class(TForm)
    Screen: TPaintBox;
    lblSpeed: TLabel;
    lblAngle: TLabel;
    TimerShoot: TTimer;
    cbLine: TCheckBox;
    btnRefresh: TButton;
    btnNew: TButton;
    edName: TEdit;
    procedure frmTankCreate(Sender: TObject);
    procedure ScreenPaint(Sender: TObject);
    procedure CreateScreen;
    procedure InitGame;
    function  Deg2Rad(Deg : Integer):Real;
    procedure ShotInit(t:TTank);
    procedure InitTroops;
    procedure DrawTank(t : TTank);overload;
    procedure frmTankKeyDown(Sender: TObject; var Key: Word;
      Shift: TShiftState);
    procedure TimeShoot(Sender: TObject);
    function LineCheck (x1, y1, x2, y2 : Integer;Color,DC : TColor) : Integer;
    procedure cbLineClick(Sender: TObject);
    procedure btnRefreshClick(Sender: TObject);
    procedure btnNewClick(Sender: TObject);
    procedure frmTankResize(Sender: TObject);
  private
    { Private declarations }
    scrInfo : Array [0..1200] Of Integer;
    a,b :  TTank;
    Turn,Win : Byte;
    time : Real;
    x0,y0,x,y : Integer;
    V0x,V0y,aX,aY : Real;
    DrawLine,InShot : Boolean;
    ACNil : TWinControl;
    procedure DrawTank(t : TTank;Color:TColor);overload;
  public
    { Public declarations }
  end;

var
  frmTank: TfrmTank;

implementation

{$R *.DFM}

procedure TfrmTank.frmTankCreate(Sender: TObject);
begin
  InitGame;
  DrawLine := True;
  TimerShoot.Enabled := False;
  cbLine.Checked := DrawLine;
  InShot := False;
  ACNil := ActiveControl;
end;
procedure TfrmTank.InitGame;
begin
  CreateScreen;
  InitTroops;
  Turn := 1;
  Win := 0;
end;
procedure TfrmTank.InitTroops;
Begin
  a.x := Random(Screen.Width-15);
  a.y := scrInfo[a.x];
  a.Speed := 50;
  a.Angle := 45;
  a.Color := clYellow;
  a.Name := 'Ginges Han';
  b.x := Random(Screen.Width-15);
  b.y := scrInfo[b.x];
  b.Speed := 50;
  b.Angle := 45;
  b.Color := clRed;
  b.Name := 'Mau';
End;
procedure TfrmTank.CreateScreen;
var
  a,ai,b,i,hgt : Integer;
begin
  Randomize;
  i := 0;
  hgt := Random(200)+100;
  Repeat
    a := Random(5)+1;
    b := Random(5)-2;
    ai := 0;
    Repeat
      Inc(hgt,b);
      If hgt<50 Then hgt := 50;
      If hgt>300 Then hgt := 300;
      scrInfo[i] := hgt;
      Inc(i);
      Inc(ai);
    Until (ai=a*5)Or(i=1200);
  Until i=1200;
end;

procedure TfrmTank.ScreenPaint(Sender: TObject);
Var
  i,T : Integer;
  tt : ^TTank;
  Rect : TRect;
begin
  Rect.Left := 0;
  Rect.Top := 0;
  Rect.Right := Width;
  Rect.Bottom := Height;
  Screen.Canvas.Brush.Color := clAqua;
  Screen.Canvas.FillRect(Rect);
  ActiveControl := ACNil;
  T := Screen.Height;
  Screen.Canvas.Pen.Color := clGreen;
  For i := 0 To Screen.Width Do
  Begin
    Screen.Canvas.MoveTo(i,T);
    Screen.Canvas.LineTo(i,T-scrInfo[i]);
  End;
  DrawTank(a);
  DrawTank(b);
  If Turn=1 Then tt:=@a else tt :=@b;
  lblSpeed.Caption := 'Speed :'+IntToStr(tt^.Speed);
  lblAngle.Caption := 'Angle :'+IntToStr(tt^.Angle);
  lblName.Color := tt^.Color;
  lblName.Caption := tt^.Name;
end;
procedure TfrmTank.DrawTank(t : TTank);
Begin
  DrawTank(t,t.Color);
End;
procedure TfrmTank.DrawTank(t : TTank;Color:TColor);
var
  Rect : TRect;
  Tp : Integer;
Begin
  Tp := Screen.Height;
  Screen.Canvas.Pen.Color := Color;
  Screen.Canvas.Brush.Color := Color;
  Rect.Left := t.x;
  Rect.Top :=  Tp-t.y-5;
  Rect.Right := t.x+10;
  Rect.Bottom := Tp-t.y;
  Screen.Canvas.FillRect(Rect);
  Rect.Left := t.x + Round(cos(Deg2Rad(t.Angle))*7);
  Rect.Top  := Tp-t.y -5- Round(sin(Deg2Rad(t.Angle))*15);
  Screen.Canvas.MoveTo(t.x,Tp-t.y-5);
  Screen.Canvas.LineTo(Rect.Left,Rect.Top);
End;


procedure TfrmTank.frmTankKeyDown(Sender: TObject; var Key: Word;
  Shift: TShiftState);
var
  t : ^TTank;
begin
  If Not InShot Then
  Begin
    If Turn=1 Then t := @a else t := @b;
    DrawTank(t^,clAqua);
    Case Key Of
      37,100 : If t^.Angle<180 Then Inc(t^.Angle);
      38,104 : If t^.Speed<10000 Then Inc(t^.Speed);
      39,102 : If t^.Angle>0 Then Dec(t^.Angle);
      40,98  : If t^.Speed>0 Then Dec(t^.Speed);
      107    : If t^.Angle<170 Then Inc(t^.Angle,10) else t^.Angle:=180;
      109    : If t^.Angle>10 Then Dec(t^.Angle,10) else t^.Angle:=0;
      103,36 : t^.Speed := 0;
      105,33 : If t^.Speed<9990 Then Inc(t^.Speed,10) else t^.Speed := 10000;
      99,34  : If t^.Speed>10 Then Dec(t^.Speed,10) else t^.Speed := 0;
      97,35  : t^.Speed := 10000;
      32,13  : ShotInit(t^);
    End;
    lblSpeed.Caption := 'Speed :'+IntToStr(t^.Speed);
    lblAngle.Caption := 'Angle :'+IntToStr(t^.Angle);
    DrawTank(t^);
  End;
end;
procedure TfrmTank.ShotInit(t: TTank);
Begin
  x0 := t.x + Round(cos(Deg2Rad(t.Angle))*7);
  y0  := Screen.Height-t.y -5- Round(sin(Deg2Rad(t.Angle))*15);
  x := x0;
  y := y0;
  aX := 0;
  aY := -9.8; {g-force}
  time := 0;
  TimerShoot.Enabled := True;
  V0x :=t.Speed*cos(Deg2Rad(t.Angle));
  V0y :=t.Speed*sin(Deg2Rad(t.Angle));
  InShot := True;
end;
function tfrmTank.Deg2Rad(Deg : Integer):Real;
Begin
  Deg2Rad := Deg / 57.29577;
End;
procedure TfrmTank.TimeShoot(Sender: TObject);
Var
  Shift : TShiftState;
  Key : Word;
  DlgType : TMsgDlgType;
  Buttons : TMsgDlgButtons;
  x1,y1 : Integer;
  T : TTank;
begin
  time := time + Change;
{  If Screen.Canvas.Pixels[x,y]<>clGreen Then Screen.Canvas.Pixels[x,y]:= clAqua;}
  x1 := x;
  y1 := y;
  x := x0+Round(V0x*time+aX*time*time/2);
  y := y0-Round(V0y*time+aY*time*time/2);
  If Turn=1
  Then Win := LineCheck(x,y,x1,y1,a.Color,b.Color)
  Else Win := LineCheck(x,y,x1,y1,b.Color,a.Color);
  If (Screen.Height-scrInfo[x]<y)Or(x<0)Or(x>width)Or(time>50)Or(Win<>0) Then
  Begin
    TimerShoot.Enabled := False;
    If Turn=1 Then Turn := 2 Else Turn := 1;
    InShot := False;
    Key := 0;
    frmTankKeyDown(Sender,Key,Shift);
    PlaySound('HIT', hInstance, SND_RESOURCE or SND_ASYNC);
    If Turn=1 Then lblName.Color := a.Color Else lblName.Color := b.Color;
    If Turn=1 Then lblName.Caption:= a.Name Else lblName.Caption := b.Name;
    If Win<>0 Then
    Begin
      DlgType := mtCustom;
      Buttons :=  [mbOk,mbCancel];
      If Turn=1 Then T:=b Else T := a;
      MessageDlgPosHelp(T.Name+' Wins!!', DlgType, Buttons, Left+200, Top+300, 100, '');
      ScreenPaint(Sender);
    End;
  End;
end;
Function TfrmTank.LineCheck (x1, y1, x2, y2 : Integer;Color,DC : TColor) : Integer;
Var
  rvl,d, ax, ay, sx, sy, dx, dy : Integer;

Begin
  Screen.Canvas.Pixels [x2, y2] := clAqua;
  Screen.Canvas.Pixels [x1, y1] := clWhite;
  Color := Succ(Color);
  rvl := 0;
  dx := x2-x1;  ax := Abs (dx) SHL 1; If dx<0 then sx:=-1 Else sx:=1;
  dy := y2-y1;  ay := Abs (dy) SHL 1; If dy<0 then sy:=-1 Else sy:=1;
  If (Screen.Canvas.Pixels[x1,y1]=DC)
  Then rvl := 1
  Else If DrawLine=True Then Screen.Canvas.Pixels [x1, y1] := Color;
  If ax>ay then Begin
    d:=ay-(ax SHR 1);
    While x1<>x2 Do Begin
      If d>=0 then Begin Inc (y1,sy); Dec (d,ax); End;
      Inc (x1,sx);
      Inc (d,ay);
      If (Screen.Canvas.Pixels[x1,y1]=DC)
      Then rvl := 1
      Else If DrawLine=True Then Screen.Canvas.Pixels [x1, y1] := Color;
    End;
  End
  Else Begin
    d:=ax-(ay SHR 1);
    While y1<>y2 Do Begin
      If d>=0 then Begin Inc (x1,sx); Dec (d,ay); End;
      Inc (y1,sy);
      Inc (d,ax);
      If (Screen.Canvas.Pixels[x1,y1]=DC)
      Then rvl := 1
      Else If DrawLine=True Then Screen.Canvas.Pixels [x1, y1] := Color;
    End;
  End;
  LineCheck := rvl;
End;


procedure TfrmTank.cbLineClick(Sender: TObject);
begin
  ActiveControl := ACNil;
  DrawLine := cbLine.Checked;
end;

procedure TfrmTank.btnRefreshClick(Sender: TObject);
begin
  ScreenPaint(Sender);
  ActiveControl := ACNil;
end;

procedure TfrmTank.btnNewClick(Sender: TObject);
begin
   InitGame;
   ScreenPaint(Sender);
   ActiveControl := ACNil;
end;

procedure TfrmTank.frmTankResize(Sender: TObject);
begin
  Screen.Width := Width-10;
  Screen.Height:= Height-55;
end;

end.
