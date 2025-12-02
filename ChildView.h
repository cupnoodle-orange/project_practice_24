#pragma once

class CChildView : public CWnd
{
public:
    CChildView();

public:
    BOOL  m_bDrawing;   // 마우스 드래그 중인지 여부
    CPoint m_ptPrev;    // 이전 좌표

protected:
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

public:
    virtual ~CChildView();

protected:
    afx_msg void OnPaint();
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    DECLARE_MESSAGE_MAP()
};