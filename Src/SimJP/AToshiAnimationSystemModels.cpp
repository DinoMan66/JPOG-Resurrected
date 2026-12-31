// AToshiAnimationSystem: the models, the instances of them and what is attached to them.
#include "AToshiAnimationSystem.h"
#include "ALocator.h"
#include "TGFXFileObject.h"
#include "TAnimation.h"
#include "TFile.h"
#include "AOptions.h"
#include "AAnimatableObjectCreateData.h"
#include "AApplication.h"
#include "ALocatorSet.h"
#include "AModelRepos.h"
#include "AModelReposInitData.h"
#include "ARootTask.h"
#include "TGFXFileInstanceObject.h"
#include "TModel.h"
#include "TNewDelete.h"
#include "TTransformObject.h"
#include "TMath.h"
#include "TKernelInterface.h"
#include "TScheduler.h"

extern AApplication g_oTheApp;
extern "C" double __cdecl atan2(double y, double x);
extern const char* const g_841be0[6];       // "Point" and the first letters of the names of locators
extern const char* const g_841bf8[9];       // bones that are locators

AToshiAnimationSystem::AToshiAnimationSystem()
    : m_pModelRepos(0)
{
    for (int i = 0; i < NUM_KEYFRAMELIBS; i++)
    {
        m_apKeyframeLibraries[i] = 0;
    }
}

AToshiAnimationSystem::~AToshiAnimationSystem()
{
}

bool AToshiAnimationSystem::OnCreate()
{
    if (!m_pModelRepos)
    {
        m_pModelRepos = new AModelRepos;
        AModelReposInitData data;
        m_pModelRepos->Create(data);
    }
    return Toshi::TTask::OnCreate();
}

void AToshiAnimationSystem::OnDestroy()
{
    DestroyAllModels();
    if (m_pModelRepos)
    {
        delete m_pModelRepos;
        m_pModelRepos = 0;
    }
    for (int i = 0; i < NUM_KEYFRAMELIBS; i++)
    {
        UnLoadKeyFrameLibrary(i);
    }
}

AModelInstanceData* AToshiAnimationSystem::InstantiateNewModel(AAnimatableObjectCreateData& data, Toshi::TResource* resource)
{
    AModelInstanceData* instance = new AModelInstanceData;
    instance->m_pInstanceNode = 0;
    instance->m_pLocatorSet = new ALocatorSet;
    instance->m_oPosition.Set(0.0f, 0.0f, 0.0f);
    instance->m_oDirection.Set(0.0f, 0.0f, 1.0f);
    instance->m_fSize = data.m_fModelSize;
    instance->m_unk30 = 1.0f;
    instance->m_fWalkAnimSpeed = data.m_fWalkAnimSpeed;
    instance->m_fRunAnimSpeed = data.m_fRunAnimSpeed;
    instance->m_unk3C = 0;
    instance->m_uiFlags = AModelInstanceData::FLAG_SHARED | 0x208;
    instance->m_eSeekState = static_cast<OBJECT_ANIM_STATES>(9);
    instance->m_unk50 = 0;
    instance->m_unk54 = 0;
    instance->m_fSeekFrame = 0.0f;
    instance->m_fSeekTime = 0.0f;
    instance->m_fSeekSpeed = 1.0f;
    instance->m_iLockedPose = -1;
    instance->m_eFadeType = data.m_eFadeType;
    instance->m_ucSingleMaterial = 0;
    instance->m_pInstanceNode = m_pModelRepos->InstantiateModel(LoadModel(data.m_oModelName), resource);
    if (data.m_uiFlags & AAnimatableObjectCreateData::FLAG_CACHED)
    {
        m_oSharedInstances.InsertTail(instance);
    }
    else
    {
        instance->m_pInstanceNode = m_pModelRepos->InstantiateVisibleModel(instance->m_pInstanceNode);
        instance->m_uiFlags |= AModelInstanceData::FLAG_INSTANTIATED;
        instance->m_uiFlags &= ~AModelInstanceData::FLAG_SHARED;
        m_oOwnInstances.InsertTail(instance);
    }
    if (instance->m_eFadeType != 10)
    {
        AFadeDist::SetFadeData(instance->GetSequence(), instance->m_eFadeType);
    }
    SetupRootNodeOffset(instance);
    SetupLocators(instance);
    LoadAnimations(instance, data.m_oModelName);
    return instance;
}

bool AToshiAnimationSystem::DeInitialiseModel(AModelInstanceData* instance)
{
    if (instance)
    {
        if (instance->m_uiFlags & AModelInstanceData::FLAG_NO_UPDATE)
        {
            m_oIdleInstances.Remove(instance);
        }
        else if (instance->m_uiFlags & AModelInstanceData::FLAG_SHARED)
        {
            m_oSharedInstances.Remove(instance);
        }
        else
        {
            m_oOwnInstances.Remove(instance);
        }
        DetachAll(instance);
        if (instance->m_pInstanceNode)
        {
            m_pModelRepos->DeInstantiateModel(instance->m_pInstanceNode, (instance->m_uiFlags & AModelInstanceData::FLAG_SHARED) ? true : false);
            instance->m_pInstanceNode = 0;
        }
        if (instance->m_pLocatorSet)
        {
            delete instance->m_pLocatorSet;
            instance->m_pLocatorSet = 0;
        }
        delete instance;
    }
    return true;
}

void AToshiAnimationSystem::Render()
{
    for (Toshi::TNodeList<AModelInstanceData>::Iterator it = m_oSharedInstances.Begin(); it != m_oSharedInstances.End(); ++it)
    {
        UpdateInstance(it.Get());
    }
    m_pModelRepos->SetMainInstanceVisibilty();
    m_pModelRepos->PurgeInvisibleModels();
}

void AToshiAnimationSystem::SetScaleDirect(AModelInstanceData* instance, const Toshi::TVector3& scale)
{
    instance->GetSequence()->GetTransformObject()->SetScale(scale);
}

void AToshiAnimationSystem::SetQuatDirect(AModelInstanceData* instance, const Toshi::TQuaternion& rotation)
{
    instance->GetSequence()->GetTransformObject()->SetQuat(rotation);
    Toshi::TQuaternion::RotateVector(instance->m_oDirection, rotation, Toshi::TQuaternion::VEC3_ZERO_ROTATION);
}

void AToshiAnimationSystem::SetEulerDirect(AModelInstanceData* instance, const Toshi::TVector3& rotation)
{
    instance->GetSequence()->GetTransformObject()->SetEuler(rotation);
}

void AToshiAnimationSystem::SetTranslateDirect(AModelInstanceData* instance, const Toshi::TVector3& translation)
{
    instance->GetSequence()->GetTransformObject()->SetTranslate(translation);
    instance->m_oPosition = translation;
}

void AToshiAnimationSystem::SetVisible(AModelInstanceData* instance, bool visible, bool update)
{
    if (visible == true)
    {
        instance->m_uiFlags |= AModelInstanceData::FLAG_RENDER;
        if (update == true)
        {
            UpdateInstance(instance);
        }
    }
    else
    {
        instance->m_uiFlags &= ~AModelInstanceData::FLAG_RENDER;
        if (update == true)
        {
            UpdateInstance(instance);
        }
    }
    instance->GetSequence()->SetVisible(visible);
}

void AToshiAnimationSystem::SetVisible(Toshi::TGFXFileInstanceObject* object, bool visible)
{
    object->SetVisible(visible);
}

void AToshiAnimationSystem::GetTranslateDirect(AModelInstanceData* instance, Toshi::TVector3& translation)
{
    translation = instance->GetSequence()->GetTransformObject()->GetTranslate();
}

void AToshiAnimationSystem::GetFacingDirect(AModelInstanceData* instance, Toshi::TVector3& facing)
{
    Toshi::TTransformObject* transform = instance->GetSequence()->GetTransformObject();
    switch (transform->GetMode())
    {
    case Toshi::TTransformObject::MODE_QUAT:
        Toshi::TQuaternion::RotateVector(facing, transform->GetQuat(), Toshi::TQuaternion::VEC3_ZERO_ROTATION);
        break;
    case Toshi::TTransformObject::MODE_EULER:
    {
        Toshi::TQuaternion rotation;
        rotation.SetFromEulerRollPitchYaw(transform->GetEuler().x, transform->GetEuler().y, transform->GetEuler().z);
        Toshi::TQuaternion::RotateVector(facing, rotation, Toshi::TQuaternion::VEC3_ZERO_ROTATION);
        break;
    }
    case Toshi::TTransformObject::MODE_MATRIX:
        Toshi::TMatrix44::RotateVector(facing, transform->GetMatrix(), Toshi::TVector3::VEC_POSX);
        break;
    }
}

void AToshiAnimationSystem::AttachUnit(AModelInstanceData* parent, AModelInstanceData* child, ALocator* parentLocator, ALocator* childLocator,
                                       const Toshi::TTransformObject* transform)
{
    AAttachment* attachment = 0;
    for (Toshi::TNodeList<AAttachment>::Iterator it = m_oAttachments.Begin(); it != m_oAttachments.End(); ++it)
    {
        if (it->m_pChild == child)
        {
            attachment = m_oAttachments.Remove(it.Get());
            break;
        }
    }
    if (!attachment)
    {
        attachment = new AAttachment;
    }
    attachment->m_pParent = parent;
    attachment->m_pChild = child;
    attachment->m_pParentLocator = parentLocator;
    attachment->m_pChildLocator = childLocator;
    attachment->m_iLastFrame = 0;
    if (transform)
    {
        child->m_oAttachedTransform.SetTransformObject(*transform);
    }
    else
    {
        child->m_oAttachedTransform.RemoveTransform();
    }
    attachment->m_pChild->m_uiFlags &= ~AModelInstanceData::FLAG_LOCAL_ATTACHMENT;
    m_oAttachments.InsertTail(attachment);
}

void AToshiAnimationSystem::SetNoTransformAttachedUnit(AModelInstanceData* instance)
{
    for (Toshi::TNodeList<AAttachment>::Iterator it = m_oAttachments.Begin(); it != m_oAttachments.End(); ++it)
    {
        if (it->m_pParent == instance)
        {
            it->m_pChild->m_uiFlags |= AModelInstanceData::FLAG_LOCAL_ATTACHMENT;
            return;
        }
    }
}

bool AToshiAnimationSystem::DetachChildUnit(AModelInstanceData* parent, AModelInstanceData* child)
{
    for (Toshi::TNodeList<AAttachment>::Iterator it = m_oAttachments.Begin(); it != m_oAttachments.End(); ++it)
    {
        if (it->m_pChild == child)
        {
            if (parent && it->m_pParent != parent)
            {
                return false;
            }
            delete m_oAttachments.Remove(it.Get());
            return true;
        }
    }
    return false;
}

void AToshiAnimationSystem::DetachAll(AModelInstanceData* instance)
{
    Toshi::TNodeList<AAttachment>::Iterator it = m_oAttachments.Begin();
    while (it != m_oAttachments.End())
    {
        AAttachment* attachment = it.Get();
        ++it;
        if (attachment->m_pParent == instance || attachment->m_pChild == instance)
        {
            delete m_oAttachments.Remove(attachment);
        }
    }
}

void AToshiAnimationSystem::UpdateMaterial(AModelInstanceData* instance)
{
    if (instance->m_ucSingleMaterial != 0)
    {
        instance->GetSequence()->SetTextureStages(instance->m_ucSingleMaterial - 1, -1, -1, -1);
    }
}

void AToshiAnimationSystem::SetUpdateModel(AModelInstanceData* instance, bool update)
{
    if (update == true)
    {
        if (instance->m_uiFlags & AModelInstanceData::FLAG_NO_UPDATE)
        {
            if (instance->m_uiFlags & AModelInstanceData::FLAG_SHARED)
            {
                m_oSharedInstances.InsertTail(m_oIdleInstances.Remove(instance));
            }
            else
            {
                m_oOwnInstances.InsertTail(m_oIdleInstances.Remove(instance));
            }
            instance->m_uiFlags &= ~AModelInstanceData::FLAG_NO_UPDATE;
        }
    }
    else if (!(instance->m_uiFlags & AModelInstanceData::FLAG_NO_UPDATE))
    {
        if (instance->m_uiFlags & AModelInstanceData::FLAG_SHARED)
        {
            m_oIdleInstances.InsertTail(m_oSharedInstances.Remove(instance));
        }
        else
        {
            m_oIdleInstances.InsertTail(m_oOwnInstances.Remove(instance));
        }
        instance->m_uiFlags |= AModelInstanceData::FLAG_NO_UPDATE;
    }
}

AModel* AToshiAnimationSystem::GetModel(const Toshi::TCString& name)
{
    Toshi::TCString fileName(name);
    fileName += Toshi::TCString(".tmd");
    return const_cast<AModel*>(m_pModelRepos->GetModel(fileName));
}

void AToshiAnimationSystem::UpdateInstance(AModelInstanceData* instance)
{
    if (instance->m_uiFlags & AModelInstanceData::FLAG_RENDER)
    {
        if (!(instance->m_uiFlags & AModelInstanceData::FLAG_INSTANTIATED))
        {
            instance->m_pInstanceNode = m_pModelRepos->InstantiateVisibleModel(instance->m_pInstanceNode);
            instance->m_uiFlags |= AModelInstanceData::FLAG_INSTANTIATED;
            if (instance->m_eFadeType != 10)
            {
                AFadeDist::SetFadeData(instance->GetSequence(), instance->m_eFadeType);
            }
            UpdateMaterial(instance);
            SetScaleDirect(instance, Toshi::TVector3(instance->m_fSize, instance->m_fSize, instance->m_fSize));
        }
    }
    else if (instance->m_uiFlags & AModelInstanceData::FLAG_INSTANTIATED)
    {
        instance->m_pInstanceNode = m_pModelRepos->RemoveInvisibleModel(instance->m_pInstanceNode);
        instance->m_uiFlags &= ~AModelInstanceData::FLAG_INSTANTIATED;
    }
}

AModel* AToshiAnimationSystem::LoadModel(const Toshi::TCString& name)
{
    Toshi::TCString fileName(name);
    int quality = 0;
    if (g_oTheApp.GetRootTask()->GetOptions()->GetOption("ModelQuality", quality) == true)
    {
        switch (quality)
        {
        case 0:
            fileName += Toshi::TCString("_lo");
            break;
        case 1:
            fileName += Toshi::TCString("_md");
            break;
        case 2:
            fileName += Toshi::TCString("_hi");
            break;
        }
        fileName += Toshi::TCString(".tmd");
        Toshi::TFile* file = Toshi::TFile::Create(fileName, Toshi::TFile::FileMode_Read);
        if (file)
        {
            Toshi::TFile::Destroy(file);
            AModel* model = m_pModelRepos->LoadModel(fileName);
            if (model)
            {
                return model;
            }
        }
    }
    // the model of the wanted quality does not exist
    fileName = static_cast<const char*>(name);
    fileName += Toshi::TCString(".tmd");
    return m_pModelRepos->LoadModel(fileName);
}

// The bones with the names of attachment points become locators.
bool AToshiAnimationSystem::SetupLocators(AModelInstanceData* instance)
{
    Toshi::TSkeleton* skeleton = instance->m_pInstanceNode->GetInstance()->GetGFXFile()->GetModel()->GetSkeleton();
    if (skeleton)
    {
        for (int i = 0; i < skeleton->m_iBoneCount; i++)
        {
            const char* name = skeleton->m_pBones[i].m_oName.m_szName;
            bool isLocator = false;
            bool isPoint = false;
            int j;
            for (j = 0; j < 9; j++)
            {
                if (Toshi::TSystem::StringCompareNoCase(g_841bf8[j], name, -1) == 0)
                {
                    isLocator = true;
                    break;
                }
            }
            for (j = 0; j < 6; j++)
            {
                if (Toshi::TSystem::StringCompareNoCase(g_841be0[j], name, Toshi::TSystem::StringLength(g_841be0[j])) == 0)
                {
                    isLocator = true;
                    if (j == 0)
                    {
                        isPoint = true;
                    }
                    break;
                }
            }
            if (isLocator)
            {
                ALocator* locator = new ALocator;
                locator->SetLocator(instance, i);
                instance->m_pLocatorSet->AddLocator(*locator);
                if (isPoint)
                {
                    instance->m_pLocatorSet->SetFlags(1);
                    locator->AddFlags(4);
                }
            }
        }
    }
    return true;
}

void AToshiAnimationSystem::SetFacingDirect(AModelInstanceData* instance, const Toshi::TVector3& facing)
{
    float angle = static_cast<float>(atan2(facing.x, facing.z)) + Toshi::TMath::PI;
    instance->GetSequence()->GetTransformObject()->SetEuler(Toshi::TVector3(Toshi::TMath::HALF_PI, angle, 0.0f));
}

// Everything goes: the instances of all three lists, the models, the mappings and the attachments
void AToshiAnimationSystem::DestroyAllModels()
{
    if (m_oSharedInstances.Count() > 0)
    {
        Toshi::TCString().Format("\nWarning: Animation System being destroyed before the objects using it are!!\n");
    }
    Toshi::TNodeList<AModelInstanceData>::Iterator shared = m_oSharedInstances.Begin();
    while (shared != m_oSharedInstances.End())
    {
        AModelInstanceData* instance = shared.Get();
        ++shared;
        DeInitialiseModel(instance);
    }
    Toshi::TNodeList<AModelInstanceData>::Iterator idle = m_oIdleInstances.Begin();
    while (idle != m_oIdleInstances.End())
    {
        AModelInstanceData* instance = idle.Get();
        ++idle;
        DeInitialiseModel(instance);
    }
    Toshi::TNodeList<AModelInstanceData>::Iterator own = m_oOwnInstances.Begin();
    while (own != m_oOwnInstances.End())
    {
        AModelInstanceData* instance = own.Get();
        ++own;
        DeInitialiseModel(instance);
    }
    m_pModelRepos->UnloadAllModels();
    m_oMappings.DeleteAll();
    m_oAttachments.DeleteAll();
}

// Puts everything that is attached to a model in its place, once a frame.
void AToshiAnimationSystem::UpdateAttachments()
{
    int frame = g_oTheApp.GetKernel()->GetScheduler()->GetFrameCount();
    for (Toshi::TNodeList<AAttachment>::Iterator it = m_oAttachments.Begin(); it != m_oAttachments.End(); ++it)
    {
        if (it->m_iLastFrame != frame)
        {
            it->m_pParent->m_uiFlags &= ~AModelInstanceData::FLAG_BONES_UPDATED;
        }
    }
    for (Toshi::TNodeList<AAttachment>::Iterator it2 = m_oAttachments.Begin(); it2 != m_oAttachments.End(); ++it2)
    {
        if (it2->m_iLastFrame != frame)
        {
            if (!(it2->m_pParent->m_uiFlags & AModelInstanceData::FLAG_RENDER) || !(it2->m_pParent->m_uiFlags & AModelInstanceData::FLAG_VISIBLE))
            {
                SetVisible(it2->m_pChild, false, false);
            }
            else if (!(it2->m_pChild->m_uiFlags & AModelInstanceData::FLAG_VISIBLE))
            {
                SetVisible(it2->m_pChild, false, false);
            }
            else
            {
                SetVisible(it2->m_pChild, true, false);
                if (!(it2->m_pChild->m_uiFlags & AModelInstanceData::FLAG_LOCAL_ATTACHMENT))
                {
                    if (!(it2->m_pParent->m_uiFlags & AModelInstanceData::FLAG_BONES_UPDATED))
                    {
                        it2->m_pParent->GetSequence()->GetModelInstance()->GetSkeletonInstance()->UpdateState();
                        it2->m_pParent->m_uiFlags |= AModelInstanceData::FLAG_BONES_UPDATED;
                    }
                    const Toshi::TMatrix44& bone = GetUpdatedBoneTransform(it2->m_pParent, it2->m_pParentLocator->GetID());
                    Toshi::TMatrix44 parentMatrix;
                    it2->m_pParent->GetSequence()->GetTransformObject()->GetLocalMatrix(parentMatrix);
                    Toshi::TMatrix44 matrix;
                    matrix.Multiply(parentMatrix, bone);
                    if (it2->m_pChild->m_oAttachedTransform.TransformExists())
                    {
                        Toshi::TMatrix44 attachedMatrix;
                        it2->m_pChild->m_oAttachedTransform.Transform().GetLocalMatrix(attachedMatrix);
                        matrix.Multiply(attachedMatrix);
                    }
                    if (it2->m_pChildLocator)
                    {
                        Toshi::TMatrix44 inverse(GetUpdatedBoneTransform(it2->m_pChild, it2->m_pChildLocator->GetID()));
                        inverse.InvertOrthogonal();
                        matrix.Multiply(inverse);
                    }
                    // The child keeps its own size
                    const Toshi::TVector3& parentScale = it2->m_pParent->GetSequence()->GetTransformObject()->GetScale();
                    Toshi::TVector3 scale(it2->m_pChild->GetSequence()->GetTransformObject()->GetScale());
                    scale.x /= parentScale.x;
                    scale.y /= parentScale.y;
                    scale.z /= parentScale.z;
                    matrix.Scale(scale.x, scale.y, scale.z);
                    it2->m_pChild->GetSequence()->GetTransformObject()->SetMatrix(matrix);
                    it2->m_iLastFrame = frame;
                }
            }
        }
    }
}
