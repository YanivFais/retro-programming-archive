unit pal;

interface

uses
  Windows, Messages, SysUtils, Classes, Graphics, Controls, Forms, Dialogs,
  ExtCtrls, StdCtrls, Buttons, ExtDlgs;

type
  TForm1 = class(TForm)
    Image1: TImage;
    SpeedButton1: TSpeedButton;
    btnTransform: TSpeedButton;
    ListBox: TListBox;
    btnAdd: TButton;
    OpenPictureDialog: TOpenPictureDialog;
    lblNumColors: TLabel;
    btnSub: TButton;
    lblInfo: TLabel;
    SaveDialog: TSaveDialog;
    function CountColors : Integer;
    procedure SpeedButton1Click(Sender: TObject);
    procedure btnTransformClick(Sender: TObject);
    procedure btnAddClick(Sender: TObject);
    procedure SetPal;
    procedure btnSubClick(Sender: TObject);
    procedure ItemSelected(Sender: TObject);
    function backPos(Sub : Char;S : String) : Integer;
  private
    { Private declarations }
  public
    { Public declarations }
    NewPal : Array [0..255] Of TColor;
    CColor : Integer;
  end;

var
  Form1: TForm1;

implementation

{$R *.DFM}

function TForm1.CountColors : Integer;
var
  x,y,c,add : integer;
  TmpColor : TColor;
  found : Boolean;
begin
  add := 0;
  For y := 0 To Image1.Height Do
    For x := 0 To Image1.Width Do
    Begin
      tmpColor := Image1.Canvas.Pixels[x,y];
      c := 0;
      found := false;
      while ((c<CColor)And(Not Found)) Do
      Begin
        If NewPal[c]=tmpColor Then found:=True;
        Inc(c);
      End;
      If Not Found Then
      Begin
        Inc(CColor);
        Inc(add);
        NewPal[CColor-1] := tmpColor;
      End;
    End;
  CountColors := Add;
end;

procedure TForm1.SpeedButton1Click(Sender: TObject);
Var
  F : TextFile;
  i : Integer;
  R,G,B : Byte;
  a1,a2 : Integer;
begin
  SaveDialog.DefaultExt := '.Pal';
  If SaveDialog.Execute=True Then
  Begin
    AssignFile(F,SaveDialog.FileName);
    ReWrite(F);
    WriteLn(F,'JASC-PAL');
    WriteLn(F,'0100');
    WriteLn(F,'256');
    For i := 0 To 255 Do
    Begin
      a1 := NewPal[i] Div $100;
      a2 := NewPal[i] Mod $100;
      B :=Lo(a2);
      G :=Hi(a1);
      R :=Lo(a1);
      WriteLn(F,R,' ',G,' ',B);
    End;
    CloseFile(F);
  End;
end;

procedure TForm1.SetPal;
Var
  a1,a2,i : Integer;
  plog : PLogPalette;
  hpal : HPALETTE;
  R,G,B : Byte;
begin
  plog := nil;
  try
    GetMem(plog,sizeof(TLogPalette)+sizeof(TPaletteEntry)*255);
    plog.palVersion := $300;
    plog.palNumEntries := 256;
    for i := 0 to 255 do
    begin
      a1 := NewPal[i] Div $100;
      a2 := NewPal[i] Mod $100;
      R :=Lo(a2);
      B :=Hi(a1);
      G :=Lo(a1);
      plog.palPalEntry[i].peRed   := R;
      plog.palPalEntry[i].peGreen := G;
      plog.palPalEntry[i].peBlue  := B;
    end;
    hpal := CreatePalette(plog^);
    if hpal<>0 Then Image1.Picture.Bitmap.Palette := hpal;
  finally
    FreeMem(plog);
  end;
end;

procedure TForm1.btnTransformClick(Sender: TObject);
var
  i : Integer;
  S,S1,Sext : String;
begin
  For i := 0 to ListBox.Items.Count - 1 Do
  Begin
    S := ListBox.Items.Strings[i];
    Delete(S,backPos(' ',S),10);
    Image1.Picture.LoadFromFile(S);
    SetPal;
    S1 := S;
    Sext := S;
    Delete(Sext,1,Pos('.',Sext));
    Delete(S1,Pos('.',S1),100);
    Image1.Picture.SaveToFile(S1+'N.'+Sext);
  End;

  MessageDlg('saved images',mtConfirmation,[mbOK],0);
end;

procedure TForm1.btnAddClick(Sender: TObject);
Var
  i : Integer;
  s : String;
begin
  If OpenPictureDialog.Execute<>false Then
  Begin
    Image1.Picture.LoadFromFile(OpenPictureDialog.FileName);
    i := CountColors;
    Str(i,S);
    S := OpenPictureDialog.FileName +' '+s;
    ListBox.Items.Add(S);
    Str(CColor,S);
    lblNumColors.Caption := 'Total Colors Used '+ S;
    ItemSelected(Sender);
  End;
end;

procedure TForm1.btnSubClick(Sender: TObject);
var
  i,j,Code : Integer;
  S : String;
begin
  j := -1;
  For i := 0 to ListBox.Items.Count - 1 Do
    If ListBox.Selected[i] Then j := i;
  If j<>-1 Then
  Begin
    S := ListBox.Items.Strings[j];
    Delete(S,1,backPos(' ',S));
    Val(S,i,Code);
    Dec(CColor,i);
    ListBox.Items.Delete(j);
    lblNumColors.Caption := 'Total Colors Used '+ S;
    ItemSelected(Sender);
  End;
end;

procedure TForm1.ItemSelected(Sender: TObject);
var
  i,j,Code : Integer;
  S,Sy,Sx,Sc : String;
begin
  j := -1;
  For i := 0 to ListBox.Items.Count - 1 Do
    If ListBox.Selected[i] Then j := i;
  If j<>-1 Then
  Begin
    S := ListBox.Items.Strings[j];
    Sc := S;
    Delete(S,backPos(' ',S),10);
    Image1.Picture.LoadFromFile(S);
    Str(Image1.Picture.Height,Sy);
    Str(Image1.Picture.Width,Sx);
    Delete(Sc,1,backPos(' ',Sc));
    lblInfo.Caption := S+' '+Sy+'x'+Sx+' Colors:'+Sc;
  End;
end;

function TForm1.backPos(Sub : Char;S : String) : Integer;
var
  i : Byte;
  found : boolean;
begin
  found := false;
  i := Length(S)+1;
  repeat
    Dec(i);
    If S[i] = Sub then found := true;
  Until (i=0)Or(found);
  if found then backPos := i else backpos := -1;
end;

end.
