// AVisitorInterface: which of two thoughts matters more.
#include "AVisitorInterface.h"

AVisitorData::VisitorThoughts AVisitorInterface::GetPriorityThought(AVisitorData::VisitorThoughts thought1, AVisitorData::VisitorThoughts thought2)
{
    if (ms_aThoughtComments[thought1].m_iPriority > ms_aThoughtComments[thought2].m_iPriority)
    {
        return thought1;
    }
    return thought2;
}
