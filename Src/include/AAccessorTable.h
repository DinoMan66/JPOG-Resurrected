// AAccessorTable (SimJP.exe): the list of properties a class exposes to menus and scripts.
#ifndef AACCESSORTABLE_H
#define AACCESSORTABLE_H

class AAccessorTable
{
public:
    /* 0x00 */ int m_unk00;
    /* 0x04 */ int m_iNumAccessors;
    /* 0x08 */ int m_unk08;
    /* 0x0C */ int m_unk0C;
    AAccessorTable();
    bool IsEmpty();
};

#endif
