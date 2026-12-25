// AApplication (SimJP.exe): the application object and its task tree.
#ifndef AAPPLICATION_H
#define AAPPLICATION_H

#include "TApplication.h"

class ARootTask;
class ADummyTask;

class __declspec(dllexport) AApplication : public Toshi::TApplication
{
public:
    ARootTask* GetRootTask() const;

public:
    virtual bool OnCreate(int argc, char** const argv);
    virtual bool OnDestroy();

public:
    /* 0x1C */ ARootTask* m_pRootTask;
    /* 0x20 */ ADummyTask* m_pInputRootTask;
    /* 0x24 */ ADummyTask* m_pUpdate1RootTask;
    /* 0x28 */ ADummyTask* m_pUpdate2RootTask;
    /* 0x2C */ ADummyTask* m_pUpdate3RootTask;
    /* 0x30 */ ADummyTask* m_pRenderRootTask;
    ADummyTask* GetRenderRootTask() const;
    ADummyTask* GetUpdate3RootTask() const;
    ADummyTask* GetUpdate2RootTask() const;
    ADummyTask* GetUpdate1RootTask() const;
    ADummyTask* GetInputRootTask() const;
};

extern AApplication g_oApplication;

#endif
