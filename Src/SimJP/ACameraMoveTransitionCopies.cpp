// The camera transition copy constructors (SimJP.exe). They copy the members only, without a call to the
// kernel's TObject copy constructor, so this file imports TObject's members one by one.
#define TOBJECT_MEMBER_IMPORT
#include "ACameraMove.h"

namespace ACameraMove
{

BlendTransition::BlendTransition(const BlendTransition& other)
    : Toshi::TObject(other), m_unk04(other.m_unk04), m_unk08(other.m_unk08), m_unk0C(other.m_unk0C), m_unk10(other.m_unk10)
{
}

BlendInOutTransition::BlendInOutTransition(const BlendInOutTransition& other)
    : Toshi::TObject(other), m_unk04(other.m_unk04), m_unk08(other.m_unk08), m_unk0C(other.m_unk0C), m_unk10(other.m_unk10)
{
}

AttachmentTransition::AttachmentTransition(const AttachmentTransition& other)
    : Transition(other), m_unk04(other.m_unk04), m_unk08(other.m_unk08), m_unk0C(other.m_unk0C), m_unk10(other.m_unk10)
{
}

TimeScaleTransition::TimeScaleTransition(const TimeScaleTransition& other)
    : Transition(other), m_pChild(other.m_pChild), m_fTimeScale(other.m_fTimeScale), m_unk0C(other.m_unk0C)
{
}

}
