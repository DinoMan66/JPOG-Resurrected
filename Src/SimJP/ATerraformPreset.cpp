// ATerraformPreset: a ready made terrain shape.
#include "ATerraformPreset.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ATerraformPreset)

void ATerraformPreset::Render()
{
}

void ATerraformPreset::OnDeactivate()
{
    AScrollingState::OnDeactivate();
}
