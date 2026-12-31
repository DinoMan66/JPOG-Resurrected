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
    virtual ~AAutoLoadingData();

public:
    AAutoLoadingData();

    enum LoadType { };

    void Initialise(const AUnit& unit);
    float GetVariableAsFloat(int index) const;
    int GetVariableAsInt(int index) const;

protected:
    const AParam& GetParam(int index) const;
    void SetParam(int index, const AParam& param);
    AParam& SetParam(int index);
private:
    void SetVariable(AParam& param, const AParamNamedType& type, const AUnit& unit, LoadType loadType);
protected:
    void SetVariable(int index, float value);
    void SetVariable(int index, int value);

private:
    /* 0x04 */ bool m_bUnk04;
    /* 0x08 */ AParams m_oParams;

    // virtual functions in the original vtable order
protected:
    virtual void Imp_Initialise(const AUnit& unit);
    AParamNamedType* FindVariableType(const Toshi::TPCString& name) const;
    virtual AParamNamedTypeArray* GetVariableTypeArray();
    virtual const AParamNamedTypeArray* GetVariableTypeArray() const;
    virtual LoadType GetLoadType() const;

protected:
    bool LoadFromIni(AUnit const &, char const *, Toshi::TPCString &);
    bool LoadFromIni(AUnit const &, char const *, float &);
    bool LoadFromIni(AUnit const &, char const *, int &);

public:
    static void __stdcall InitialiseAllToshiStatics();
};

#endif
