// ACameraMove::DirectTransition: loading a saved camera move.
#include "ACameraMove.h"
#include "ASaveData.h"

bool ACameraMove::DirectTransition::Deserialise(ASaveData& data)
{
    m_oStartFrame.Deserialise(data);
    m_oEndFrame.Deserialise(data);
    data.GetValue("Time", m_fLength);
    return true;
}
