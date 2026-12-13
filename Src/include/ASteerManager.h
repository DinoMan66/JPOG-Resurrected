// ASteerManager (SimJP.exe): shared settings of the steering system.
#ifndef ASTEERMANAGER_H
#define ASTEERMANAGER_H
#include "TNodeList.h"
#include "TObject.h"

class APathElement;

class ASteerManager;
extern ASteerManager* g_85008c;

using Toshi::TClass;
using Toshi::TObject;

class ASteerManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASteerManager)

public:
    float GetOOLandScale() const;
    float GetLandScale() const;
    unsigned int GetLandSizeZ() const;
    static ASteerManager* GetSteerManager();

private:
    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ int m_iVisitStamp;
    /* 0x28 */ unsigned char m_unk28[0xD8];
    /* 0x100 */ int* m_piVisited;
    /* 0x104 */ unsigned char* m_apucPassability[4];
    /* 0x114 */ int m_iPassabilityWidth;
    /* 0x118 */ unsigned int m_uiLandSizeZ;
    /* 0x11C */ float m_fLandScale;
    /* 0x120 */ float m_fOOLandScale;

public:
    float GetPassabilityRaw(int cell, unsigned int layer) const;
    unsigned char GetBytePassabilityRaw(int cell, unsigned int layer) const;
    unsigned char GetBytePassability(int x, int y, unsigned int layer) const;

protected:
    void Visit(int node, unsigned int layer);
    int HasVisited(int node, unsigned int layer) const;

public:
    unsigned int GetLandSizeX() const;

public:
    void DiscardPath(Toshi::TNodeList<APathElement>* path);
};

#endif
