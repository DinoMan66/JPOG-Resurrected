// ASecurityCameraState: the overlay textures.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ASecurityCameraState.h"
#include "TNewDelete.h"
#include "ASecurityCameraComponent.h"
#include "AGUISystem.h"
#include "TGUIInterface.h"
#include "TSystem.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

void ASecurityCameraState::LoadOverlayTextures()
{
    Toshi::TGUIInterface* guiInterface = g_oTheApp.GetRootTask()->GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    for (int i = 0; i < 2; i++)
    {
        m_apOverlays[i] = guiInterface->FindTextureSection(pool->Get(sm_caOverlayTextureNames[i]));
    }
}
