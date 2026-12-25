VERSION 5.00
Begin VB.MDIForm frmMDI 
   BackColor       =   &H8000000C&
   Caption         =   "MDI Parent"
   ClientHeight    =   3195
   ClientLeft      =   2400
   ClientTop       =   2820
   ClientWidth     =   4680
   LinkTopic       =   "MDIForm1"
   Begin VB.Menu mnuFile 
      Caption         =   "&File"
      Begin VB.Menu mnuFileNew 
         Caption         =   "&Mew Form"
      End
   End
   Begin VB.Menu mnuWindow 
      Caption         =   "&Window"
      Begin VB.Menu mnuWindowTile 
         Caption         =   "&Tile"
      End
      Begin VB.Menu mnuWindowCascade 
         Caption         =   "&Cascade"
      End
   End
   Begin VB.Menu mnuHelp 
      Caption         =   "&Help"
      Begin VB.Menu mnuAbout 
         Caption         =   "&About"
      End
   End
End
Attribute VB_Name = "frmMDI"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False

Private Sub mnuAbout_Click()
  frmAbout.Show vbModal
End Sub

Private Sub mnuFileNew_Click()
  Static A As Integer
  Dim frm As New frmChild
  A = A + 1
  frm.Caption = "MDI Child" & A
  frm.Show
End Sub

Private Sub mnuWindowCascade_Click()
   frmMDI.Arrange (vbCascade)
End Sub

Private Sub mnuWindowTile_Click()
   frmMDI.Arrange (vbTileHorizontal)
End Sub
