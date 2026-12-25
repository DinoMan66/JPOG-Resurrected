// AFadeDist: the fade distances of a model.
#include "AFadeDist.h"
#include "AAnimatableObject.h"
#include "TGFXFileInstanceObject.h"

void AFadeDist::SetFadeData(AAnimatableObject* object, AFadeDist::Type type)
{
    SetFadeData(object->GetModelInstance()->GetSequence(), type);
}
