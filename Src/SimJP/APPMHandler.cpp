// APPMHandler: construction and destruction, which its users call out of line.
#include "APPMHandler.h"
#include <stdlib.h>

APPMHandler::APPMHandler()
    : m_usWidth(0), m_usHeight(0), m_pPixels(0), m_uiWidthMask(0), m_uiHeightMask(0)
{
}

APPMHandler::~APPMHandler()
{
    if (m_pPixels)
    {
        free(m_pPixels);
    }
}
