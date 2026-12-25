// AGUIRenderModel: the model that is shown and the camera that looks at it.
#include "AGUIRenderClasses.h"
#include "TCameraObject.h"
#include "TMath.h"
#include "TNewDelete.h"
#include "TTransformObject.h"

AGUIRenderModel::AGUIRenderModel(bool unkE4, bool unkE5)
    : m_oModelFacing(Toshi::TQuaternion::IDENTITY)
    , m_fViewAngle(Toshi::TMath::PI / 180.0f * 0.0f)
    , m_fViewRadius(10.0f)
    , m_unkE4(unkE4)
    , m_unkE5(unkE5)
    , m_oModelOffset(Toshi::TVector3::VEC_ZERO)
    , m_oViewPosition(Toshi::TVector3::VEC_ZERO)
    , m_unk100(0)
{
    m_pWidgetInfo = ms_widget_info;
}

AGUIRenderModel::AGUIRenderModel(const AGUIRenderModel& other)
    : AGUIRenderObject(other)
    , m_oModelFacing(other.m_oModelFacing)
    , m_fViewAngle(other.m_fViewAngle)
    , m_fViewRadius(other.m_fViewRadius)
    , m_unkE4(other.m_unkE4)
    , m_unkE5(other.m_unkE5)
    , m_oModelOffset(other.m_oModelOffset)
    , m_oViewPosition(other.m_oViewPosition)
    , m_unk100(0)
{
    m_pWidgetInfo = ms_widget_info;
}

AGUIRenderModel::~AGUIRenderModel()
{
}

AAnimatableObject* AGUIRenderModel::SetModel(const char* name, const char* animation)
{
    Clear();
    Toshi::TQuaternion facing(Toshi::TQuaternion::IDENTITY);
    facing.RotateAroundAxis(Toshi::TVector3::VEC_POSX, Toshi::TMath::HALF_PI);
    return InsertAnimatable(0, name, Toshi::TVector3::VEC_ZERO, facing, animation, 0);
}

void AGUIRenderModel::SetViewPosition(const Toshi::TVector3& position)
{
    m_pCamera->GetTransformObject()->SetTranslate(position);
    m_oViewPosition = position;
    Toshi::TVector3 distance;
    distance.Add(m_oViewPosition, m_oModelOffset);
    m_fViewRadius = distance.Magnitude();
}

void AGUIRenderModel::SetModelAngle(float angle)
{
    m_oModelFacing = Toshi::TQuaternion::IDENTITY;
    m_oModelFacing.RotateAroundAxis(Toshi::TVector3::VEC_NEGY, angle);
    m_pTransform->SetQuat(m_oModelFacing);
}

bool AGUIRenderModel::OnUpdate(float deltaTime)
{
    UpdateCamera(deltaTime);
    return AGUIRenderObject::OnUpdate(deltaTime);
}
