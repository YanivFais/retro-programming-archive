unit UnitLose;

interface

uses
  Windows, Messages, SysUtils, Classes, Graphics, Controls, Forms, Dialogs,
  StdCtrls;

type
  TLoseForm = class(TForm)
    Label1: TLabel;
    LabelScore: TLabel;
    LabelPts: TLabel;
    ButtonOK: TButton;
    procedure ButtonOKClick(Sender: TObject);
  private
    { Private declarations }
  public
    { Public declarations }
    Procedure Go(Var P:LongInt);
  end;

var
  LoseForm: TLoseForm;

implementation

{$R *.DFM}
Procedure TLoseForm.Go(Var P:LongInt);
Begin
  LabelPts.Caption := IntToStr(P);
  Show;
End;

procedure TLoseForm.ButtonOKClick(Sender: TObject);
begin
  Close;
  
end;

end.
