// Toshi::PGUIRowSelectEvent - the event of a table box when a row is chosen.
#ifndef PGUIROWSELECTEVENT_H
#define PGUIROWSELECTEVENT_H

class PGUIRowData;

namespace Toshi
{

class PGUIRowSelectEvent
{
public:
    /* 0x00 */ PGUIRowData* m_pRow;            // names: caller (AWindowsControlsOptionsDialog::OnRowSelect)
    /* 0x04 */ int m_iColumn;
    /* 0x08 */ int m_unk08;                   // 2: a double click
};

}

#endif
