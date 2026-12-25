// AKinematicsObstructionArray (SimJP.exe): an array of obstructions.
#ifndef AKINEMATICSOBSTRUCTIONARRAY_H
#define AKINEMATICSOBSTRUCTIONARRAY_H

#include "TVector.h"

class AKinematicsObstructionArray
{
public:
    AKinematicsObstructionArray();
    AKinematicsObstructionArray(const AKinematicsObstructionArray& other);
    ~AKinematicsObstructionArray();
    AKinematicsObstructionArray& operator=(const AKinematicsObstructionArray& other);
    int Size() const;

private:
    /* 0x00 */ int m_unk00;                 // set to 10 by the constructor
    /* 0x04 */ int m_iSize;

public:
    class AKinematicsObstruction* operator[](int index);

private:
    /* 0x08 */ int m_unk08;
    /* 0x0C */ class AKinematicsObstruction** m_ppObstructions;

public:
    void AffectUnit(Toshi::TVector3 const &, Toshi::TVector3 &, Toshi::TVector3 &);
    float GetEarlyStopRadius(Toshi::TVector3 const &);

public:
    void DeleteAll();
};

#endif
