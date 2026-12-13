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
    ADebugProfile();
};

#endif
