// ARoadRestAddonInteractionNode: small functions.
#include "ASteerInteractions.h"
#include "TNewDelete.h"

Toshi::TObject* __stdcall ARoadRestAddonInteractionNode::CreateObject()
{
    return new ARoadRestAddonInteractionNode;
}

Toshi::TObject* __stdcall ARoadRestAddonInteractionNode::CreateObjectInPlace(void* memory)
{
    return new (memory) ARoadRestAddonInteractionNode;
}
