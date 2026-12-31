// AKinematicsObstructionArray (SimJP.exe): an array of obstructions.
#ifndef AKINEMATICSOBSTRUCTIONARRAY_H
#define AKINEMATICSOBSTRUCTIONARRAY_H

#include "TArray.h"
#include "TVector.h"

class AKinematicsObstruction;
class PProperties;

// Exported as a whole: `delete` expands to the destructor and tfree (AUnitRoadBuilding::InitialiseUnitSpecific)
class __declspec(dllexport) AKinematicsObstructionArray
{
public:
    AKinematicsObstructionArray();
    ~AKinematicsObstructionArray();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) int Size() const
    {
        return m_oObstructions.Count();
    }

private:
    /* 0x00 */ Toshi::TArray<AKinematicsObstruction*> m_oObstructions;

public:
    AKinematicsObstruction* operator[](int index);

public:
    void AffectUnit(Toshi::TVector3 const &, Toshi::TVector3 &, Toshi::TVector3 &);
    float GetEarlyStopRadius(Toshi::TVector3 const &);

public:
    void DeleteAll();
    bool Initialise(const Toshi::TVector3& position, const Toshi::TVector3& facing, const PProperties* properties);
};

#endif
