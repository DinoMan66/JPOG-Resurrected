// AFeatureInfo (SimJP.exe): a feature of the park that research unlocks.
#ifndef AFEATUREINFO_H
#define AFEATUREINFO_H
#include "TNodeList.h"
#include "TObject.h"
#include "TPString.h"
#include "TMap.h"

class ASaveData;
class AActiveUnit;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class AFeatureInfo : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFeatureInfo)

public:
    // Thrown when a feature changes
    struct FeatureChangeEvent
    {
        /* 0x00 */ unsigned int m_uiFlags;       // bit 0: the feature is available now (AResearchManager::OnFeatureChange)
        /* 0x04 */ Toshi::TPCString m_oName;
    };

    AFeatureInfo();
    Toshi::TEmitter<AFeatureInfo, FeatureChangeEvent>* GetFeatureChangeEmitter()        // name: caller (AGUISystem::OnActivate)
    {
        return &m_oFeatureChangeEmitter;
    }
    virtual ~AFeatureInfo();
    void SetFeatureAllowed(const Toshi::TPCString& feature, bool allowed);
    void SetFeatureAvailable(const Toshi::TPCString& feature, bool available);
    bool IsFeatureAvailable(const Toshi::TPCString& feature);

private:
    /* 0x04 */ Toshi::TEmitter<AFeatureInfo, FeatureChangeEvent> m_oFeatureChangeEmitter;   // name: caller (thrown on every change)
    /* 0x10 */ Toshi::TMap<Toshi::TPCString, unsigned int, Toshi::TComparator<Toshi::TPCString> > m_oFeatures;   // name -> flags (bit 0: not allowed, bit 1: not available)
public:
    bool IsFeatureAllowed(const Toshi::TPCString& feature);
    void ClearAll();
};

#endif
