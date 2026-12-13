// AKinematicsObstructionArray (SimJP.exe): an array of obstructions.
#ifndef AKINEMATICSOBSTRUCTIONARRAY_H
#define AKINEMATICSOBSTRUCTIONARRAY_H

class AKinematicsObstructionArray
{
public:
    int Size() const;

private:
    /* 0x00 */ unsigned char m_unk00[0x4];
    /* 0x04 */ int m_iSize;

public:
    class AKinematicsObstruction* operator[](int index);

private:
    /* 0x08 */ unsigned char m_unk08[0x4];
    /* 0x0C */ class AKinematicsObstruction** m_ppObstructions;
};

#endif
