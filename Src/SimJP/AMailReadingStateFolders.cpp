// AMailReadingState (SimJP.exe): accepts the removal of a mail folder.
#include "AStateClasses.h"

bool __stdcall AMailReadingState::OnFolderRemoval(AMailReadingState* state, AParkEventSystem* system,
    AParkEventSystem::Folder* folder)
{
    return true;
}
