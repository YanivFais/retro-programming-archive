program graph2;

uses
  Forms,
  Graph in 'Graph.pas' {frmGraph};

{$R *.RES}

begin
  Application.Initialize;
  Application.CreateForm(TfrmGraph, frmGraph);
  Application.Run;
end.
