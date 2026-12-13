// AModelRepos (SimJP.exe): the store of loaded models.
#ifndef AMODELREPOS_H
#define AMODELREPOS_H
#include "TObject.h"
#include "TNodeList.h"
#include "TVector.h"

struct AModelReposInitData;

struct AModel : public Toshi::TNodeList<AModel>::TNode
{
    /* 0x0C */ unsigned char m_unk0C[0x14];
    /* 0x20 */ int m_iNumVisible;
    /* 0x24 */ unsigned char m_unk24[0xC];
    /* 0x30 */ int m_iNumFree;
    /* 0x34 */ unsigned char m_unk34[0x4];
    /* 0x38 */ unsigned int m_uiUID;
    /* 0x3C */ unsigned char m_unk3C[0x8];
    /* 0x44 */ Toshi::TVector3* m_pRootNodeOffset;
    /* 0x48 */ Toshi::TVector3 m_oRootNodeRotOffset;
};

using Toshi::TClass;
using Toshi::TObject;

class AModelRepos : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AModelRepos)

public:
    bool UnloadModel(unsigned int uid);
    const AModel* GetModel(unsigned int uid);
    int GetNumVisibleInstances();
    int GetNumFreeInstances();
    const Toshi::TVector3& GetRootNodeRotOffset(AModel* model);
    const Toshi::TVector3& GetRootNodeOffset(AModel* model);

private:
    /* 0x04 */ Toshi::TNodeList<AModel> m_oModels;

public:
    void PreCacheModels();
    bool Create(const AModelReposInitData& data);
};

#endif
