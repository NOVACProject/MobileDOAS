#include "stdafx.h"
#include "resource.h"
#include "measgrid.h"

CMeasGrid::CMeasGrid(void)
{
    parent = nullptr;
}

CMeasGrid::~CMeasGrid(void)
{
    parent = nullptr;
}

BEGIN_MESSAGE_MAP(CMeasGrid, CGridCtrl)
    ON_WM_CONTEXTMENU()
END_MESSAGE_MAP()

void CMeasGrid::OnContextMenu(CWnd* pWnd, CPoint point)
{
    CMenu menu;
}

/* Called when the user has edited one cell */
void CMeasGrid::OnEndEditCell(int nRow, int nCol, CString str)
{
    CGridCtrl::OnEndEditCell(nRow, nCol, str);

    // tell the parent that we've done editing one box
    if (parent != nullptr)
    {
        parent->PostMessage(WM_END_EDIT, 0, 0);
    }

    return;
}
