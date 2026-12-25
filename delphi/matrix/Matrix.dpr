program Matrix;

uses
  Forms,
  MatrixUnit in 'MatrixUnit.pas' {frmMatrix};

{$R *.RES}

begin
  Application.Initialize;
  Application.CreateForm(TfrmMatrix, frmMatrix);
  Application.Run;
end.
