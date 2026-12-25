unit MatrixUnit;

interface

uses
  Windows, Messages, SysUtils, Classes, Graphics, Controls, Forms, Dialogs,
  Grids, StdCtrls;

const
  n = 5;
  m = 5;

type
  TMatrix = Array [1..m,1..n] of Real;
  TRow = Array [1..n] of Real;
  TfrmMatrix = class(TForm)
    Button1: TButton;
    procedure Button1Click(Sender: TObject);
  private
    { Private declarations }
        procedure replace(Var Mx:TMatrix;rf,rt:Byte);
        procedure divRow(Var Mx:TMatrix;p,r:Byte);
        procedure subRow(Var Mx:TMatrix;p,r:Byte);
        function  nonZero(Var Mx:TMatrix;p,r:Byte):Byte;
        procedure updateM(Var Mx:TMatrix);
  public
    { Public declarations }
  end;

var
  frmMatrix: TfrmMatrix;

implementation

{$R *.DFM}

procedure TfrmMatrix.replace(Var Mx:TMatrix;rf,rt:Byte);
var
  r : TRow;
  i : byte;
begin
  for i:= 1 to n do
  begin
    r[i] := Mx[rt,i];
    Mx[rt,i] := Mx[rf,i];
    Mx[rf,i] := r[i];
  end;
end;
procedure TfrmMatrix.divRow(Var Mx:TMatrix;p,r:Byte);
var
  i : byte;
begin
  for i := n downto p do Mx[r,i] := Mx[r,i] / Mx[r,p];
end;
procedure TfrmMatrix.subRow(Var Mx:TMatrix;p,r:Byte);
var
  j,i : byte;
  t : real;
begin
  for j := 1 to m do
    if j<>r then
    begin
      t := Mx[j,p]/Mx[r,p];
      for i := 1 to n do
      begin
        Mx[j,i] := Mx[j,i]-t*Mx[r,i];
      end;
    end;
end;
function TfrmMatrix.nonZero(Var Mx:TMatrix;p,r:Byte):Byte;
var
  i,nz : byte;
begin
  nz := 0;
  i := r+1;
  repeat
    if (Mx[i,p]<>0)and(nz=0) then nz := i;
    inc(i);
  until (i>m)or(nz<>0);
  nonzero := nz;
end;
procedure TfrmMatrix.updateM(Var Mx:TMatrix);
const k=10;
begin
  Mx[1,1]:=1;Mx[1,2]:=0;Mx[1,3]:=1;Mx[1,4]:=1;Mx[1,5]:=3;
  Mx[2,1]:=2;Mx[2,2]:=1;Mx[2,3]:=-1;Mx[2,4]:=1;Mx[2,5]:=2;
  Mx[3,1]:=5;Mx[3,2]:=4;Mx[3,3]:=0;Mx[3,4]:=-2;Mx[3,5]:=1;
  Mx[4,1]:=1;Mx[4,2]:=-1;Mx[4,3]:=0;Mx[4,4]:=0;Mx[4,5]:=2;
  Mx[5,1]:=0;Mx[5,2]:=1;Mx[5,3]:=2;Mx[5,4]:=-1;Mx[5,5]:=-1;
{  Mx[1,1]:=5-k;Mx[1,2]:=-2;Mx[1,3]:=-1;
  Mx[2,1]:=-2;Mx[2,2]:=2-k;Mx[2,3]:=-2;
  Mx[3,1]:=-1;Mx[3,2]:=-2;Mx[3,3]:=5-k;}
{  Mx[1,1]:=2;Mx[1,2]:=-2;Mx[1,3]:=3;Mx[1,4]:=6;Mx[1,5]:=5;
  Mx[2,1]:=-4;Mx[2,2]:=5;Mx[2,3]:=-7;Mx[2,4]:=-3;Mx[2,5]:=8;
  Mx[3,1]:=8;Mx[3,2]:=-9;Mx[3,3]:=13;Mx[3,4]:=15;Mx[3,5]:=2;
  Mx[4,1]:=10;Mx[4,2]:=-12;Mx[4,3]:=17;Mx[4,4]:=12;Mx[4,5]:=-11;
  Mx[5,1]:=-6;Mx[5,2]:=7;Mx[5,3]:=-10;Mx[5,4]:=-9;Mx[5,5]:=3;
  Mx[6,1]:=-14;Mx[6,2]:=17;Mx[6,3]:=-24;Mx[6,4]:=-15;Mx[6,5]:=19;
{  Mx[1,1]:=2;Mx[1,2]:=1;Mx[1,3]:=4;Mx[1,4]:=1;
  Mx[2,1]:=3;Mx[2,2]:=2;Mx[2,3]:=-1;Mx[2,4]:=-6;
  Mx[3,1]:=7;Mx[3,2]:=4;Mx[3,3]:=6;Mx[3,4]:=-5;
  Mx[4,1]:=1;Mx[4,2]:=0;Mx[4,3]:=8;Mx[4,4]:=7;}
{  Mx[1,1]:=2;Mx[1,2]:=-5;Mx[1,3]:=4;Mx[1,4]:=3;
  Mx[2,1]:=3;Mx[2,2]:=-4;Mx[2,3]:=7;Mx[2,4]:=5;
  Mx[3,1]:=4;Mx[3,2]:=-9;Mx[3,3]:=8;Mx[3,4]:=5;
  Mx[4,1]:=-3;Mx[4,2]:=2;Mx[4,3]:=5;Mx[4,4]:=3;}
end;

procedure TfrmMatrix.Button1Click(Sender: TObject);
Var
  Mx : TMatrix;
  k,p,r : byte;
begin
  UpdateM(Mx);
  p:=1;
  r:=0;
  for k := 1 to m do
  begin
    r:=nonZero(Mx,p,r);
    if r<>0 then
    begin
      replace(Mx,r,k);
      r := k;
      divRow(Mx,p,r);
      subRow(Mx,p,r);
    end;  
    r := p;
    inc(p);
  end;

end;

end.
