// ATriggerManager (SimJP.exe): the manager of the triggers.
#ifndef ATRIGGERMANAGER_H
#define ATRIGGERMANAGER_H
#include "ATrigger.h"
#include "TCString.h"
#include "TNodeList.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;

class ATriggerManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ATriggerManager)

public:
    virtual ~ATriggerManager();
    ATriggerManager();
    int GetTriggerCount();
    int AddTrigger(ATrigger* trigger);
    void DeleteTrigger(const int& index);
    void DeleteTrigger(const Toshi::TCString& name);
    ATrigger* GetTriggerFromIndex(const int& index);
    ATrigger* GetTriggerFromName(const Toshi::TCString& name);
    Toshi::TEmitter<ATrigger, ATriggerEvent>& GetTriggerEventEmitter(const int& index);
    Toshi::TEmitter<ATrigger, ATriggerEvent>& GetTriggerEventEmitter(const Toshi::TCString& name);
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);

private:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) ATrigger* GetTriggerNodeFromIndex(const int& index)
    {
        if (index >= m_oTriggers.Count())
        {
            return 0;
        }
        int i = 0;
        Toshi::TNodeList<ATrigger>::Iterator it = m_oTriggers.Begin();
        for (; i < index; i++)
        {
            ++it;
        }
        return it.Get();
    }

    /* 0x04 */ Toshi::TNodeList<ATrigger> m_oTriggers;
    /* 0x14 */ float m_fUnk14;

public:
    bool OnUpdate(float deltaTime);
};

extern ATriggerManager* g_850040;

#endif
