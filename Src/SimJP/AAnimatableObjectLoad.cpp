// AAnimatableObject: loading an object into the scene.
#include "AAnimatableObject.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "TLightingNode.h"

extern AApplication g_oTheApp;

AAnimatableObject* __stdcall AAnimatableObject::LoadAnimatableObject(const Toshi::TCString& name, AFadeDist::Type fadeType, bool cached)
{
    return LoadAnimatableObject(name, fadeType, g_oTheApp.GetRootTask()->GetGameController()->GetSceneGraphGroup(1), cached);
}
