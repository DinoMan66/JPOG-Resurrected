// PGUIGridLayout: measures the children and puts them into the cells.
#define PGUICORE_EXPORTS
#include "PGUIGridLayout.h"
#include "TGUIWidget.h"
#include "TMath.h"

typedef Toshi::TNodeList<Toshi::TGUIWidget>::Iterator ChildIterator;

// The size that the grid needs
void PGUIGridLayout::DoLayout(Toshi::TGUIWidget* widget, int& width, int& height) const
{
    if (widget->GetChildCount() == 0) {
        return;
    }
    int left;
    int right;
    int top;
    int bottom;
    widget->GetMargins(left, right, top, bottom);

    int totalWidth = 0;
    int totalHeight = 0;
    int maxWidth = 0;
    int maxHeight = 0;
    Cells rows[MAX_CELLS];
    Cells columns[MAX_CELLS];
    int i;
    for (i = 0; i < m_sNumRows; i++) {
        rows[i].m_sSize = 0;
    }
    for (i = 0; i < m_sNumCols; i++) {
        columns[i].m_sSize = 0;
    }

    int row = 0;
    int column = 0;
    for (ChildIterator child(widget->GetChildren().Begin()); child != widget->GetChildren().End(); ++child) {
        if (child->GetPlaceMode() == Toshi::TGUIWidget::PLACE_MODE_0) {
            continue;
        }
        if (child->IsLayoutValid() == true) {
            int childWidth = child->GetWidth();
            int childHeight = child->GetHeight();
            rows[row].m_sSize = Toshi::TMath::Max(rows[row].m_sSize, (short)childHeight);
            columns[column].m_sSize = Toshi::TMath::Max(columns[column].m_sSize, (short)childWidth);
            maxHeight = Toshi::TMath::Max(maxHeight, childHeight);
            maxWidth = Toshi::TMath::Max(maxWidth, childWidth);
        }
        if (++column >= m_sNumCols) {
            column = 0;
            if (++row >= m_sNumRows) {
                break;
            }
        }
    }

    if (GetForceSameWidth()) {
        totalWidth = maxWidth * m_sNumCols;
    } else {
        for (i = 0; i < m_sNumCols; i++) {
            totalWidth += columns[i].m_sSize;
        }
    }
    if (GetForceSameHeight()) {
        totalHeight = maxHeight * m_sNumRows;
    } else {
        for (i = 0; i < m_sNumRows; i++) {
            totalHeight += rows[i].m_sSize;
        }
    }
    width = left + right + totalWidth + (m_sNumCols - 1) * GetPadX();
    height = top + bottom + totalHeight + (m_sNumRows - 1) * GetPadY();
}

// The rows and columns get the sizes of their largest child; what is left over goes to those whose children grow, and
// when there is too little room all shrink alike
void PGUIGridLayout::DoPack(Toshi::TGUIWidget* widget) const
{
    if (widget->GetChildCount() == 0 || m_sNumRows == 0 || m_sNumCols == 0) {
        return;
    }
    int left;
    int right;
    int top;
    int bottom;
    widget->GetMargins(left, right, top, bottom);

    int totalWidth = 0;
    int totalHeight = 0;
    int maxWidth = 0;
    int maxHeight = 0;
    Cells rows[MAX_CELLS];
    Cells columns[MAX_CELLS];
    int i;
    for (i = 0; i < m_sNumRows; i++) {
        rows[i].m_sSize = 0;
        rows[i].m_sSizeMode = Toshi::TGUIWidget::SIZE_MODE_1;
    }
    for (i = 0; i < m_sNumCols; i++) {
        columns[i].m_sSize = 0;
        columns[i].m_sSizeMode = Toshi::TGUIWidget::SIZE_MODE_1;
    }

    int row = 0;
    int column = 0;
    ChildIterator child(widget->GetChildren().Begin());
    for (; child != widget->GetChildren().End(); ++child) {
        if (child->GetPlaceMode() == Toshi::TGUIWidget::PLACE_MODE_0) {
            continue;
        }
        if (child->IsLayoutValid() == true) {
            int childWidth = child->GetWidth();
            int childHeight = child->GetHeight();
            rows[row].m_sSize = Toshi::TMath::Max(rows[row].m_sSize, (short)childHeight);
            columns[column].m_sSize = Toshi::TMath::Max(columns[column].m_sSize, (short)childWidth);
            Toshi::TGUIWidget::SizeMode horizontal = child->GetSizeModeHoriz();
            Toshi::TGUIWidget::SizeMode vertical = child->GetSizeModeVert();
            if (rows[row].m_sSizeMode != vertical) {
                if (vertical == Toshi::TGUIWidget::SIZE_MODE_0) {
                    rows[row].m_sSizeMode = vertical;
                } else if (vertical == Toshi::TGUIWidget::SIZE_MODE_2 && rows[row].m_sSizeMode != Toshi::TGUIWidget::SIZE_MODE_0) {
                    rows[row].m_sSizeMode = vertical;
                }
            }
            if (columns[column].m_sSizeMode != horizontal) {
                if (horizontal == Toshi::TGUIWidget::SIZE_MODE_0) {
                    columns[column].m_sSizeMode = horizontal;
                } else if (horizontal == Toshi::TGUIWidget::SIZE_MODE_2 && columns[column].m_sSizeMode != Toshi::TGUIWidget::SIZE_MODE_0) {
                    columns[column].m_sSizeMode = horizontal;
                }
            }
            maxHeight = Toshi::TMath::Max(maxHeight, childHeight);
            maxWidth = Toshi::TMath::Max(maxWidth, childWidth);
        }
        if (++column >= m_sNumCols) {
            column = 0;
            if (++row >= m_sNumRows) {
                break;
            }
        }
    }

    if (GetForceSameWidth()) {
        totalWidth = maxWidth * m_sNumCols;
        for (i = 0; i < m_sNumCols; i++) {
            columns[i].m_sSize = maxWidth;
        }
    } else {
        for (i = 0; i < m_sNumCols; i++) {
            totalWidth += columns[i].m_sSize;
        }
    }
    if (GetForceSameHeight()) {
        totalHeight = maxHeight * m_sNumRows;
        for (i = 0; i < m_sNumRows; i++) {
            rows[i].m_sSize = maxHeight;
        }
    } else {
        for (i = 0; i < m_sNumRows; i++) {
            totalHeight += rows[i].m_sSize;
        }
    }
    if (totalWidth <= 0 || totalHeight <= 0) {
        return;
    }

    int freeWidth = widget->GetInteriorWidth() - (m_sNumCols - 1) * GetPadX();
    int freeHeight = widget->GetInteriorHeight() - (m_sNumRows - 1) * GetPadY();
    if (GetFillVertical() == true && freeHeight > totalHeight) {
        int growing = 0;
        for (i = 0; i < m_sNumRows; i++) {
            if (rows[i].m_sSizeMode == Toshi::TGUIWidget::SIZE_MODE_2) {
                growing++;
            }
        }
        if (growing > 0) {
            int extra = (freeHeight - totalHeight) / growing;
            for (i = 0; i < m_sNumRows; i++) {
                if (rows[i].m_sSizeMode == Toshi::TGUIWidget::SIZE_MODE_2) {
                    rows[i].m_sSize += extra;
                }
            }
        }
    } else if (freeHeight < totalHeight) {
        float scale = (float)freeHeight / (float)totalHeight;
        int used = 0;
        for (i = 0; i < m_sNumRows - 1; i++) {
            rows[i].m_sSize = (int)(rows[i].m_sSize * scale);
            used += rows[i].m_sSize;
        }
        rows[m_sNumRows - 1].m_sSize = freeHeight - used;
    }
    if (GetFillHorizontal() == true && freeWidth > totalWidth) {
        int growing = 0;
        for (i = 0; i < m_sNumCols; i++) {
            if (columns[i].m_sSizeMode == Toshi::TGUIWidget::SIZE_MODE_2) {
                growing++;
            }
        }
        if (growing > 0) {
            int extra = (freeWidth - totalWidth) / growing;
            for (i = 0; i < m_sNumCols; i++) {
                if (columns[i].m_sSizeMode == Toshi::TGUIWidget::SIZE_MODE_2) {
                    columns[i].m_sSize += extra;
                }
            }
        }
    } else if (freeWidth < totalWidth) {
        float scale = (float)freeWidth / (float)totalWidth;
        int used = 0;
        for (i = 0; i < m_sNumCols - 1; i++) {
            columns[i].m_sSize = (int)(columns[i].m_sSize * scale);
            used += columns[i].m_sSize;
        }
        columns[m_sNumCols - 1].m_sSize = freeWidth - used;
    }

    row = 0;
    column = 0;
    int x = left;
    int y = top;
    for (child = widget->GetChildren().Begin(); child != widget->GetChildren().End(); ++child) {
        if (child->GetPlaceMode() == Toshi::TGUIWidget::PLACE_MODE_0) {
            child->Pack();
            continue;
        }
        if (child->GetSizeModeHoriz() == Toshi::TGUIWidget::SIZE_MODE_2) {
            child->SetWidth(columns[column].m_sSize);
        }
        if (child->GetSizeModeVert() == Toshi::TGUIWidget::SIZE_MODE_2) {
            child->SetHeight(rows[row].m_sSize);
        }
        child->SetPosition(x, y);
        if (!child->IsLayoutValid()) {
            child->Layout(columns[column].m_sSize, rows[row].m_sSize);
        }
        child->Pack();
        x += GetPadX() + columns[column].m_sSize;
        if (++column >= m_sNumCols) {
            x = left;
            y += GetPadY() + rows[row].m_sSize;
            column = 0;
            if (++row >= m_sNumRows) {
                break;
            }
        }
    }
}
