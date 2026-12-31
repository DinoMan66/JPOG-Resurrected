// AGUIRenderObject: adding a model to the scene. The version without a light calls this one out of line (TU-split rule).
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "AGUIRenderObject.h"
#include "AInstanceNode.h"
#include "ARootTask.h"
#include "TCString.h"
#include "TFile.h"
#include "TGFXFileInstanceObject.h"
#include "TLightingNode.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"

extern AApplication g_oTheApp;

// Loads a model from the folder (the one of the park's models without one) under the light with this index.
AAnimatableObject* AGUIRenderObject::InsertAnimatable(int light, const char* name, const Toshi::TVector3& position,
                                                      const Toshi::TQuaternion& facing, const char* folder, const Toshi::TCString* skin)
{
    g_oTheApp.GetRootTask()->GetRenderInterface();
    if (folder == 0)
    {
        folder = "Data/Models/";
    }
    Toshi::TCString fileName = Toshi::TFile::ConcatPath(folder, name);
    AAnimatableObject* object = AAnimatableObject::LoadAnimatableObject(fileName, static_cast<AFadeDist::Type>(4), m_apLights[light], false);
    object->SetTranslateDirect(position);
    object->SetQuatDirect(facing);
    object->SetUpdateModel(false);
    object->GetModelInstance()->m_pInstanceNode->GetInstance()->SetVisible(true);
    m_oAnimatables.Add(object);
    return object;
}
