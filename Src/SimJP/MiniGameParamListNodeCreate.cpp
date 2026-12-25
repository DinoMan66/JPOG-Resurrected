// MiniGameParamListNode: creation.
#include "ARegisteredClasses.h"
#include "TNewDelete.h"

TObject* __stdcall MiniGameParamListNode::CreateObjectInPlace(void* memory)
{
    return new (memory) MiniGameParamListNode;
}

TObject* __stdcall MiniGameParamListNode::CreateObject()
{
    return new MiniGameParamListNode;
}
