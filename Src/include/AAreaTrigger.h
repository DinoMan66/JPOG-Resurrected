// AAreaTrigger (SimJP.exe): a trigger that fires when something enters an area.
#ifndef AAREATRIGGER_H
#define AAREATRIGGER_H
#include "TObject.h"
#include "TVector.h"
#include "ACollider2D.h"
#include "ATrigger.h"
#include "TArray.h"

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;
class ALensFlareParticles;

class AAreaTrigger : public ATrigger
{
    TOSHI_DECLARE_CLASS(AAreaTrigger)

public:
    AAreaTrigger();

public:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool IsVisible() const
    {
        return m_apParticles.Count() > 0;
    }
    __declspec(dllexport) const Toshi::TVector2& GetTriggerPosition(const int& index)
    {
        return m_oAreaTrigger.GetPosition(index);
    }
    const Toshi::TVector2& GetTargetPos() const;
    void SetTargetPos(const Toshi::TVector2& position);

    virtual ~AAreaTrigger();
    void SetTriggerArea(Toshi::TVector2* points, int version);
    bool IsPositionInArea(const Toshi::TVector2& position);
    void SetVisible(bool visible);

protected:
    void DestroyParticles();
    void AddEdge(ALensFlareParticles* particles, const Toshi::TVector2& start, const Toshi::TVector2& end);
    virtual bool IsConditionMet(float deltaTime);

private:
    ACollider2D& GetAreaTrigger();
    void SetTargetPosToCenterOfArea();

private:
    /* 0x38 */ Toshi::TArray<ALensFlareParticles*> m_apParticles; // one for each edge, empty while hidden
    friend class AMusterTrigger;
    /* 0x48 */ ACollider2D m_oAreaTrigger;
    /* 0x8C */ Toshi::TVector2 m_oTargetPos;
public:
    virtual bool Serialise(ASaveData &);

public:
    virtual bool Deserialise(ASaveData &);
};

#endif
