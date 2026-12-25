// AResearchSerumFoundEffect: the effect of finding a serum by research.
#include "AResearchSerumFoundEffect.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AResearchSerumFoundEffect)

void AResearchSerumFoundEffect::OnRetract(AResearchItem* item, bool immediate)
{
}

void AResearchSerumFoundEffect::OnReceive(AResearchItem* item, bool immediate)
{
}

void AResearchSerumFoundEffect::OnAvailable(AResearchItem* item, bool immediate)
{
}

AResearchSerumFoundEffect::~AResearchSerumFoundEffect()
{
}

AResearchEffect* __stdcall AResearchSerumFoundEffect::Create(const PPropertyValue* value, AResearchItem* item, AResearchManager* manager)
{
    return new AResearchSerumFoundEffect(0);
}
