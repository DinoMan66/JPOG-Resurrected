// AAreaTrigger (SimJP.exe): a trigger that fires when something enters an area.
#ifndef AAREATRIGGER_H
#define AAREATRIGGER_H
#include "TObject.h"
#include "TVector.h"
#include "ACollider2D.h"

using Toshi::TClass;
using Toshi::TObject;

class AAreaTrigger : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAreaTrigger)

public:
    bool IsVisible() const;
    const Toshi::TVector2& GetTriggerPosition(const int& index);
    const Toshi::TVector2& GetTargetPos() const;
    void SetTargetPos(const Toshi::TVector2& position);

protected:
    virtual bool IsConditionMet(float deltaTime);

private:
    ACollider2D& GetAreaTrigger();

private:
    /* 0x04 */ unsigned char m_unk04[0x38];
    /* 0x3C */ int m_iVisibility;
    /* 0x40 */ unsigned char m_unk40[0x8];
    /* 0x48 */ ACollider2D m_oAreaTrigger;
    /* 0x8C */ Toshi::TVector2 m_oTargetPos;
};

#endif
