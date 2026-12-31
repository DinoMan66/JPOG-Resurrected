// ASaveData (SimJP.exe): a save file being read or written.
#ifndef ASAVEDATA_H
#define ASAVEDATA_H
#include "TPString.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

#include "TVector.h"
#include "PProperties.h"
#include "TCString.h"
#include "TLString.h"
#include "TNodeList.h"
#include "TQList.h"
#include "TDateTime.h"
#include "PPropertyValue.h"
#include "TMap.h"

class AUnitComponent;
class AEnclosureAnalyser;
class PProperties;
class PPropertyReader;
class PPropertyWriter;
namespace Toshi
{
class TFile;
class TCString;
class TWString;
}

class ASafariAnimationLink;
class ADinoInfo;
class AGameController;
class AMissionController;
class ASafariPoint;
class AMusterDinoType;
class AServiceTarget;
class AUnitIcons;
class ATrigger;

class ACamera;
class ACameraManager;
class AParkManager;
class AUnitManager;

class ARoadPath;
class MiniGameParamListNode;
class AHeadOfficePerformanceData;
namespace ACameraMove
{
class HermiteKey;
class Transition;
}

class AFossilHuntGroundSet;
class AFossilHuntRegion;
class ABuildingAnimation;
class ACleanerControllerList;
class ARangerControllerList;
class AActualStaffControllerList;
class ARoadNetwork;
class AParkTime;
class AParkInfo;
class APlayerInfo;
class ACorporateInfo;
class ADNAManager;
class AResearchManager;
class AAwardManager;
class AFossilHuntManager;
class AWallManager;
class APhotoAlbum;
class ATriggerManager;
class AParkEventSystem;
class AWeatherManager;
class AMiniGameController;
class AParkStatistics;
class AScriptMoveManager;
class ARootTask;

class __declspec(dllexport) ASaveData : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASaveData)

public:
    virtual ~ASaveData();

public:
    bool Deserialise();
    ASaveData(bool unk = false);   // CreateObject passes 0

    // Copies of the object templates for the animation links of a safari point. Not exported, names unknown.
    bool f61ed30(ASafariPoint* point);            // writes a point of the network
    bool f61f9c0(ASafariAnimationLink* link);     // reads the link
    bool f61fa70(ASafariAnimationLink* link);     // writes the link

    // Copies of the object templates for the game and mission controllers. Not exported, names unknown.
    bool f47d860(AGameController* controller);    // writes the game controller
    bool f47d7d0(AMissionController* controller); // writes the mission controller
    bool f47d740(AGameController* controller);    // reads the game controller
    bool f47d6b0(AMissionController* controller); // reads the mission controller

    // Copies of the object templates for an enclosure analyser. Not exported, names unknown.
    bool f4f7820(AEnclosureAnalyser& analyser);
    bool f512840(Toshi::TArray<ACameraMove::Transition*>& transitions);
    bool f4f78b0(AEnclosureAnalyser& analyser);
    // Copies of the object templates for a unit component. Not exported, names unknown.
    bool f4e1240(AUnitComponent* component);
    bool f4e12d0(AUnitComponent* component);
    // A copy of the object template for the unit icons. Not exported, name unknown.
    bool f4a29f0(AUnitIcons* icons);              // writes the icons

    // Copies of the object templates for the parts of the game controller and the active camera. Not exported, names unknown.
    bool f483160(ARootTask* rootTask);            // reads the root task
    bool f472d90(AParkManager* parkManager);      // write the object
    bool f472d00(ACameraManager* cameraManager);
    // Copies of the object template for the parts of the park (AParkManager::Serialise). Not exported, names unknown.
    bool f5d3cf0(ACleanerControllerList* object);
    bool f5d3c60(ARangerControllerList* object);
    bool f5d3bd0(AActualStaffControllerList* object);
    bool f5d3b40(ARoadNetwork* object);
    bool f5d3ab0(AParkTime* object);
    bool f5d3a20(AParkInfo* object);
    bool f5d3990(APlayerInfo* object);
    bool f5d3900(ACorporateInfo* object);
    bool f5d3870(ADNAManager* object);
    bool f5d37e0(AResearchManager* object);
    bool f5d3750(AAwardManager* object);
    bool f5d36c0(AFossilHuntManager* object);
    bool f5d3630(AWallManager* object);
    bool f5d35a0(APhotoAlbum* object);
    bool f5d3510(ATriggerManager* object);
    bool f5d3480(AParkEventSystem* object);
    bool f5d33f0(AWeatherManager* object);
    bool f5d3360(AMiniGameController* object);
    bool f5d32d0(AParkStatistics* object);
    bool f5d3240(AScriptMoveManager* object);
    // The same for reading them back (AParkManager::Deserialise)
    bool f5d31b0(ACleanerControllerList* object);
    bool f5d3120(ARangerControllerList* object);
    bool f5d3090(AActualStaffControllerList* object);
    bool f5d3000(ARoadNetwork* object);
    bool f5d2f70(AParkTime* object);
    bool f5d2ee0(AParkInfo* object);
    bool f5d2e50(APlayerInfo* object);
    bool f5d2dc0(ACorporateInfo* object);
    bool f5d2d30(ADNAManager* object);
    bool f5d2ca0(AResearchManager* object);
    bool f5d2c10(AAwardManager* object);
    bool f5d2b80(AFossilHuntManager* object);
    bool f5d2af0(AWallManager* object);
    bool f5d2a60(APhotoAlbum* object);
    bool f5d29d0(ATriggerManager* object);
    bool f5d2940(AParkEventSystem* object);
    bool f5d28b0(AWeatherManager* object);
    bool f5d2820(AMiniGameController* object);
    bool f5d2790(AParkStatistics* object);
    bool f5d2700(AScriptMoveManager* object);
    bool f472be0(AParkManager* parkManager);      // read the object
    bool f472b50(ACameraManager* cameraManager);
    bool f472ac0(AUnitManager* unitManager);
    // Copies of the object template for a dig site and a building animation. Not exported, names unknown.
    bool f594a70(AFossilHuntRegion* digSite);
    bool f5949e0(AFossilHuntRegion* digSite);      // reads the dig site
    bool f4c97c0(ABuildingAnimation* animation);
    bool f4c9670(ABuildingAnimation* animation);   // reads the animation when its section is there
    // An object of any class in a section that has the name of its class. names: guess
    template <class T>
    void PutObject(T& object)
    {
        StartSubSection(Toshi::TCString(object.GetClass().GetName()).GetString(0));
        object.Serialise(*this);
        EndSubSection(Toshi::TCString(object.GetClass().GetName()).GetString(0));
    }
    template <class T>
    void GetObject(T& object)
    {
        StartSubSection(Toshi::TCString(object.GetClass().GetName()).GetString(0));
        object.Deserialise(*this);
        EndSubSection(Toshi::TCString(object.GetClass().GetName()).GetString(0));
    }
    bool f692220(Toshi::TNodeList<MiniGameParamListNode>& lists);
    bool f691f40(Toshi::TNodeList<MiniGameParamListNode>& lists);
    void f635440(ARoadPath* path);
    bool f472c70(AUnitManager* unitManager);
    void f5983d0(AFossilHuntRegion* region);                                 // write the object (AFossilHuntManager::Serialise)
    void f598340(AFossilHuntGroundSet* groundSet);
    void f5127b0(ACameraMove::Transition* transition);                        // write the object
    void f512720(ACameraMove::Transition* transition);                        // read the object
    void f512c60(Toshi::TNodeList<ACameraMove::HermiteKey>& keys);
    void f512980(Toshi::TNodeList<ACameraMove::HermiteKey>& keys);
    void f5cbdb0(AHeadOfficePerformanceData* data);
    void f5cbd20(AHeadOfficePerformanceData* data);
    bool f50d1a0(ACamera* camera);
    bool f50d110(ACamera* camera);                // reads the camera

    // Copies of the object and list templates for the photographs (APhotoAlbum::Deserialise). Not exported, names unknown.
    template <class T>
    bool f5c0340(T* photo);                                 // reads a photograph
    template <class T>
    bool f5c0060(Toshi::TNodeList<T>& list);                // reads the list of photographs
    template <class T>
    bool f5bfd80(Toshi::TNodeList<T>& list);                // reads the list of objectives

    // Copies of the object templates for a dinosaur species. Not exported, names unknown.
    bool f600100(ADinoInfo* info);                // reads the species
    bool f600190(ADinoInfo* info);                // writes the species

    // Copies of the list templates for triggers and the dinosaurs they want. Not exported, names unknown.
    bool f6ad1f0(Toshi::TNodeList<ATrigger>& list);            // reads the list
    bool f6ad4e0(Toshi::TNodeList<ATrigger>& list);            // writes the list
    bool f6ac380(Toshi::TNodeList<AMusterDinoType>& list);     // reads the list
    bool f6ac670(Toshi::TNodeList<AMusterDinoType>& list);     // writes the list

    // Copies of the list templates for service targets. Not exported, names unknown.
    bool f4e9050(Toshi::TNodeList<AServiceTarget>& list);     // reads the list
    bool f4e9330(Toshi::TNodeList<AServiceTarget>& list);     // writes the list

public:
    enum SAVEDATA_ERROR { };
    enum SAVEFILE_TYPE { };

    bool IsClassVersionsAvailable() const
    {
        return m_bClassVersionsAvailable;
    }
    bool IsASCII() const
    {
        return m_eFileType == 0;
    }
    SAVEDATA_ERROR GetLastError()
    {
        return m_eLastError;
    }
    SAVEFILE_TYPE GetFileType() const
    {
        return m_eFileType;
    }
    int GetSaveSize() const;
    bool GetValue(const char* name, unsigned int& value);
    void PutValue(const char* name, const unsigned int& value);
    void PutValue(const char* name, const int& value);
    void PutValue(const char* name, const unsigned short& value);
    void PutValue(const char* name, const unsigned char& value);
    void PutValue(const char* name, const signed char& value);
    void PutValue(const char* name, const bool& value);
    void PutValue(const char* name, const Toshi::TQuaternion& value);
    bool GetValue(const char* name, int& value);
    bool GetValue(const char* name, unsigned short& value);
    bool GetValue(const char* name, signed char& value);
    bool GetValue(const char* name, unsigned char& value);
    bool GetValue(const char* name, bool& value);
    bool GetValue(const char* name, float& value);
    bool GetValue(const char* name, Toshi::TQuaternion& value);
    unsigned short GetClassVersionMajor(const Toshi::TClass& c);
    unsigned short GetClassVersionMinor(const Toshi::TClass& c);
    unsigned int GetClassVersion(const Toshi::TClass& c);
    bool IsEndOfSubSection();

private:
    // Where the reading goes on after a sub section
    class OuterSection : public Toshi::TNodeList<OuterSection>::TNode
    {
    public:
        OuterSection()
            : m_itCurValue(0)
        {
        }
        ~OuterSection() {}

        /* 0x0C */ Toshi::TQList<PProperties::PProperty>::Iterator m_itCurValue;
    };

    void TestCurValueLabel(const char* name);
    void TestCurValueLabel(const char* name, unsigned int& index);
    PProperties* CreateSubProperty(PProperties* properties, const char* name);
    PProperties* CreateSubProperty(PProperties* properties, const char* name, unsigned int index);
    PProperties* GetSubProperty(PProperties* properties, const char* name);
    PProperties* GetSubProperty(PProperties* properties, const char* name, unsigned int& index);
    const PPropertyValue* GetCurPropertyValue(const char* name);
    void PostFixFileName(Toshi::TCString& name, int index);
    Toshi::TCString CreateFullFileName(const Toshi::TCString& directory, const Toshi::TCString& fileName, int index);

    static Toshi::TPCString sm_psHeaderBlockName;
    static Toshi::TPCString sm_psClassBlockName;
    static Toshi::TPCString sm_psDataBlockName;
    static Toshi::TPCString sm_psOurHeader;
    static Toshi::TPCString sm_psOurVersion;
    static Toshi::TPCString sm_psName;
    static Toshi::TPCString sm_psVersion;
    static Toshi::TPCString sm_psPlayerMoney;
    static Toshi::TPCString sm_psGameYear;
    static Toshi::TPCString sm_psGameMonth;
    static Toshi::TPCString sm_psParkRating;
    static Toshi::TPCString sm_psSaveName;
    static Toshi::TPCString sm_psLocalTime1;
    static Toshi::TPCString sm_psLocalTime2;
    static Toshi::TPCString sm_psFreePlay;
    static Toshi::TPCString sm_psNumBinarySubFiles;
    static bool sm_bInitialisedStatics;                         // names: guess (Open and CreateNew fill the names on first use)
    static void InitialiseStatics();

public:
    bool CreateNull(int unk1, int unk2, const Toshi::TCString& name);
    bool Open(const Toshi::TCString& directory, const Toshi::TCString& fileName, const Toshi::TWString& name);
    bool WriteHeaderBlock();
    bool ReadHeaderBlock();
    bool WriteClassBlock();
    bool ReadClassBlock();
    void Destroy();
    Toshi::TFile* CreateBinarySubFile(Toshi::TCString& name);
    Toshi::TFile* OpenBinarySubFile(Toshi::TCString& name);
    void StartSubSection(const char* name, unsigned int& index);
    int GetHeaderPlayerMoney() const;
    int GetHeaderGameYear() const;
    int GetHeaderGameMonth() const;
    float GetHeaderParkRating() const;
    Toshi::TPWString GetHeaderDisplayName() const;
    Toshi::TLString GetHeaderSaveType() const;
    bool GetHeaderSaveDate(Toshi::TDateTime& date) const;
    void AddSaveSize(Toshi::TFile* file);
    bool GetValue(const char* name, PPropertyValue& value);
    void PutValue(const char* name, const PPropertyValue& value);
    bool GetValue(const char* name, Toshi::TLString& value);
    void PutValue(const char* name, const Toshi::TLString& value);
    bool GetValue(const char* name, Toshi::TPWString& value);
    void PutValue(const char* name, const Toshi::TPWString& value);
    bool GetValue(const char* name, int* values, int maxCount, int& count);
    bool GetValue(const char* name, unsigned int* values, int count);
    void PutValue(const char* name, const unsigned int* values, int count);
    bool GetValue(const char* name, Toshi::TPCString* values, int count);
    void PutValue(const char* name, const Toshi::TPCString* values, int count);

private:
    /* 0x04 */ SAVEFILE_TYPE m_eFileType;
    /* 0x08 */ int m_iMode;                                     // 0 while writing, -1 when closed; name: guess
    /* 0x0C */ bool m_bClassVersionsAvailable;
    /* 0x10 */ Toshi::TWString m_oName;                         // name: string "Name"
    /* 0x18 */ Toshi::TCString m_oFileName;                     // name: caller (CreateFullFileName)
    /* 0x20 */ Toshi::TCString m_oDirectory;                    // name: caller (CreateFullFileName)
    /* 0x28 */ int m_unk28;
    /* 0x2C */ int m_unk2C;
    /* 0x30 */ int m_iNumBinarySubFiles;                        // name: sm_psNumBinarySubFiles
    /* 0x34 */ PPropertyWriter* m_pWriter;
    /* 0x38 */ PPropertyReader* m_pReader;
    /* 0x3C */ PProperties* m_pHeaderBlock;                     // name: sm_psHeaderBlockName
    /* 0x40 */ PProperties* m_pClassBlock;                      // name: sm_psClassBlockName
    /* 0x44 */ PProperties* m_pDataBlock;                       // name: sm_psDataBlockName
    /* 0x48 */ Toshi::TNodeList<OuterSection> m_oOuterSections; // name: caller (StartSubSection)
    /* 0x58 */ PProperties* m_pProperties;
    /* 0x5C */ Toshi::TQList<PProperties::PProperty>::Iterator m_itCurValue;
    /* 0x60 */ bool m_unk60;
    /* 0x64 */ Toshi::TMap<Toshi::TPCString, unsigned int, Toshi::TComparator<Toshi::TPCString> > m_oClassVersions;    // names: function (GetClassVersion)
    /* 0x74 */ Toshi::TFile* m_pNullFile;                       // measures the save; name: caller (CreateNull)
    /* 0x78 */ Toshi::TFile* m_pFile;
    /* 0x7C */ int m_iGameYear;                                 // name: string "GameYear"
    /* 0x80 */ int m_iGameMonth;                                // name: string "GameMonth"
    /* 0x84 */ int m_iPlayerMoney;                              // name: string "PlayerMoney"
    /* 0x88 */ float m_fParkRating;                             // name: string "ParkRating"
    /* 0x8C */ Toshi::TWString m_oDisplayName;                  // name: caller (GetHeaderDisplayName)
    /* 0x94 */ Toshi::TPCString m_oSaveName;                    // name: string "SaveName"
    /* 0x98 */ Toshi::TDateTime m_oSaveDate;                    // name: caller (GetHeaderSaveDate)
    /* 0xA0 */ int m_iSaveSize;
    /* 0xA4 */ int m_unkA4;
    /* 0xA8 */ int m_unkA8;
    /* 0xAC */ int m_unkAC;
    /* 0xB0 */ unsigned char m_unkB0;
    /* 0xB1 */ unsigned char m_unkB1[0x3];
    /* 0xB4 */ SAVEDATA_ERROR m_eLastError;

public:
    void PutValue(const char* name, const float& value);
    void PutValue(const char* name, const float* values, int count);

public:
    bool GetValue(const char* name, float* values, int count);

public:
    bool GetValue(const char* name, Toshi::TVector3& value);
    bool GetValue(const char* name, Toshi::TVector2& value);
    bool IsLabelValid(const char* name);
    bool GetValue(const char* name, bool* values, int count);
    void PutValue(const char* name, const bool* values, int count);
    bool GetValue(const char* name, Toshi::TCString& value);
    void PutValue(const char* name, const Toshi::TCString& value);
    void GetValue(const char* name, int& value, int defaultValue)
    {
        // Text save files may lack a label: keep the default then.
        if (!m_eFileType) {
            if (IsLabelValid(name)) {
                GetValue(name, value);
                return;
            }
            value = defaultValue;
            return;
        }
        GetValue(name, value);
    }
    void GetValue(const char* name, Toshi::TPCString& value, const Toshi::TPCString& defaultValue)
    {
        // Text save files may lack a label: keep the default then.
        if (!m_eFileType) {
            if (IsLabelValid(name)) {
                GetValue(name, value);
                return;
            }
            value = defaultValue;
            return;
        }
        GetValue(name, value);
    }
    void GetValue(const char* name, bool& value, bool defaultValue)
    {
        // Text save files may lack a label: keep the default then.
        if (!m_eFileType) {
            if (IsLabelValid(name)) {
                GetValue(name, value);
                return;
            }
            value = defaultValue;
            return;
        }
        GetValue(name, value);
    }
    void GetValue(const char* name, float& value, float defaultValue)
    {
        // Text save files may lack a label: keep the default then.
        if (!m_eFileType) {
            if (IsLabelValid(name)) {
                GetValue(name, value);
                return;
            }
            value = defaultValue;
            return;
        }
        GetValue(name, value);
    }
    void GetValue(const char* name, unsigned char& value, unsigned char defaultValue)
    {
        // Text save files may lack a label: keep the default then.
        if (!m_eFileType) {
            if (IsLabelValid(name)) {
                GetValue(name, value);
                return;
            }
            value = defaultValue;
            return;
        }
        GetValue(name, value);
    }
    void GetValue(const char* name, signed char& value, signed char defaultValue)
    {
        // Text save files may lack a label: keep the default then.
        if (!m_eFileType) {
            if (IsLabelValid(name)) {
                GetValue(name, value);
                return;
            }
            value = defaultValue;
            return;
        }
        GetValue(name, value);
    }
    void StartSubSection(const char* name);
    void EndSubSection(const char* name);
    void PutValue(const char* name, const Toshi::TVector3& value);
    void PutValue(const char* name, const Toshi::TVector2& value);
    void PutValue(const char* name, const Toshi::TPCString& value);
    bool GetValue(const char* name, Toshi::TPCString& value);
    void PutValue(const char* name, const int* values, int count);
    bool GetValue(const char* name, int* values, int count);
    bool GetValue(const char* name, Toshi::TWString& value);
    void PutValue(const char* name, const Toshi::TWString& value);

private:
    bool TransferFile(Toshi::TFile* source, Toshi::TFile* destination, int size, unsigned char* buffer);

public:
    bool Serialise();

public:
    bool CreateNew(const Toshi::TCString& directory, const Toshi::TCString& name, const Toshi::TWString& displayName, SAVEFILE_TYPE type);
};

#endif
