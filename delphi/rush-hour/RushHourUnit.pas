unit RushHourUnit;

interface


uses
  Windows, Messages, SysUtils, Classes, Graphics, Controls, Forms, Dialogs,
  ExtCtrls, StdCtrls;
Const
  MUp = 1;
  MLeft = 2;
  MRight = 3;
  MDown = 4;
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
    ShapeAll: TShape;
    RadioButton1: TRadioButton;
    Label1: TLabel;
    Label2: TLabel;
    Label3: TLabel;
    Label4: TLabel;
    Label5: TLabel;
    Label6: TLabel;
    Label7: TLabel;
    StaticText1: TStaticText;
   procedure CreateForm(Sender: TObject);
    procedure MouseClick1(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick2(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick3(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick4(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick5(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick6(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick7(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick8(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick9(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick10(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick11(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick12(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick13(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick14(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick15(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick16(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick17(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick18(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick19(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick20(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick21(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick22(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick23(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick24(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick25(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick26(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick27(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick28(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick29(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick30(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick31(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick32(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick33(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick34(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick35(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure MouseClick36(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
  private
    { Private declarations }
    Colors : Array [0..15] Of LongInt;
    TT : Array [1..6,1..6] Of ^TShape;
    B : Array [1..6,1..6] Of Byte;
    FS : TMemoryStream;
    procedure MouseClick(i:Byte;Button:TMouseButton);
    procedure DrawScreen;
    procedure Init;
    procedure LoadFile(const FName : String);
  public
    { Public declarations }
  end;

var
  MainForm: TMainForm;

implementation
Function Int2Str(I : LongInt) : String;
Var S : String;
Begin
  Str(I,S);
  Int2Str := S;
End;
procedure TMainForm.MouseClick(i:Byte;Button:TMouseButton);
Var
  y,x,j,x1,y1,x2,y2 : Byte;
  r : Boolean;
begin
  y := (i-1) Div 6  +1;
  x := (i-1) Mod 6  +1 ;
  j := 0;
  If (Button=mbLeft) Then
  Begin
    If ((x>1)And(B[y,x-1]=B[y,x]))Or((x<6)And(B[y,x+1]=B[y,x])) Then j := MLeft;
    If ((y>1)And(B[y-1,x]=B[y,x]))Or((y<6)And(B[y+1,x]=B[y,x])) Then j := MUp;
  End;
  If (Button=mbRight) Then
  Begin
    If ((x<6)And(B[y,x+1]=B[y,x]))Or((x>1)And(B[y,x-1]=B[y,x])) Then j := MRight;
    If ((y<6)And(B[y+1,x]=B[y,x]))Or((y>1)And(B[y-1,x]=B[y,x])) Then j := MDown;
  End;
  y1 := y;
  x1 := x;
  y2 := y;
  x2 := x;
  r := False;
  Case j Of
    MUp    : Begin
              While (y1>0)And(B[y1,x]=B[y,x]) Do Dec(y1);
              While (y2<7)And(B[y2,x]=B[y,x]) Do Inc(y2);
              If (y1>0)And(B[y1,x]=0) Then r := True;
              Dec(y2);
            End;
    MDown  : Begin
              While (y1<6)And(B[y1,x]=B[y,x]) Do Inc(y1);
              While (y2>0)And(B[y2,x]=B[y,x]) Do Dec(y2);
              If (y1<7)And(B[y1,x]=0) Then r := True;
              Inc(y2);
            End;
    MLeft  : Begin
              While (x1>0)And(B[y,x1]=B[y,x]) Do Dec(x1);
              While (x2<7)And(B[y,x2]=B[y,x]) Do Inc(x2);
              If (x1>0)And(B[y,x1]=0) Then r := True;
              Dec(x2);
            End;
    MRight : Begin
              While (x1<6)And(B[y,x1]=B[y,x]) Do Inc(x1);
              While (x2>0)And(B[y,x2]=B[y,x]) Do Dec(x2);
              If (x1<7)And(B[y,x1]=0) Then r := True;
              Inc(x2);
            End;
  End;
  RadioButton1.Checked := r;
  Label1.Caption := 'x='+Int2Str(x);
  Label2.Caption := 'y='+Int2Str(y);
  Label3.Caption := 'x1='+Int2Str(x1);
  Label4.Caption := 'y1='+Int2Str(y1);
  Label5.Caption := 'j='+Int2Str(j);
  Label6.Caption := 'x2='+Int2Str(x2);
  Label7.Caption := 'y2='+Int2Str(y2);

  If r Then
  Begin
    B[y1,x1] := B[y2,x2];
    B[y2,x2] := 0;
    DrawScreen;
  End;  
end;
procedure TMainForm.DrawScreen;
Var
  x,y : Byte;
Begin
  for y:=1 to 6 do
    for x:=1 to 6 do
    begin
      If B[y,x]=0 Then
      Begin
        TT[y,x].Width := 40;
        TT[y,x].Height := 40;
        TT[y,x].Left := 5+x*50;
        TT[y,x].Top := 5+y*50;
      End
      Else
      Begin
        If ((y>1)And(B[y-1,x]=B[y,x]))Or((y<6)And(B[y+1,x]=B[y,x]))
          Then Begin
                 TT[y,x].Top := y*50;
                 TT[y,x].Height := 50;
               End
          Else Begin
                 TT[y,x].Top := 5+y*50;
                 TT[y,x].Height := 40;
               End;
      If ((x>1)And(B[y,x-1]=B[y,x]))Or((x<6)And(B[y,x+1]=B[y,x]))
        Then Begin
               TT[y,x].Left := x*50;
               TT[y,x].Width := 50;
             End
        Else Begin
               TT[y,x].left := 5+x*50;
               TT[y,x].Width := 40;
             End;
      End;
      TT[y,x].Brush.Color := Colors[B[y,x]];
    End;
End;
procedure TMainForm.LoadFile(const FName : String);
Var
  x,y : Byte;
begin
  FS := TMemoryStream.Create;
  Fs.LoadFromFile(FName);
  Fs.ReadBuffer(B,36);
  FS.Clear;
  for y:=1 to 6 do
    for x:=1 to 6 do
      Dec(B[y,x],48);
{  B[1,1]:=1;B[1,2]:=1;B[1,3]:=0;B[1,4]:=0;B[1,5]:=0;B[1,6]:=2;
  B[2,1]:=3;B[2,2]:=0;B[2,3]:=0;B[2,4]:=4;B[2,5]:=0;B[2,6]:=2;
  B[3,1]:=3;B[3,2]:=5;B[3,3]:=5;B[3,4]:=4;B[3,5]:=0;B[3,6]:=2;
  B[4,1]:=3;B[4,2]:=0;B[4,3]:=0;B[4,4]:=4;B[4,5]:=0;B[4,6]:=0;
  B[5,1]:=6;B[5,2]:=0;B[5,3]:=0;B[5,4]:=0;B[5,5]:=7;B[5,6]:=7;
  B[6,1]:=6;B[6,2]:=0;B[6,3]:=8;B[6,4]:=8;B[6,5]:=8;B[6,6]:=0;}
End;
procedure TMainForm.Init;
begin
  Width := 50*9;
  Height := 50*8;
  Colors[0] := clGray;
  Colors[1] := clGreen;
  Colors[2] := clYellow;
  Colors[3] := clPurple;
  Colors[4] := clBlue;
  Colors[5] := clRed;
  Colors[6] := clMaroon;
  Colors[7] := clAqua;
  Colors[8] := clOlive;
  LoadFile('1.rhg');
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
  ShapeAll.Top:=50;
  ShapeAll.Left:=50;
  ShapeAll.Width:=50*7;
  ShapeAll.Height:=50*6;
  DrawScreen;
end;

{$R *.DFM}

procedure TMainForm.CreateForm(Sender: TObject);
begin
  init;
end;

procedure TMainForm.MouseClick1(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(1,Button);
end;
procedure TMainForm.MouseClick2(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(2,Button);
end;
procedure TMainForm.MouseClick3(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(3,Button);
end;
procedure TMainForm.MouseClick4(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(4,Button);
end;
procedure TMainForm.MouseClick5(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(5,Button);
end;
procedure TMainForm.MouseClick6(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(6,Button);
end;
procedure TMainForm.MouseClick7(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(7,Button);
end;
procedure TMainForm.MouseClick8(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(8,Button);
end;
procedure TMainForm.MouseClick9(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(9,Button);
end;
procedure TMainForm.MouseClick10(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(10,Button);
end;
procedure TMainForm.MouseClick11(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(11,Button);
end;
procedure TMainForm.MouseClick12(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(12,Button);
end;
procedure TMainForm.MouseClick13(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(13,Button);
end;
procedure TMainForm.MouseClick14(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(14,Button);
end;
procedure TMainForm.MouseClick15(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(15,Button);
end;
procedure TMainForm.MouseClick16(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(16,Button);
end;
procedure TMainForm.MouseClick17(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(17,Button);
end;
procedure TMainForm.MouseClick18(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(18,Button);
end;
procedure TMainForm.MouseClick19(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(19,Button);
end;
procedure TMainForm.MouseClick20(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(20,Button);
end;
procedure TMainForm.MouseClick21(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(21,Button);
end;
procedure TMainForm.MouseClick22(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(22,Button);
end;
procedure TMainForm.MouseClick23(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(23,Button);
end;
procedure TMainForm.MouseClick24(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(24,Button);
end;
procedure TMainForm.MouseClick25(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(25,Button);
end;
procedure TMainForm.MouseClick26(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(26,Button);
end;
procedure TMainForm.MouseClick27(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(27,Button);
end;
procedure TMainForm.MouseClick28(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(28,Button);
end;
procedure TMainForm.MouseClick29(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(29,Button);
end;
procedure TMainForm.MouseClick30(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(30,Button);
end;
procedure TMainForm.MouseClick31(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(31,Button);
end;
procedure TMainForm.MouseClick32(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(32,Button);
end;
procedure TMainForm.MouseClick33(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(33,Button);
end;
procedure TMainForm.MouseClick34(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(34,Button);
end;
procedure TMainForm.MouseClick35(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(35,Button);
end;
procedure TMainForm.MouseClick36(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
begin
  MouseClick(36,Button);
end;

end.
