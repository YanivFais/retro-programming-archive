VERSION 5.00
Begin VB.MDIForm frmMain 
   BackColor       =   &H8000000C&
   Caption         =   "Bookmark Converter"
   ClientHeight    =   3270
   ClientLeft      =   165
   ClientTop       =   735
   ClientWidth     =   6825
   LinkTopic       =   "MDIForm1"
   StartUpPosition =   3  'Windows Default
   Begin VB.Menu mnuFile 
      Caption         =   "&File"
      Begin VB.Menu mnuFileConvert 
         Caption         =   "&Convert"
         Begin VB.Menu mnuFileConvertIE2N 
            Caption         =   "IExplorer to Netscape"
         End
         Begin VB.Menu mnuFileConvertN2IE 
            Caption         =   "Netscape To IExplorer"
         End
      End
      Begin VB.Menu mnuFileExit 
         Caption         =   "&Exit"
      End
   End
   Begin VB.Menu mnuHelp 
      Caption         =   "&Help"
      Begin VB.Menu mnuHelpContents 
         Caption         =   "&Contents"
      End
      Begin VB.Menu mnuHelpAbout 
         Caption         =   "&About"
      End
   End
End
Attribute VB_Name = "frmMain"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Private Sub mnuFileConvertIE2N_Click()
  frmIe2N.Show
End Sub

Private Sub mnuFileConvertN2IE_Click()
  frmN2Ie.Show
End Sub

Private Sub mnuFileExit_Click()
  End
End Sub
