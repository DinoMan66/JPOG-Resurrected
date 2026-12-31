// ALocator (SimJP.exe): a named attachment point of a model.
#ifndef ALOCATOR_H
#define ALOCATOR_H
#include "TVector.h"
#include "TNodeList.h"

struct AModelInstanceData;

namespace Toshi
{
class TMatrix44;
}

struct ALocatorData
{
    /* 0x00 */ unsigned char m_unk00[0x91];
    /* 0x91 */ char m_szName[1];
};

class __declspec(dllexport) ALocator : public Toshi::TNodeList<ALocator>::TNode
{
public:
    ALocator();
    virtual ~ALocator();

private:
    virtual const Toshi::TMatrix44& GetUpdatedBoneTransform();

public:
    void SetFlags(unsigned int flags);
    unsigned int GetFlags();
    // In-class inline: the original never calls it out of line.
    bool IsLocked() const
    {
        if (m_uiFlags & 1)
        {
            return true;
        }
        return false;
    }

private:
    /* 0x10 */ int m_iID;
    /* 0x14 */ unsigned int m_uiFlags;
    /* 0x18 */ const ALocatorData* m_pData;
    /* 0x1C */ AModelInstanceData* m_pModelInstance;     // name: caller (GetUpdatedBoneTransform)

public:
    // In-class inline: the original never calls it out of line.
    void AddFlags(unsigned int flags) { m_uiFlags |= flags; }      // name: guess
    void SetLocked(bool locked)
    {
        if (locked)
        {
            m_uiFlags |= 1;
        }
        else
        {
            m_uiFlags &= ~1;
        }
    }

public:
    // In-class inline: the original never calls it out of line.
    int GetID() const
    {
        return m_iID;
    }

public:

public:
    __declspec(dllexport) const char* GetName() const { return m_pData->m_szName; }

public:
    void ForceBoneUpdate();
    void GetTranslate(Toshi::TVector3& position);

public:
    void GetForwardX(Toshi::TVector3 &);
    void GetTranslateTest(Toshi::TVector3 &);

public:
    void GetEuler(Toshi::TVector3 &);

public:
    void GetQuaternion(Toshi::TQuaternion &);

public:
    void GetForward(Toshi::TVector3& direction);
    void GetForwardY(Toshi::TVector3& direction);
    void GetForwardZ(Toshi::TVector3& direction);
    void GetLocalMatrix(Toshi::TMatrix44& matrix);
    void SetLocator(AModelInstanceData* instance, int id);
    void ReleaseLocator();
};

#endif
