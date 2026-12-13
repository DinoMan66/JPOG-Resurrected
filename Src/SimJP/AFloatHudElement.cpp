// AFloatHudElement: a floating element of the heads-up display.
#include "AFloatHudElement.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFloatHudElement)

void AFloatHudElement::SetSize(int width, int height)
{
}

void AFloatHudElement::SetPosition(int x, int y)
{
}

void AFloatHudElement::OnChangeVisibility(bool visible)
{
}

void AFloatHudElement::Imp_UpdateAesthetics(float deltaTime)
{
}

void AFloatHudElement::Imp_Update(float deltaTime)
{
}

void AFloatHudElement::GetPosition(int& x, int& y) const
{
    x = 0;
    y = 0;
}
