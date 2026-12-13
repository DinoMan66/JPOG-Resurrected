// APrimComposite (SimJP.exe): a primitive made of other primitives.
#ifndef APRIMCOMPOSITE_H
#define APRIMCOMPOSITE_H
#include "TVector.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class APrimComposite : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(APrimComposite)

public:
    struct Child
    {
        /* 0x00 */ unsigned char m_unk00[0x140];
    };

public:
    int GetChildCount() const;

private:
    /* 0x04 */ unsigned char m_unk04[0x8];
    /* 0x0C */ int m_iChildCount;
    /* 0x10 */ unsigned char m_unk10[4];
    /* 0x14 */ Child* m_pChildren;
public:
    const Child& GetChild(int index) const;

public:
    virtual void GetBoundingSphere(Toshi::TSphere& sphere) const;
};

#endif
