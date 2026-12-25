unit EndGame;

interface

uses
  Windows, Messages, SysUtils, Classes, Graphics, Controls, Forms, Dialogs,
  StdCtrls;

type
  TfrmEndGame = class(TForm)
    btnQuit: TButton;
    btnNo: TButton;
    btnYes: TButton;
    procedure btnYesClick(Sender: TObject);
    procedure btnNoClick(Sender: TObject);
    procedure btnQuitClick(Sender: TObject);
  private
    { Private declarations }
  public
    { Public declarations }
    Result : Byte;
  end;

var
  frmEndGame: TfrmEndGame;

implementation

procedure TfrmEndGame.btnYesClick(Sender: TObject);
begin
  Result := 1;
end;

procedure TfrmEndGame.btnNoClick(Sender: TObject);
begin
  Result := 2;
end;

procedure TfrmEndGame.btnQuitClick(Sender: TObject);
begin
  Result := 3;
end;
{$R *.DFM}

end.
