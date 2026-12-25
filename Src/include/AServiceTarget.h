// AServiceTarget (SimJP.exe): a job a member of staff can be sent to.
#ifndef ASERVICETARGET_H
#define ASERVICETARGET_H
#include "AUnit.h"
#include "TNodeList.h"

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;

class AServiceTarget : public Toshi::TObject, public Toshi::TNodeList<AServiceTarget>::TNode
{
public:
    float GetModifiedPriority(int index);
    void SetNumModPriorities(int count);

    TOSHI_DECLARE_CLASS(AServiceTarget)
    friend class AActualStaffControllerList;

public:
    enum TargetType { };

    // Inline in the original: AActualStaffControllerList reads the claimed flag (bit 0) without a call.
    __declspec(dllexport) bool IsClaimed() const
    {
        return (m_uiFlags & 1) != 0;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void Unclaim()
    {
        m_uiFlags &= ~1;
    }
    __declspec(dllexport) void Claim()
    {
        m_uiFlags |= 1;
    }
    void SetType(TargetType type);
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) TargetType GetType() const
    {
        return m_eType;
    }
    int GetBasePriority() const;
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void SetBasePriority(int priority)
    {
        m_iBasePriority = priority;
    }
    AUnit* GetUnit() const;

private:
    /* 0x10 */ int m_iBasePriority;
    /* 0x14 */ int m_iMaxModPriorities;
    /* 0x18 */ float* m_pfPriorityModifiers;
    /* 0x1C */ unsigned int m_uiFlags;
    /* 0x20 */ TargetType m_eType;
    /* 0x24 */ Toshi::TManagedPtr<AUnitProxy> m_oUnitProxy;

public:
    void SetPriorityModifier(int index, float modifier);



public:
    AServiceTarget();
    AServiceTarget(AUnit* unit, TargetType type, int priority, int numModPriorities);
    virtual ~AServiceTarget();

    // virtual functions in the original vtable order
public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    // overloads: the compiler lays these out in reverse, so IsMatch(AUnit*) is slot 5 as in the original
    virtual bool IsMatch(AServiceTarget&) const;
    virtual bool IsMatch(AUnit* unit) const;
    virtual bool IsValid() const;
    virtual Toshi::TVector3 const GetTargetPos() const;
    virtual bool IsUnitTarget() const;
};

#endif
