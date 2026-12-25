unit UnitBest;

interface

uses
  Windows, Messages, SysUtils, Classes, Graphics, Controls, Forms, Dialogs,
  StdCtrls,UnitSnake;

type
  TBestForm = class(TForm)
    LabelName: TLabel;
    LabelScore: TLabel;
    LabelTScores: TLabel;
    ButtonOK: TButton;
    LabelDate: TLabel;
    procedure ButtonOKClick(Sender: TObject);
  private
    { Private declarations }
  public
    { Public declarations }
  end;

var
  BestForm: TBestForm;

implementation

{$R *.DFM}



procedure TBestForm.ButtonOKClick(Sender: TObject);
begin
  Close;
end;


end.
