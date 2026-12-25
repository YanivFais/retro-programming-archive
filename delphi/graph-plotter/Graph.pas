unit Graph;

interface

uses
  Windows, Messages, SysUtils, Classes, Graphics, Controls, Forms, Dialogs,
  StdCtrls, ComCtrls, Menus, ExtCtrls, Buttons,Math;

type
  TfrmGraph = class(TForm)
    edtFormula: TEdit;
    MainMenu1: TMainMenu;
    lblXs: TLabel;
    lblYs: TLabel;
    btnDraw: TButton;
    ScrollBar1: TScrollBar;
    ScrollBar2: TScrollBar;
    Screen: TImage;
    mnuFile: TMenuItem;
    mnuFileExit: TMenuItem;
    ScrollBarYh: TScrollBar;
    ScrollBarXl: TScrollBar;
    ScrollBarXh: TScrollBar;
    ScrollBarYl: TScrollBar;
    SBGrid: TSpeedButton;
    procedure FormCreate(Sender: TObject);
    procedure onShow(Sender: TObject);
    procedure btnDrawClick(Sender: TObject);
    procedure mnuFileExitClick(Sender: TObject);
    procedure ScrollBarXlChange(Sender: TObject);
    procedure ScrollBarXhChange(Sender: TObject);
    procedure ScrollBarYlChange(Sender: TObject);
    procedure ScrollBarYhChange(Sender: TObject);
    procedure SBGridClick(Sender: TObject);
  private
    { Private declarations }
    Xs,Ys,Xe,Ye : Real;
    Xunit,Yunit : Real;
    Grid,E : Boolean;
    function getXpoint (point:Real) : Integer;
    function getYpoint (point:Real) : Integer;
    function getPoint (point:TPoint) : TPoint;overload;
    function getPoint (px,py:Real) : TPoint;overload;
    procedure Line(fx,fy,tx,ty:Integer);overload;
    procedure LineC(fx,fy,tx,ty:Integer;c:TColor);overload;
    procedure Line(f,t:TPoint);overload;
    procedure LineC(f,t:TPoint;c:TColor);overload;
    function f(X:Real) : Real;
    procedure drawF;
    procedure draw;
    procedure drawGrid;
    procedure updateXY;
  public
    { Public declarations }
  end;

var
  frmGraph: TfrmGraph;

implementation

{$R *.DFM}

procedure TfrmGraph.FormCreate(Sender: TObject);
begin
  Xs := -10;
  Xe := 10;
  Ys := -10;
  Ye := 10;
  Grid := False;
  updateXY;
end;

procedure TfrmGraph.onShow(Sender: TObject);
begin
  Draw;
end;
function TfrmGraph.getXpoint (point:Real) : Integer;
begin
  getXpoint := Round((point-Xs)*Xunit);
end;
function TfrmGraph.getYpoint (point:Real) : Integer;
begin
  getYpoint := Round((Ye-point)*Yunit);
end;
function TfrmGraph.getPoint (px,py:Real) : TPoint;
Var
  P : TPoint;
begin
  P.x := Round(getXpoint(px));
  P.y := Round(getYpoint(py));
  getPoint := P;
end;
function TfrmGraph.getPoint (point:TPoint) : TPoint;
Var
  P : TPoint;
begin
  P.x := Round(getXpoint(point.x));
  P.y := Round(getYpoint(point.y));
  getPoint := P;
end;
procedure TfrmGraph.Line(f,t:TPoint);
begin
  Line(f.x,f.y,t.x,t.y);
end;
procedure TfrmGraph.Line(fx,fy,tx,ty:Integer);
begin
  Screen.Canvas.MoveTo(fx,fy);
  Screen.Canvas.LineTo(tx,ty);
end;
procedure TfrmGraph.LineC(f,t:TPoint;c:TColor);
begin
  LineC(f.x,f.y,t.x,t.y,c);
end;
procedure TfrmGraph.LineC(fx,fy,tx,ty:Integer;c:TColor);
begin
  Screen.Canvas.Pen.Color := c;
  Screen.Canvas.MoveTo(fx,fy);
  Screen.Canvas.LineTo(tx,ty);
end;
procedure TfrmGraph.drawF;
Var
  X,Xp,Y : Real;
  i : Integer;
begin
  Xp := Xs;
  X := Xp+1/Xunit;
  LineC(getPoint(Xp,f(Xp)),getPoint(X,f(X)),clGreen);
  for i := 1 to Screen.Width Do
  begin
    Screen.Canvas.Pen.Color := clGreen;
    Xp := Xp + 1/Xunit;
    Y := f(Xp);
    if E
    Then Screen.Canvas.LineTo(getXpoint(Xp),getYpoint(Y))
    Else LineC(GetPoint(Xp,Ys),GetPoint(Xp,Ye),clRed);

  end;
end;
function TfrmGraph.f(X:Real):Real;
var
  r : real;
begin
  E := True;
  try
{    r := (2*X)+2;
    r := Sin(Sin(x));}
{    if (r=0) then e:=false;
    f := r;}
//    f := Power((1-Power(x,4)),(1/4));
{    r := arctan(x)-x/2;}
     if x<>0 then r := Abs(x-1)*Exp(1/x);
  except
    on EDivByzero do
    Begin
        E:=False;
        f:= 0;
    end;
    else e:=false;
  end;
  f := r;
End;
procedure TfrmGraph.Draw;
Var
  Rect : TRect;
begin
  Rect.Left := 0;
  Rect.Top := 0;
  Rect.Right := Screen.Width;
  Rect.Bottom := Screen.Height;
  Screen.Canvas.Brush.Color := clWhite;
  Screen.Canvas.FillRect(Rect);
  Xunit := Screen.Width/(Xe-Xs);
  Yunit := Screen.Height/(Ye-Ys);
  if Grid Then drawGrid;
  LineC(getPoint(0,Ys),getPoint(0,Ye),clBlack);
  LineC(getPoint(Xs,0),getPoint(Xe,0),clBlack);
  drawF;
end;


procedure TfrmGraph.btnDrawClick(Sender: TObject);
begin
  Draw;
end;

procedure TfrmGraph.mnuFileExitClick(Sender: TObject);
begin
  Close;
end;

procedure TfrmGraph.ScrollBarXlChange(Sender: TObject);
Var
  U : Real;
  I : Integer;
begin
  U := (Xe-Xs)/100;
  I := ScrollBarXl.Position - 50;
  Xs := Xs + I*U;
  ScrollBarXl.Position := 50;
  if (Xs>Xe) Then
  Begin
    U := Xe;
    Xe := Xs;
    Xs := U;
  End;
  updateXY;
end;

procedure TfrmGraph.ScrollBarXhChange(Sender: TObject);
Var
  U : Real;
  I : Integer;
begin
  U := (Xe-Xs)/100;
  I := ScrollBarXh.Position - 50;
  Xe := Xe + I*U;
  ScrollBarXh.Position := 50;
  if (Xs>Xe) Then
  Begin
    U := Xe;
    Xe := Xs;
    Xs := U;
  End;
  updateXY;
end;

procedure TfrmGraph.ScrollBarYlChange(Sender: TObject);
Var
  U : Real;
  I : Integer;
begin
  U := (Ye-Ys)/100;
  I := ScrollBarYl.Position - 50;
  Ys := Ys + I*U;
  ScrollBarYl.Position := 50;
  if (Ys>Ye) Then
  Begin
    U := Ye;
    Ye := Ys;
    Ys := U;
  End;
  updateXY;
end;

procedure TfrmGraph.ScrollBarYhChange(Sender: TObject);
Var
  U : Real;
  I : Integer;
begin
  U := (Ye-Ys)/100;
  I := ScrollBarYh.Position - 50;
  Ye := Ye + I*U;
  ScrollBarYh.Position := 50;
  if (Ys>Ye) Then
  Begin
    U := Ye;
    Ye := Ys;
    Ys := U;
  End;
  updateXY;
end;
procedure TfrmGraph.updateXY;
Var
  S,S1 : String;
begin
  Str(Xs:2:2,S);
  Str(Xe:2:2,S1);
  S := '('+S+')' + '----'  + '('+S1+')';
  lblXs.Caption := S;
  Str(Ys:2:2,S);
  Str(Ye:2:2,S1);
  S := '('+S+')' + '----'  + '('+S1+')';
  lblYs.Caption := S;
  Draw;
end;

procedure TfrmGraph.SBGridClick(Sender: TObject);
begin
  Grid := Not Grid;
  Draw;
end;

Const Nx = 10;
Const Ny = 10;
procedure TfrmGraph.drawGrid;
Var
  xg,yg,X,Y : Real;
  i : Integer;
begin
  xg := (Xe-Xs)/Nx;
  yg := (Ye-Ys)/Ny;
  X := Xs;
  Y := Ys;
  For i := 1 To Nx Do
  Begin
    LineC(getPoint(X,Ys),getPoint(X,Ye),clBlue);
    X := X+xg;
  End;
  For i := 1 To Ny Do
  Begin
    LineC(getPoint(Xs,Y),getPoint(Xe,Y),clBlue);
    Y := Y+yg;
  End;

end;

end.
