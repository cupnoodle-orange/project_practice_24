#include "pch.h"
#include "framework.h"
#include "MFCApplication5.h"
#include "ChildView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


CChildView::CChildView()
{
    m_bDrawing = FALSE;
}

CChildView::~CChildView()
{
}

BEGIN_MESSAGE_MAP(CChildView, CWnd)
    ON_WM_PAINT()
    ON_WM_LBUTTONDOWN()
    ON_WM_MOUSEMOVE()
    ON_WM_LBUTTONUP()
END_MESSAGE_MAP()


BOOL CChildView::PreCreateWindow(CREATESTRUCT& cs)
{
    if (!CWnd::PreCreateWindow(cs))
        return FALSE;

    cs.dwExStyle |= WS_EX_CLIENTEDGE;
    cs.style &= ~WS_BORDER;
    cs.lpszClass = AfxRegisterWndClass(
        CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS,
        ::LoadCursor(nullptr, IDC_ARROW),
        (HBRUSH)(COLOR_WINDOW + 1),
        nullptr);

    return TRUE;
}

void CChildView::OnPaint()
{
    CPaintDC dc(this);
}


// ------------------------------
//  마우스 Down → 자유곡선 시작
// ------------------------------
void CChildView::OnLButtonDown(UINT nFlags, CPoint point)
{
    m_bDrawing = TRUE;
    m_ptPrev = point;
    SetCapture();
}


// ------------------------------
//  마우스 Move → 선 그리기
// ------------------------------
void CChildView::OnMouseMove(UINT nFlags, CPoint point)
{
    if (m_bDrawing)
    {
        CClientDC dc(this);

        dc.MoveTo(m_ptPrev);
        dc.LineTo(point);

        m_ptPrev = point;
    }
}


// ------------------------------
//  마우스 Up → 자유곡선 종료
// ------------------------------
void CChildView::OnLButtonUp(UINT nFlags, CPoint point)
{
    if (m_bDrawing)
    {
        m_bDrawing = FALSE;
        ReleaseCapture();
    }
}
