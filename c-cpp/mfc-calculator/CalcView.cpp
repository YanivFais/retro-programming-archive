// CalcView.cpp : implementation of the CCalcView class
//

#include "stdafx.h"
#include "Calc.h"

#include "CalcDoc.h"
#include "CalcView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCalcView

IMPLEMENT_DYNCREATE(CCalcView, CFormView)

BEGIN_MESSAGE_MAP(CCalcView, CFormView)
	//{{AFX_MSG_MAP(CCalcView)
	ON_BN_CLICKED(IDC_BUTTON_CALC, OnButtonCalc)
	//}}AFX_MSG_MAP
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CFormView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CFormView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CFormView::OnFilePrintPreview)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCalcView construction/destruction

CCalcView::CCalcView()
	: CFormView(CCalcView::IDD)
{
	//{{AFX_DATA_INIT(CCalcView)
	m_text = _T("");
	m_Result = _T("");
	//}}AFX_DATA_INIT
	// TODO: add construction code here

}

CCalcView::~CCalcView()
{
}

void CCalcView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCalcView)
	DDX_Text(pDX, IDC_EDIT, m_text);
	DDX_Text(pDX, IDC_RESULT, m_Result);
	//}}AFX_DATA_MAP
}

BOOL CCalcView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CFormView::PreCreateWindow(cs);
}

void CCalcView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	ResizeParentToFit();
	this->m_Result = "Result:";
}

/////////////////////////////////////////////////////////////////////////////
// CCalcView printing

BOOL CCalcView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CCalcView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CCalcView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

void CCalcView::OnPrint(CDC* pDC, CPrintInfo* /*pInfo*/)
{
	// TODO: add customized printing code here
}

/////////////////////////////////////////////////////////////////////////////
// CCalcView diagnostics

#ifdef _DEBUG
void CCalcView::AssertValid() const
{
	CFormView::AssertValid();
}

void CCalcView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

CCalcDoc* CCalcView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CCalcDoc)));
	return (CCalcDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CCalcView message handlers

#include "calcFormula.h"

void CCalcView::OnButtonCalc() 
{
  char * input = this->m_text.GetBuffer(100);

  CCalcDoc* pDoc = GetDocument();
  UpdateData(TRUE);
  if (input!=NULL) 
  {
	pDoc->calculator.setData(input);
	CString result = pDoc->calculator.calculate();
	TRACE(result.GetBuffer(0));
	TRACE("\n");
	this->m_Result = (result);
//	delete(result);
    this->UpdateData(FALSE);
	this->Invalidate();
  }
}


