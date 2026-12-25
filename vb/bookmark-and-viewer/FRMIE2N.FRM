VERSION 5.00
Begin VB.Form frmIe2N 
   Caption         =   "Convert Internet Explorer to Netscape"
   ClientHeight    =   1560
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   4680
   LinkTopic       =   "Form1"
   MDIChild        =   -1  'True
   ScaleHeight     =   1560
   ScaleWidth      =   4680
   Begin VB.CommandButton cmdConvertIe2N 
      Caption         =   "Convert Now"
      Height          =   495
      Left            =   1080
      TabIndex        =   2
      Top             =   840
      Width           =   2175
   End
   Begin VB.TextBox txtNBFile 
      Height          =   285
      Left            =   240
      TabIndex        =   1
      Text            =   "C:\Program Files\Netscape\Users\leapais\BookMark.htm"
      Top             =   480
      Width           =   4335
   End
   Begin VB.Label lblNBFile 
      Caption         =   "Netscape Bookmark File:"
      Height          =   255
      Left            =   240
      TabIndex        =   0
      Top             =   240
      Width           =   1815
   End
End
Attribute VB_Name = "frmIe2N"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
  Dim FileName As String
Private Sub mnuFileConvertIE2N_Click()
  frmIe2N.Show
End Sub

Private Sub cmdConvertIe2N_Click()
 Dim FileNo As Integer
 FileNo = FreeFile
 Open FileName For Output As FileNo
 Print #FileNo, "<!DOCTYPE NETSCAPE-Bookmark-file-1>"
 Print #FileNo, "<!-- This is an automatically generated file."
 Print #FileNo, "It will be read and overwritten."
 Print #FileNo, "Do Not Edit! -->"
 Print #FileNo, "<TITLE>Bookmarks for David Fais</TITLE>"
 Print #FileNo, "<H1>Bookmarks for David Fais</H1>"
 Print #FileNo, "<DL><p>"
 Print #FileNo, "    <DT><H3 FOLDED >Personal Toolbar Folder</H3>"
 Print #FileNo, "<DL><p>"
 Print #FileNo, "<DT><A HREF=""http://guide.netscape.com/?t"" ADD_DATE=""889112363"" LAST_VISIT=""0"" LAST_MODIFIED=""0"">Internet</A>"
 Print #FileNo, "        <DT><H3 ADD_DATE="; 889112363; ">Lookup</H3>"
 Print #FileNo, "       <DL><p>"
 Print #FileNo, "           <DT><A HREF=""http://guide.netscape.com/guide/people.html?t"" ADD_DATE=""889112363"" LAST_VISIT=""0"" LAST_MODIFIED=""0"">People</A>"
 Print #FileNo, "            <DT><A HREF=""http://guide.netscape.com/guide/yellow_pages.html?t"" ADD_DATE=""889112363"" LAST_VISIT=""0"" LAST_MODIFIED=""0"">Yellow Pages</A>"
 Print #FileNo, "        </DL><p>"
 Print #FileNo, "       <DT><H3 ADD_DATE="; 889112363; ">New&Cool</H3>"
 Print #FileNo, "       <DL><p>"
 Print #FileNo, "           <DT><A HREF=""http://guide.netscape.com/guide/whats_new.html?t"" ADD_DATE=""889112363"" LAST_VISIT=""0"" LAST_MODIFIED=""0"">What's New</A>"
 Print #FileNo, "            <DT><A HREF=""http://guide.netscape.com/guide/whats_cool.html?t"" ADD_DATE=""889112363"" LAST_VISIT=""0"" LAST_MODIFIED=""0"">What's Cool</A>"
 Print #FileNo, "        </DL><p>"
 Print #FileNo, "    </DL><p>"
 
 Close FileNo
 frmIe2N.Hide
End Sub

Private Sub Form_Load()
  FileName = "C:\Program Files\Netscape\Users\leapais\BookMark.html"
  txtNBFile.Text = FileName
End Sub
