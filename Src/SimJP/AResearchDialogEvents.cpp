// AResearchDialog's listener for finished research.
#include "ADialogClasses.h"

// The dialog does nothing when a research item is finished; the listener
// only lets the event go on to the others.
bool AResearchDialog::OnResearchCompleted(AResearchDialog* dialog, AResearchManager* manager, AResearchManager::ResearchCompletionEvent* event)
{
    return true;
}
