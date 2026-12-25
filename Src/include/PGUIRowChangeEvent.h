// Toshi::PGUIRowChangeEvent - the event of a table box when another row is selected.
#ifndef PGUIROWCHANGEEVENT_H
#define PGUIROWCHANGEEVENT_H

class PGUIRowData;

namespace Toshi
{

class PGUIRowChangeEvent
{
public:
    /* 0x00 */ PGUIRowData* m_pRow;            // name: caller (PGUITableBox::SelectItemImpl)
};

}

#endif
