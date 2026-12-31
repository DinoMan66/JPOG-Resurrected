// ADNAManager: the park's fossils, amber and the DNA extracted from them.
#include "ADNAManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADNAManager)









void ADNAManager::Create()
{
}



Toshi::TGUITextureSection* ADNAManager::GetAmberIcon(int index)
{
    return m_apAmberIcons[index % 3];
}

ADNAManager::~ADNAManager()
{
    if (m_pSequenceItem)
    {
        delete m_pSequenceItem;
    }
}
