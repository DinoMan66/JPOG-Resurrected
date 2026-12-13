// AApplication (SimJP.exe): the application object and its task tree.
#ifndef AAPPLICATION_H
#define AAPPLICATION_H

class ARootTask;
class ADummyTask;

class AApplication
{
public:
    ARootTask* GetRootTask() const;
public:
    /* 0x00 */ unsigned char m_unk00[0x1C];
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
