// AGUISystem: the end of the user interface.
#include "AGUISystem.h"
#include "PGUIRenderer.h"
#include "AApplication.h"
#include "AGameDialog.h"
#include "AHudElement.h"
#include "ARootTask.h"
#include "TNewDelete.h"
#include "TResource.h"

extern AApplication g_oTheApp;

void AGUISystem::OnDestroy()
{
    g_oTheApp.GetRootTask()->UnloadMaterialLibrary(0);
    while (!m_oGameDialogs.IsEmpty())
    {
        DeactivateDialog(m_oGameDialogs.Tail());
        m_oGameDialogs.RemoveTail();
    }
    while (!m_oHudElements.IsEmpty())
    {
        delete m_oHudElements.RemoveHead();
    }
    if (m_pMenu)
    {
        delete m_pMenu;
        m_pMenu = 0;
    }
    if (m_pDisplayContext)
    {
        delete m_pDisplayContext;
        m_pDisplayContext = 0;
    }
    if (m_unk140)
    {
        m_unk140->DestroyResource();
    }
    m_oErrorListener.Disconnect();
}
