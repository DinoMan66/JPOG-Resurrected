// Toshi::TGUIInterface::TopLevelInfo - one entry of the list of top level widgets: a widget and the states in which
// it is the one to use.
#ifndef TGUITOPLEVELINFO_H
#define TGUITOPLEVELINFO_H
#include "TGUIInterface.h"
#include "TNodeList.h"
#include "TSumOfMinterms.h"

namespace Toshi {

struct TGUIInterface::TopLevelInfo : public TNodeList<TGUIInterface::TopLevelInfo>::TNode
{
    TopLevelInfo(TGUIWidget* widget, const TSumOfMinterms& states) : m_pWidget(widget), m_oStates(states) {}

    /* 0x0C */ TGUIWidget* m_pWidget;           // name: caller (TGUIInterface::AddTopLevelInstance)
    /* 0x10 */ TSumOfMinterms m_oStates;        // name: caller (TGUIInterface::FindTopLevelInstance)
};

} // namespace Toshi
#endif
