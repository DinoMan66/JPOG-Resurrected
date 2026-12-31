// AWallLayingState: the destructor. The cursors in use go back to the free ones and are deleted with them.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AWallLayingState.h"
#include "AAnimatableObject.h"
#include "TNewDelete.h"

AWallLayingState::~AWallLayingState()
{
    m_oFreeCursors1.Append(m_oUsedCursors1);
    m_oFreeCursors2.Append(m_oUsedCursors2);
    m_oFreeCursors3.Append(m_oUsedCursors3);
    Toshi::TNodeList<ACursorNode>::Iterator it = m_oFreeCursors1.Begin();
    for (; it != Toshi::TNodeList<ACursorNode>::Iterator(m_oFreeCursors1.End()); ++it)
    {
        it->m_pObject->SetVisible(false);
        it->m_pObject->SetRender(false, false);
        delete it->m_pObject;
    }
    for (it = m_oFreeCursors2.Begin(); it != Toshi::TNodeList<ACursorNode>::Iterator(m_oFreeCursors2.End()); ++it)
    {
        it->m_pObject->SetVisible(false);
        it->m_pObject->SetRender(false, false);
        delete it->m_pObject;
    }
    for (it = m_oFreeCursors3.Begin(); it != Toshi::TNodeList<ACursorNode>::Iterator(m_oFreeCursors3.End()); ++it)
    {
        it->m_pObject->SetVisible(false);
        it->m_pObject->SetRender(false, false);
        delete it->m_pObject;
    }
    m_oFreeCursors1.DeleteAll();
    m_oFreeCursors2.DeleteAll();
    m_oFreeCursors3.DeleteAll();
}
