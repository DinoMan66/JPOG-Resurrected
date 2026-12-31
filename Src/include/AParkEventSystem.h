// AParkEventSystem (SimJP.exe): the list of park events shown to the player.
#ifndef APARKEVENTSYSTEM_H
#define APARKEVENTSYSTEM_H
#include "TManagedPtr.h"
#include "TVector.h"
#include "TObject.h"
#include "TTask.h"
#include "TNodeList.h"
#include "TPString.h"
#include "TArray.h"
#include "TLString.h"
#include "TRandom.h"
#include "AParkEvent.h"
#include "PPropertyValue.h"
class ASaveData;

class PPropertyValue;

// Removes the waiting messages of another event when its parameters agree
class AParkEventFilter : public Toshi::TNodeList<AParkEventFilter>::TNode
{
public:
    explicit AParkEventFilter(int eventID) : m_iEventID(eventID), m_aParams(10) {}

    /* 0x0C */ int m_iEventID;                          // name: caller (ApplyFilter)
    /* 0x10 */ Toshi::TArray<int> m_aParams;            // the indices of the parameters that must agree
};

class AParkEventInfo
{
public:
    // The text of the event the n-th time that it happens
    struct Message
    {
        Message() {}
        Message(int occurrence, const Toshi::TLString& text) : m_iOccurrence(occurrence), m_oText(text) {}

        /* 0x0 */ int m_iOccurrence;                    // name: caller (ComputeEventMessage)
        /* 0x4 */ Toshi::TLString m_oText;
    };

    enum
    {
        FOLDERTYPE_FILTER = 10                          // name: caller (AddEvent); only applies the filters, no message
    };

    AParkEventInfo();
    int GetPriority() const { return m_iPriority; }

    /* 0x00 */ Toshi::TPCString m_oName;   // name: guess, compared by EventNameToId
    /* 0x04 */ int m_iID;                  // name: guess, returned by EventNameToId
    /* 0x08 */ int m_iPriority;                         // name: string "Priority" of its folder
    /* 0x0C */ int m_iType;                             // name: string "Type" of its folder
    /* 0x10 */ Toshi::TArray<Message> m_aMessages;
    /* 0x20 */ Toshi::TArray<PPropertyValue> m_aParams;  // name: string "param"; not empty: the event needs the name and the number of the building
    /* 0x30 */ float m_fInterval;                       // name: caller (AddLocationEvent)
    /* 0x34 */ const Toshi::TClass* m_pDialogClass;     // name: string "dialog"
    /* 0x38 */ float m_fLifetime;                       // name: caller (RemoveExpiredEvents)
    /* 0x3C */ Toshi::TNodeList<AParkEventFilter> m_oFilters;
    /* 0x4C */ int m_iNumOccurrences;                   // name: caller (AddLocationEvent)
    /* 0x50 */ float m_fNextTime;                       // name: caller (AddLocationEvent)
};

class AUnitProxy;

class AParkEventSystem;
extern AParkEventSystem* g_850084;

using Toshi::TClass;
using Toshi::TObject;

class PPropertyValue;

class AParkEventSystem : public Toshi::TTask
{
    friend class ADefaultState;
    friend class AMailReadingState;
    TOSHI_DECLARE_CLASS(AParkEventSystem)

public:
    AParkEventSystem();
    void RemoveAllEvents();
    int EventNameToId(const Toshi::TPCString& name);

public:
    class Folder : public Toshi::TNodeList<Folder>::TNode
    {
    public:
        Folder(int priority, int type) : m_iPriority(priority), m_iType(type) {}
        ~Folder();
        int GetPriority() const { return m_iPriority; }
        int GetType() const { return m_iType; }

        /* 0x0C */ int m_iPriority;                     // name: string "Priority"
        /* 0x10 */ int m_iType;                         // name: string "Type"
        /* 0x14 */ Toshi::TNodeList<AParkEvent> m_oEvents;
    };

    ~AParkEventSystem();
    Toshi::TNodeList<Folder>& GetFolders();
    AParkEventInfo* GetParkEventInfo(int index);
    int GetFolderCount() const;
    static AParkEventSystem* GetParkEventSystem();

private:
    /* 0x24 */ Toshi::TEmitter<AParkEventSystem, AParkEvent> m_oEventAddedEmitter;     // name: caller (AddEvent)
    /* 0x30 */ Toshi::TEmitter<AParkEventSystem, AParkEvent> m_oEventRemovedEmitter;   // name: caller (RemoveEvent)
    /* 0x3C */ Toshi::TEmitter<AParkEventSystem, Folder> m_oFolderAddedEmitter;  // thrown by AddFolder (name invented)
    /* 0x48 */ Toshi::TEmitter<AParkEventSystem, Folder> m_oFolderRemovedEmitter;      // name: caller (RemoveFolder)
    /* 0x54 */ Toshi::TNodeList<Folder> m_oFolders;
    /* 0x64 */ Toshi::TRandom m_oRandom;
    /* 0xF8 */ float m_fUntilExpiryCheck;                                              // name: caller (OnUpdate)
    /* 0xFC */ AParkEventInfo* m_pParkEventInfos;
    static float ms_fMessageLifeTime[3];                // one for each priority

private:
    bool LoadEventInfo();

public:
    virtual bool OnCreate();
    virtual void OnDestroy();
    virtual void OnActivate();
    virtual void OnDeactivate();

public:

public:
    int CountTotalMessages();

public:
    bool IsFolderSetEmpty() const;

public:
    void AddLocationEvent(int type, const Toshi::TVector3& position);
    void AddLocationEvent(int type, const Toshi::TVector3& position, const PPropertyValue* values, int count);
    void AddFolder(Folder* folder);
    // The meaning of the last three arguments is not known yet.
    void AddEvent(int type, bool unk3, unsigned int unk4, float unk5);
    void AddEvent(int type, const PPropertyValue& value, bool unk3, unsigned int unk4, float unk5);
    void AddEvent(int type, const PPropertyValue& value1, const PPropertyValue& value2, bool unk3, unsigned int unk4, float unk5);
    void AddEvent(int type, const PPropertyValue& value1, const PPropertyValue& value2, const PPropertyValue& value3, bool unk3, unsigned int unk4, float unk5);
    void AddEvent(int type, const PPropertyValue* values, int count, bool unk3, unsigned int unk4, float unk5);

private:
    /* 0x100 */ Toshi::TNodeList<AParkEvent> m_oWaitingEvents;                         // name: guess (OnUpdate)
public:
    virtual bool OnUpdate(float);

public:
    void AddUnitEvent(int event, Toshi::TManagedPtr<AUnitProxy> unit, const PPropertyValue& parameter);

public:
    void AddUnitEvent(int event, Toshi::TManagedPtr<AUnitProxy> unit);
    void AddUnitEvent(int event, Toshi::TManagedPtr<AUnitProxy> unit, const PPropertyValue& value1, const PPropertyValue& value2);
    void AddUnitEvent(int event, Toshi::TManagedPtr<AUnitProxy> unit, const PPropertyValue& value1, const PPropertyValue& value2, const PPropertyValue& value3);
    void AddUnitEvent(int event, Toshi::TManagedPtr<AUnitProxy> unit, const PPropertyValue* values, int count);
    void AddLocationEvent(int type, const Toshi::TVector3& position, const PPropertyValue& value);
    void AddLocationEvent(int type, const Toshi::TVector3& position, const PPropertyValue& value1, const PPropertyValue& value2);
    void AddLocationEvent(int type, const Toshi::TVector3& position, const PPropertyValue& value1, const PPropertyValue& value2, const PPropertyValue& value3);
    void RemoveEvent(AParkEvent* event);
    void RemoveFolder(Folder* folder);
    void FindEventIndex(AParkEvent* event, int& index, int& count);
    int CountUnreadMessages();
    bool SerialiseMessages(ASaveData& data, Folder* folder);
    bool DeserialiseMessages(ASaveData& data, Folder* folder);

private:
    void AddEvent(AParkEvent* event);
    Folder* FindMatchingFolder(AParkEvent* event);
    Folder* FindParentFolder(AParkEvent* event);
    void AddEventToFolder(AParkEvent* event, Folder* folder);
    Toshi::TLString ComputeEventMessage(AParkEventInfo& info);
    int FindStringIndex(const Toshi::TPCString& name, Toshi::TPCString* names, int count);
    void PlayEventSound(AParkEvent* event);
    void ApplyFilter(AParkEventInfo* info, const PPropertyValue* values);
    void ApplyFilter(AParkEventInfo* info, const PPropertyValue* values, AParkEventFilter* filter);
    void ApplyFilter(AParkEventInfo* info, const PPropertyValue* values, Toshi::TManagedPtr<AUnitProxy> unit);
    void ApplyFilter(AParkEventInfo* info, const PPropertyValue* values, Toshi::TManagedPtr<AUnitProxy> unit, AParkEventFilter* filter);

public:
    bool SerialiseFolders(ASaveData &);
    bool DeserialiseFolders(ASaveData &);

public:
    bool Serialise(ASaveData &);
    bool Deserialise(ASaveData &);
};

#endif
