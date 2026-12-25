program Tanks;

uses
  Forms,
  TankUnit in 'TankUnit.pas' {frmTank};

{$R *.RES}

begin
  Application.Initialize;
  Application.CreateForm(TfrmTank, frmTank);
  Application.Run;
end.
