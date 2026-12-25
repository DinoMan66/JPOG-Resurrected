// Toshi::PGUIItemChangeEvent (PGUICore.dll): the event a menu tree's item-change emitter sends to its listeners
// (AMenuState::OnItemChangeEvent receives it). PGUIMenuTree::DeselectMenu sends it with the new selected item,
// which is none there; nothing else in it is known.
#ifndef PGUIITEMCHANGEEVENT_H
#define PGUIITEMCHANGEEVENT_H

class PGUIItemData;

namespace Toshi {

class PGUIItemChangeEvent
{
public:
    PGUIItemData* m_pItem;  // +0x00
};

}

#endif
