// CalcDoc.cpp : implementation of the CCalcDoc class
//

#include "stdafx.h"
#include "Calc.h"

#include "CalcDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCalcDoc

IMPLEMENT_DYNCREATE(CCalcDoc, CDocument)

BEGIN_MESSAGE_MAP(CCalcDoc, CDocument)
	//{{AFX_MSG_MAP(CCalcDoc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCalcDoc construction/destruction

CCalcDoc::CCalcDoc()
{
	// TODO: add one-time construction code here
#ifdef _DEBUG
	afxDump.SetDepth(1);
#endif
}

CCalcDoc::~CCalcDoc()
{
}

BOOL CCalcDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CCalcDoc serialization

void CCalcDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}

/////////////////////////////////////////////////////////////////////////////
// CCalcDoc diagnostics

#ifdef _DEBUG
void CCalcDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CCalcDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
	dc << "\n" << calculator << "\n";
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CCalcDoc commands
