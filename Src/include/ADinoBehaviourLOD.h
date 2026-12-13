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

private:
    /* 0x04 */ int m_iState;

private:
    void SimFight(AActiveUnit* unit);

private:
    void UpdateDefend(AActiveUnit* unit);

public:
    ADinoBehaviourLOD();
    virtual ~ADinoBehaviourLOD();
};

#endif
