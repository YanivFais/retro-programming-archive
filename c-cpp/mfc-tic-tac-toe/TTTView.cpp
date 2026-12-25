// TTTView.cpp : implementation of the CTTTView class
//

#include "stdafx.h"
#include "TTT.h"

#include "TTTDoc.h"
#include "TTTView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTTTView

IMPLEMENT_DYNCREATE(CTTTView, CView)

BEGIN_MESSAGE_MAP(CTTTView, CView)
	//{{AFX_MSG_MAP(CTTTView)
	ON_WM_LBUTTONDOWN()
	ON_COMMAND(ID_EDIT_PLAYER1, OnEditPlayer1)
	ON_COMMAND(ID_EDIT_PLAYER2, OnEditPlayer2)
	ON_COMMAND(ID_EDIT_WB_O, OnEditWbO)
	ON_COMMAND(ID_EDIT_WB_X, OnEditWbX)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PLAYER1, OnUpdateEditPlayer1)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PLAYER2, OnUpdateEditPlayer2)
	ON_UPDATE_COMMAND_UI(ID_EDIT_WB_O, OnUpdateEditWbO)
	ON_UPDATE_COMMAND_UI(ID_EDIT_WB_X, OnUpdateEditWbX)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTTTView construction/destruction

CTTTView::CTTTView()
{
	// TODO: add construction code here

}

CTTTView::~CTTTView()
{
}

BOOL CTTTView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs
	return CView::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// CTTTView drawing

void CTTTView::OnDraw(CDC* pDC)
{
	CTTTDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	// TODO: add draw code for native data here
	pDC->MoveTo(100,0);
	pDC->LineTo(100,300);
	pDC->MoveTo(200,0);
	pDC->LineTo(200,300);
	pDC->MoveTo(0,100);
	pDC->LineTo(300,100);
	pDC->MoveTo(0,200);
	pDC->LineTo(300,200);
    for (int y=0;y<3;y++)
		for (int x=0;x<3;x++) {
			int r=(*pDoc).GetYX(x,y);
		    if (r==TpO) pDC->Ellipse(x*100,y*100,(x+1)*100,(y+1)*100);
			if (r==TpX) {
				pDC->MoveTo((x)*100,(y)*100);
				pDC->LineTo((x+1)*100,(y+1)*100);
				pDC->MoveTo((x+1)*100,(y)*100);
				pDC->LineTo((x)*100,(y+1)*100);
			}
	   }

}

/////////////////////////////////////////////////////////////////////////////
// CTTTView diagnostics

#ifdef _DEBUG
void CTTTView::AssertValid() const
{
	CView::AssertValid();
}

void CTTTView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CTTTDoc* CTTTView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CTTTDoc)));
	return (CTTTDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CTTTView message handlers


void CTTTView::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	if (int r=GetDocument()->Play(point)!=TpN) {
		r++;
		CRect lpRect(0,0,300,300);
		InvalidateRect(lpRect);
	}
	CView::OnLButtonDown(nFlags, point);
}

void CTTTView::OnEditPlayer1() 
{
	// TODO: Add your command handler code here
	GetDocument()->SetNP(1);

}

void CTTTView::OnEditPlayer2() 
{
	// TODO: Add your command handler code here
	GetDocument()->SetNP(2);
	
}

void CTTTView::OnEditWbO() 
{
	// TODO: Add your command handler code here
	GetDocument()->SetWB(TpO);
}

void CTTTView::OnEditWbX() 
{
	// TODO: Add your command handler code here
	GetDocument()->SetWB(TpX);
}

void CTTTView::OnUpdateEditPlayer1(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	pCmdUI->Enable(!NP);

}

void CTTTView::OnUpdateEditPlayer2(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	pCmdUI->Enable(NP);
}

void CTTTView::OnUpdateEditWbO(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	pCmdUI->Enable(!WhB);
}

void CTTTView::OnUpdateEditWbX(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	pCmdUI->Enable(WhB);
	
}
