// AConstants (SimJP.exe): the game wide tuning constants.
#ifndef ACONSTANTS_H
#define ACONSTANTS_H
#include "TObject.h"
#include "TVector.h"

namespace AConstantTypes
{
enum eIntConstants { };
enum eVector3Constants { };
enum eFloatConstants { };
}

using Toshi::TClass;
using Toshi::TObject;

class AConstants
{
public:
    static void __stdcall Initialise();
    static int ms_aiIntConstants[];
    static float ms_afFloatConstants[];

    __declspec(dllexport) static int GetIntConstant(AConstantTypes::eIntConstants constant)
    {
        return ms_aiIntConstants[constant];
    }
    __declspec(dllexport) static float GetFloatConstant(AConstantTypes::eFloatConstants constant)
    {
        return ms_afFloatConstants[constant];
    }

private:
    static Toshi::TVector3 m_aVector3Constants[];

public:
    __declspec(dllexport) static const Toshi::TVector3& __stdcall GetVector3Constant(AConstantTypes::eVector3Constants constant)
    {
        return m_aVector3Constants[constant];
    }

public:
    ~AConstants();

public:
    AConstants();
};

#endif
