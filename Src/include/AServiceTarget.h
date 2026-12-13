// AServiceTarget (SimJP.exe): a job a member of staff can be sent to.
#ifndef ASERVICETARGET_H
#define ASERVICETARGET_H
#include "AUnit.h"

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;

class AServiceTarget : public Toshi::TObject
{
public:
    void SetNumModPriorities(int count);

    TOSHI_DECLARE_CLASS(AServiceTarget)

public:
    enum TargetType { };

    bool IsClaimed() const;
    void Unclaim();
    void Claim();
    virtual bool IsUnitTarget() const;
    void SetType(TargetType type);
    TargetType GetType() const;
    int GetBasePriority() const;
    void SetBasePriority(int priority);
    AUnit* GetUnit() const;

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ int m_iBasePriority;
    /* 0x14 */ int m_iMaxModPriorities;
    /* 0x18 */ float* m_pfPriorityModifiers;
    /* 0x1C */ unsigned int m_uiFlags;
    /* 0x20 */ TargetType m_eType;
    /* 0x24 */ AUnitProxy* m_pUnitProxy;

public:
    void SetPriorityModifier(int index, float modifier);

public:
    virtual bool IsMatch(AUnit* unit) const;

public:
    virtual bool IsValid() const;

public:
    AServiceTarget();
    AServiceTarget(AUnit* unit, TargetType type, int priority, int flags);
    virtual ~AServiceTarget();

public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
};

#endif
