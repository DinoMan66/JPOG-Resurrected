// AParkEventSystem (SimJP.exe): the list of park events shown to the player.
#ifndef APARKEVENTSYSTEM_H
#define APARKEVENTSYSTEM_H
#include "TVector.h"
#include "TObject.h"
#include "TNodeList.h"

class AParkEventInfo
{
public:
    unsigned char m_unk00[0x54];
};

class AParkEventSystem;
extern AParkEventSystem* g_850084;

using Toshi::TClass;
using Toshi::TObject;

class PPropertyValue;

class AParkEventSystem : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AParkEventSystem)

public:
    class Folder : public Toshi::TNodeList<Folder>::TNode
    {
    public:
        /* 0x0C */ unsigned char m_unk0C[0x14];
        /* 0x20 */ int m_unk20;
    };

    ~AParkEventSystem();
    Toshi::TNodeList<Folder>& GetFolders();
    AParkEventInfo* GetParkEventInfo(int index);
    int GetFolderCount() const;
    static AParkEventSystem* GetParkEventSystem();

private:
    /* 0x04 */ unsigned char m_unk04[0x50];
    /* 0x54 */ Toshi::TNodeList<Folder> m_oFolders;
    /* 0x64 */ unsigned char m_unk64[0x98];
    /* 0xFC */ AParkEventInfo* m_pParkEventInfos;

private:
    bool LoadEventInfo();

public:
    virtual bool OnCreate();

public:

public:
    int CountTotalMessages();

public:
    bool IsFolderSetEmpty() const;

public:
    void AddLocationEvent(int type, const Toshi::TVector3& position);
    void AddLocationEvent(int type, const Toshi::TVector3& position, const PPropertyValue* values, int count);
};

#endif
