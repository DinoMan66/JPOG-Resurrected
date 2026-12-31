// APhotoAlbum (SimJP.exe): the photographs taken in the park and their scores.
#ifndef APHOTOALBUM_H
#define APHOTOALBUM_H
#include "TObject.h"
#include "TCString.h"
#include "TNodeList.h"
#include "TVector.h"
#include "AParkStatistics.h"

using Toshi::TClass;
using Toshi::TObject;

class APhotoAnalyser;

class APhotoAlbum : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(APhotoAlbum)

public:
    virtual ~APhotoAlbum();
    APhotoAlbum();

public:
    // One of the photographs that a mission asks for. The class is not exported. name: guess (AddPhotoObjective)
    class APhotoObjective : public Toshi::TNodeList<APhotoObjective>::TNode, public Toshi::TObject
    {
    public:
        APhotoObjective() : m_iCount(1000), m_unk1C(0), m_bHasState(false), m_unk21(false) {}
        virtual ~APhotoObjective() {}

        /* 0x10 */ Toshi::TPCString m_oName;
        /* 0x14 */ Toshi::TPCString m_oState;
        /* 0x18 */ int m_iCount;
        /* 0x1C */ int m_unk1C;
        /* 0x20 */ bool m_bHasState;
        /* 0x21 */ bool m_unk21;
    };

    enum DinoImageState { };
    class APhoto : public Toshi::TObject, public Toshi::TNodeList<APhoto>::TNode
    {
    public:
        int f5bf390();
        float f5bf3a0();

        APhoto();
        void f5bf330(const int& index);
        void f5bf380(const int& price);
        void f5bf3b0(const float& score);
        bool f5beae0(const Toshi::TCString& type, int& count);
        bool f5bebb0(const Toshi::TCString& type, const Toshi::TCString& state, int& count);
        bool f5bed40(DinoImageState state, int& count);
        void f5be960(const Toshi::TCString& type, const Toshi::TCString& name, DinoImageState state);

        const short& f5bf340();
        bool f5bf350();

        /* 0x10 */ unsigned char m_unk10[0x20];
        /* 0x30 */ bool m_bSaveable;
        /* 0x34 */ int m_unk34;
    };

public:
    __declspec(dllexport) void SetEnablePhotoAlbumDialog(bool enable)
    {
        m_bDialogEnabled = enable;
    }
    __declspec(dllexport) bool IsPhotoAlbumDialogEnabled()
    {
        return m_bDialogEnabled;
    }
    __declspec(dllexport) bool TexturesAreCached()
    {
        return (m_ucFlags & 1) == 0;
    }
    __declspec(dllexport) APhotoAnalyser* GetPhotoAnalyser()
    {
        return m_pAnalyser;
    }
    __declspec(dllexport) const int& GetObjectiveScore()
    {
        return m_iObjectiveScore;
    }
    __declspec(dllexport) const float& GetPenalty()
    {
        return m_fPenalty;
    }
    void ResetPenalty();
    __declspec(dllexport) void SetMaxPhotoCount(const int& count)
    {
        m_iMaxPhotoCount = count;
    }
    __declspec(dllexport) int MaxPhotoCount()
    {
        return m_iMaxPhotoCount;
    }
    void AdjustPenalty(const float& amount, bool subtract);
    int GetAccumulatedPhotoScores();
    void ResetAlbum(bool reset);
    bool HasTakenPhotoOfDinosaurType(const Toshi::TCString& type, int& count, int score, int distance);
    bool HasTakenPhotoOfDinosaurType(const Toshi::TCString& type, const Toshi::TCString& state, int& count);
    bool RemovePhotoObjective(const Toshi::TCString& name);
    bool RemovePhotoObjective(const Toshi::TCString& name, const Toshi::TCString& state);
    friend class AMission;
    friend class AVisRideComponent;

private:
    void FreeCachedPhotoTextures();
    void CheckPhotoReward();
    static bool __stdcall OnQuarterlyUpdate(APhotoAlbum* album, AParkStatistics* statistics, AParkStatistics::ParkStatisticsEvent* event);
public:
    void CacheAllPhotosTextures();
    bool IsPhotoMarkedAsSaveable(const int& index);
    void SetSaveable(const int& index, bool saveable);
    void SetObjectiveScore(const int& score);
    int PhotoCount();
    bool HasMetRequirements();
    bool AddPhotoObjective(const Toshi::TCString& name, const Toshi::TCString& state, const int& count);
    bool AddPhotoObjective(const Toshi::TCString& name, const int& count);
    float GetPhotoScore(const int& index);
    float GetPhotoCost(const int& index);

private:
    APhoto* GetPhotoFromIndex(const int& index);

    /* 0x04 */ int m_iMaxPhotoCount;
    /* 0x08 */ int m_iCurrentPhoto;                       // name: guess (the number of the newest photograph)
    /* 0x0C */ Toshi::TNodeList<APhoto> m_oPhotos;
    /* 0x1C */ Toshi::TNodeList<APhoto> m_oDeletedPhotos; // name: caller (ScheduleDeletePhoto)
    /* 0x2C */ APhotoAnalyser* m_pAnalyser;
    /* 0x30 */ short m_sEmptyTexture;               // name: guess (GetPhotoTextureID returns it when there is no picture)
    /* 0x32 */ unsigned char m_unk32[6];
    /* 0x38 */ int m_iObjectiveScore;
    /* 0x3C */ unsigned char m_ucFlags;
    /* 0x3D */ unsigned char m_unk3D[3];
    /* 0x40 */ Toshi::TNodeList<APhotoObjective> m_oObjectives;       // name: caller (AddPhotoObjective)
    /* 0x50 */ float m_fPenalty;
    /* 0x54 */ bool m_bDialogEnabled;

private:
    /* 0x58 */ Toshi::TArray<int> m_aiRewardScores;      // name: string "RewardScores" (Serialise) // not recovered yet
    /* 0x68 */ Toshi::TListener<APhotoAlbum, AParkStatistics, AParkStatistics::ParkStatisticsEvent> m_oStatisticsListener;

private:
    void SetPhotoScore(float const &, int const &);

public:
    bool Create();
    bool CreateNewPhoto(int &);
    bool HasTakenPhotoOfDinosaur(DinoImageState, int &);
    void AnalyseTakenPhoto(Toshi::TVector2 const &, Toshi::TVector2 const &, float const &);
    bool ScheduleDeletePhoto(int const &);
    void RunScheduledDeletions();
    void AddDinosaurToCurrentPhoto(Toshi::TCString const &, Toshi::TCString const &, DinoImageState);
    void SetPhotoPrice(int const &, int const &);
    APhoto * GetCurrentPhoto();

public:
    short GetPhotoTextureID(const int&, bool);

public:
    bool Serialise(ASaveData&);
    bool Deserialise(ASaveData&);

public:
    void AddPlayerRewardScore(const int&);
};

#endif
