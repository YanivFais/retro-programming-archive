unit RushHourUnit_;

interface

uses
  Windows, Messages, SysUtils, Classes, Graphics, Controls, Forms, Dialogs,
  ExtCtrls;

type
  TMainForm = class(TForm)
    Shape1: TShape;
    Shape2: TShape;
    Shape3: TShape;
    Shape4: TShape;
    Shape5: TShape;
    Shape6: TShape;
    Shape7: TShape;
    Shape8: TShape;
    Shape9: TShape;
    Shape10: TShape;
    Shape11: TShape;
    Shape12: TShape;
    Shape13: TShape;
    Shape14: TShape;
    Shape15: TShape;
    Shape16: TShape;
    Shape17: TShape;
    Shape18: TShape;
    Shape19: TShape;
    Shape20: TShape;
    Shape21: TShape;
    Shape22: TShape;
    Shape23: TShape;
    Shape24: TShape;
    Shape25: TShape;
    Shape26: TShape;
    Shape27: TShape;
    Shape28: TShape;
    Shape29: TShape;
    Shape30: TShape;
    Shape31: TShape;
    Shape32: TShape;
    Shape33: TShape;
    Shape34: TShape;
    Shape35: TShape;
    Shape36: TShape;
{  B[1,1]:=1;B[1,2]:=1;B[1,3]:=0;B[1,4]:=0;B[1,5]:=0;B[1,6]:=2;
  B[2,1]:=3;B[2,2]:=0;B[2,3]:=0;B[2,4]:=4;B[2,5]:=0;B[2,6]:=2;
  B[3,1]:=3;B[3,2]:=5;B[3,3]:=5;B[3,4]:=4;B[3,5]:=0;B[3,6]:=2;
  B[4,1]:=3;B[4,2]:=0;B[4,3]:=0;B[4,4]:=4;B[4,5]:=0;B[4,6]:=0;
  B[5,1]:=6;B[5,2]:=0;B[5,3]:=0;B[5,4]:=0;B[5,5]:=7;B[5,6]:=7;
  B[6,1]:=6;B[6,2]:=0;B[6,3]:=8;B[6,4]:=8;B[6,5]:=8;B[6,6]:=0;}
   procedure CreateForm(Sender: TObject);
  private
    TT : Array [1..6,1..6] Of ^TShape;
    B : Array [1..6,1..6] Of Byte;
    { Private declarations }
    procedure init;
    procedure LoadFile(FName : String);
  public
{    FS : TFileStream;}
    { Public declarations }
  end;

var
  MainForm: TMainForm;

implementation
procedure TMainForm.LoadFile(FName : String);
{Var
  FS : TFileStream;}
begin
{  FS.Create('1.rhg',fmOpenRead);
  FS.Read(B,36);
  FS.Free;}
End;
procedure TMainForm.init;
var
  x,y : Byte;
begin
  TT[1,1] := @Shape1;TT[1,2] := @Shape2;TT[1,3] := @Shape3;
  TT[1,4] := @Shape4;TT[1,5] := @Shape5;TT[1,6] := @Shape6;
  TT[2,1] := @Shape7;TT[2,2] := @Shape8;TT[2,3] := @Shape9;
  TT[2,4] := @Shape10;TT[2,5] := @Shape11;TT[2,6] := @Shape12;
  TT[3,1] := @Shape13;TT[3,2] := @Shape14;TT[3,3] := @Shape15;
  TT[3,4] := @Shape16;TT[3,5] := @Shape17;TT[3,6] := @Shape18;
  TT[4,1] := @Shape19;TT[4,2] := @Shape20;TT[4,3] := @Shape21;
  TT[4,4] := @Shape22;TT[4,5] := @Shape23;TT[4,6] := @Shape24;
  TT[5,1] := @Shape25;TT[5,2] := @Shape26;TT[5,3] := @Shape27;
  TT[5,4] := @Shape28;TT[5,5] := @Shape29;TT[5,6] := @Shape30;
  TT[6,1] := @Shape31;TT[6,2] := @Shape32;TT[6,3] := @Shape33;
  TT[6,4] := @Shape34;TT[6,5] := @Shape35;TT[6,6] := @Shape36;
  for y:=1 to 6 do
    for x:=1 to 6 do
    begin
      TT[y,x].Top := y*50;
      TT[y,x].left := x*50;
    End;
{  FS.Create('c:\My Documents\RushHour\1.rhg',fmOpenRead);
  FS.Read(B,36);
  FS.Free;}
{  LoadFile('1.rhg');}
end;

{$R *.DFM}

procedure TMainForm.CreateForm(Sender: TObject);
begin
  init;
end;

end.
