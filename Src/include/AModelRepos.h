// AModelRepos (SimJP.exe): the store of loaded models.
#ifndef AMODELREPOS_H
#define AMODELREPOS_H
#include "TObject.h"
#include "TNodeList.h"
#include "TVector.h"
#include "TCString.h"
#include "AInstanceNode.h"

namespace Toshi
{
class TGFXFileObject;
class TResource;
}

struct AModelReposInitData;

struct __declspec(dllexport) AModel : public Toshi::TNodeList<AModel>::TNode
{
    /* 0x0C */ Toshi::TGFXFileObject* m_pGFXFile;                      // name: caller (CreateNewModelInstanceDirect)
    /* 0x10 */ AInstanceNodeModel* m_pMainInstance;                    // name: caller (GetNumMainInstances)
    /* 0x14 */ Toshi::TNodeList<AInstanceNodeModel> m_oVisibleInstances;
    /* 0x24 */ Toshi::TNodeList<AInstanceNodeModel> m_oFreeInstances;
    /* 0x34 */ int m_iNumUsers;                                        // name: caller (UnloadAllUnusedModels)
    /* 0x38 */ unsigned int m_uiUID;
    /* 0x3C */ Toshi::TCString m_oName;                                // name: caller (GetModel)
    /* 0x44 */ Toshi::TVector3* m_pRootNodeOffset;
    /* 0x48 */ Toshi::TVector3 m_oRootNodeRotOffset;
};

using Toshi::TClass;
using Toshi::TObject;

class AModelRepos : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AModelRepos)

public:
    AModelRepos();
    virtual ~AModelRepos();
    AModel* LoadModel(const Toshi::TCString& name);
    const AModel* GetModel(const Toshi::TCString& name);
    bool UnloadAllModels();
    bool UnloadAllUnusedModels();
    bool SetRootNodeOffset(AModel* model, const Toshi::TVector3& offset);
    bool SetRootNodeRotOffset(AModel* model, const Toshi::TVector3& offset);
    bool IsRootNodeSetup(AModel* model);
    AInstanceNode* InstantiateModel(AModel* model, Toshi::TResource* parent);
    void DeInstantiateModel(AInstanceNode* node, bool main);
    AInstanceNode* InstantiateVisibleModel(AInstanceNode* node);
    AInstanceNode* RemoveInvisibleModel(AInstanceNode* node);
    Toshi::TGFXFileInstanceObject* CreateNewModelInstanceDirect(unsigned int uid, Toshi::TResource* parent);
    void DestroyModelInstanceDirect(Toshi::TGFXFileInstanceObject* instance);
    void PurgeInvisibleModels();
    void SetMainInstanceVisibilty();
    int GetNumMainInstances();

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

private:
    Toshi::TCString GetUniqueName(AModel* model);

    /* 0x14 */ int m_unk14;
    /* 0x18 */ int m_unk18;
    /* 0x1C */ Toshi::TResource* m_pSystemResource;                    // name: caller (the constructor asks the renderer for it)

private:
    bool GetBaseName(Toshi::TCString const&, Toshi::TCString&);
};

#endif
