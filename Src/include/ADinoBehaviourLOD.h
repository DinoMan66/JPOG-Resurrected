// ADinoBehaviourLOD (SimJP.exe): one level of detail of dinosaur behaviour.
#ifndef ADINOBEHAVIOURLOD_H
#define ADINOBEHAVIOURLOD_H
#include "ABehavoirSimLOD.h"
#include "TObject.h"

class AActiveUnit;

using Toshi::TClass;
using Toshi::TObject;

class ADinoBehaviourLOD : public ABehavoirSimLOD
{
    TOSHI_DECLARE_CLASS(ADinoBehaviourLOD)

private:
    void UpdateDirective(AActiveUnit* unit);
    void UpdateMate(AActiveUnit* unit);
    void UpdatePlay(AActiveUnit* unit);
    void UpdateTerritory(AActiveUnit* unit);
    void UpdateCommunicate(AActiveUnit* unit);

private:
    /* 0x04 */ int m_iState;

private:
    void SimFight(AActiveUnit* unit);
    void UpdateGeneral(AActiveUnit* unit);
    void UpdateHunger(AActiveUnit* unit);
    void UpdateThirst(AActiveUnit* unit);
    void UpdateSleep(AActiveUnit* unit);
    void UpdateDefecate(AActiveUnit* unit);
    void UpdateExhaustion(AActiveUnit* unit);
    void UpdateFlee(AActiveUnit* unit);

private:
    void UpdateDefend(AActiveUnit* unit);

public:
    ADinoBehaviourLOD();
    virtual ~ADinoBehaviourLOD();

private:
    /* 0x08 */ float m_fDeltaTime;
public:
    virtual void UpdateBehaviour(AActiveUnit *, ADrivesEnumeration::DRIVES_ENUMERATION, float);
};

#endif
