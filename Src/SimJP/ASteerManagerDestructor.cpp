// ASteerManager: the destructor.
#include "ASteerManager.h"
#include "ACreatureSteer.h"
#include "TNewDelete.h"

ASteerManager::~ASteerManager()
{
    for (int i = 0; i < 2; i++)
    {
        if (m_apucPassability[i])
        {
            delete[] m_apucPassability[i];
            m_apucPassability[i] = 0;
        }
        if (m_unk10C[i])
        {
            delete[] m_unk10C[i];
            m_unk10C[i] = 0;
        }
        if (m_puiVisited)
        {
            delete[] m_puiVisited;
            m_puiVisited = 0;
        }
    }
    while (!m_oFreeElements.IsEmpty())
    {
        m_oFreeElements.RemoveHead();
    }
    while (!m_oPathElements.IsEmpty())
    {
        m_oPathElements.RemoveHead();
    }
    while (!m_oClosedElements.IsEmpty())
    {
        m_oClosedElements.RemoveHead();
    }
    if (m_pElements)
    {
        delete[] m_pElements;
        m_pElements = 0;
    }
}
