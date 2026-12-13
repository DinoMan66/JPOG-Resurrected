// DirectTransition: saving.
#include "ACameraMove.h"
#include "ASaveData.h"

bool ACameraMove::DirectTransition::Serialise(ASaveData& data)
{
    m_oStartFrame.Serialise(data);
    m_oEndFrame.Serialise(data);
    data.PutValue("Time", m_fLength);
    return true;
}
