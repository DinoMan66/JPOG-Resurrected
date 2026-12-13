// AInstanceNode (SimJP.exe): a node holding a model instance.
#ifndef AINSTANCENODE_H
#define AINSTANCENODE_H

namespace Toshi
{
class TGFXFileInstanceObject;
}

struct AInstanceNodeModel
{
    /* 0x00 */ unsigned char m_unk00[0xC];
    /* 0x0C */ Toshi::TGFXFileInstanceObject* m_pInstance;
};

class AInstanceNode
{
public:
    Toshi::TGFXFileInstanceObject* GetInstance();

private:
    /* 0x00 */ AInstanceNodeModel* m_pModel;
};

#endif
