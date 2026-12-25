VERSION 5.00
Begin VB.Form frmN2Ie 
   Caption         =   "Convert Netscape to IExplorer"
   ClientHeight    =   3195
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   4680
   LinkTopic       =   "FormN2Ie"
   MDIChild        =   -1  'True
   ScaleHeight     =   3195
   ScaleWidth      =   4680
   Begin VB.FileListBox fileFile 
      Height          =   675
      Index           =   20
      Left            =   360
      TabIndex        =   4
      Top             =   2280
      Width           =   2895
   End
   Begin VB.DirListBox dirDirs 
      Height          =   315
      Index           =   4
      Left            =   360
      TabIndex        =   3
      Top             =   1800
      Width           =   2535
   End
   Begin VB.CommandButton cmdConvertIe2N 
      Caption         =   "Convert Now"
      Height          =   495
      Left            =   720
      TabIndex        =   2
      Top             =   960
      Width           =   2175
   End
   Begin VB.TextBox txtNBFile 
      Height          =   285
      Left            =   0
      TabIndex        =   1
      Text            =   "C:\Program Files\Netscape\Users\leapais\BookMark.htm"
      Top             =   480
      Width           =   4335
   End
   Begin VB.Label lblNBFile 
      Caption         =   "Netscape Bookmark File:"
      Height          =   255
      Left            =   120
      TabIndex        =   0
      Top             =   120
      Width           =   1815
   End
End
Attribute VB_Name = "frmN2Ie"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Private Sub File1_Click()

End Sub

Private Sub dirDirs_Change(Index As Integer)

End Sub
