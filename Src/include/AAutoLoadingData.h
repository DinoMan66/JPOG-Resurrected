// AAutoLoadingData (SimJP.exe): settings that are filled in from the property files.
#ifndef AAUTOLOADINGDATA_H
#define AAUTOLOADINGDATA_H
#include "TObject.h"
#include "AParam.h"
#include "AParams.h"

class AParamNamedTypeArray;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class AAutoLoadingData : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAutoLoadingData)

public:
    enum LoadType { };

    float GetVariableAsFloat(int index) const;

protected:
    virtual LoadType GetLoadType() const;
    const AParam& GetParam(int index) const;
    void SetParam(int index, const AParam& param);
    AParam& SetParam(int index);
    void SetVariable(int index, float value);
    void SetVariable(int index, int value);
    virtual const AParamNamedTypeArray* GetVariableTypeArray() const;
    virtual AParamNamedTypeArray* GetVariableTypeArray();
    virtual void Imp_Initialise(const AUnit& unit);

private:
    /* 0x04 */ unsigned char m_unk04[4];
    /* 0x08 */ AParams m_oParams;
};

#endif
