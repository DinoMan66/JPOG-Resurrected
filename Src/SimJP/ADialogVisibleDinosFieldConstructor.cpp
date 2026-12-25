// ADialogVisibleDinosField (SimJP.exe): the constructor.
#include "ADialogClasses.h"

ADialogVisibleDinosField::ADialogVisibleDinosField()
{
    for (int i = 0; i < 4; i++) {
        m_aRows[i].m_pSpeciesCount = 0;
        m_aRows[i].m_pDinoCount = 0;
    }
}
