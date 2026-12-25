// ACameraMove::HermiteTransition: a camera path through key frames.
#include "ACameraMove.h"
#include "TNewDelete.h"

namespace ACameraMove
{

HermiteTransition::HermiteTransition()
    : m_bRefresh(false)
{
}

HermiteTransition::~HermiteTransition()
{
}

void HermiteTransition::AddKey(const Camera& camera, float time)
{
    HermiteKey* key = new HermiteKey;
    key->m_vPos = camera.GetPosition();
    camera.GetFacing(key->m_qOrientation);
    key->m_fTime = time;
    m_oKeys.InsertTail(key);
    m_bRefresh = true;
}

void HermiteTransition::AddKeyToFront(const Camera& camera, float length)
{
    HermiteKey* key = new HermiteKey;
    key->m_vPos = camera.GetPosition();
    camera.GetFacing(key->m_qOrientation);
    key->m_fTime = 0.0f;
    // the other keys move back
    for (Toshi::TNodeList<HermiteKey>::Iterator it = m_oKeys.Begin(); it != m_oKeys.End(); ++it)
    {
        it->m_fTime += length;
    }
    m_oKeys.InsertHead(key);
    m_bRefresh = true;
}

void HermiteTransition::ClearKeys()
{
    m_oKeys.DeleteAll();
    m_bRefresh = true;
}

void HermiteTransition::CalcCardinalSplineTangent(Toshi::TVector3& tangent, const Toshi::TVector3& previous, const Toshi::TVector3& next, float tension) const
{
    tangent = (next - previous) * tension;
}

} // namespace ACameraMove
