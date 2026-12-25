// ACameraManager (SimJP.exe): constructor and destructor, kept apart from the class factories in ACameraManager.cpp
// so that they call the constructor out of line, as the original does.
#include "ACameraManager.h"

ACameraManager::ACameraManager()
{
    m_pActiveCamera = 0;
}

ACameraManager::~ACameraManager()
{
}
