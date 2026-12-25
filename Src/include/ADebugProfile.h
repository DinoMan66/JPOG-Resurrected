// ADebugProfile (SimJP.exe): timing points for profiling; empty in the shipped game.
#ifndef ADEBUGPROFILE_H
#define ADEBUGPROFILE_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ADebugProfile
{
public:
    void Reset();
    void Print(const char* name);
    void End();
    void Point(const char* name);
    void Start();

public:
    ~ADebugProfile();

public:
    // In-class inline: the original never calls it where a profile is a static local.
    __declspec(dllexport) ADebugProfile() {}
};

#endif
