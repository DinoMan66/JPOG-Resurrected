// AVisitorAllTypes: construction and destruction.
#include "AVisitorInterface.h"
#include "TNewDelete.h"

AVisitorAllTypes::AVisitorAllTypes() : m_apTypeInfo(10), m_unk14(0), m_unk18(0), m_unk1C(0), m_unk20(0), m_unk24(0), m_oMoveAnimations(true)
{
    for (int i = 0; i < NUM_ATTACHMENT_TYPES; i++)
    {
        m_apAttachmentTypeData[i] = 0;
    }
}

AVisitorAllTypes::~AVisitorAllTypes()
{
    int numTypes = m_apTypeInfo.m_count;
    for (int i = 0; i < numTypes; i++)
    {
        delete m_apTypeInfo.m_data[i];
    }
    m_apTypeInfo.Clear();
}
