// ADebugMemUsage (SimJP.exe): only the empty destructor is written so far.
#ifndef ADEBUGMEMUSAGE_H
#define ADEBUGMEMUSAGE_H

class __declspec(dllexport) ADebugMemUsage
{
public:
    ~ADebugMemUsage();

public:
    ADebugMemUsage(char*);

private:
    /* 0x00 */ int m_aiUnk00[0x52];
};

#endif
