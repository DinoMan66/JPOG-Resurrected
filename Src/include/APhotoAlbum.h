// APhotoAlbum (SimJP.exe): the photographs taken in the park and their scores.
#ifndef APHOTOALBUM_H
#define APHOTOALBUM_H
#include "TObject.h"
#include "TCString.h"

using Toshi::TClass;
using Toshi::TObject;

class APhotoAnalyser;

class APhotoAlbum : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(APhotoAlbum)

public:
    class APhoto
    {
    public:
        int f5bf390();
        float f5bf3a0();

        /* 0x00 */ unsigned char m_unk00[0x8];
        /* 0x08 */ APhoto* m_pNext;
        /* 0x0C */ unsigned char m_unk0C[0x24];
        /* 0x30 */ bool m_bSaveable;
    };

public:
    void SetEnablePhotoAlbumDialog(bool enable);
    bool IsPhotoAlbumDialogEnabled();
    bool TexturesAreCached();
    APhotoAnalyser* GetPhotoAnalyser();
    const int& GetObjectiveScore();
    const float& GetPenalty();
    void ResetPenalty();
    void SetMaxPhotoCount(const int& count);
    int MaxPhotoCount();
    void AdjustPenalty(const float& amount, bool subtract);
    int GetAccumulatedPhotoScores();
    int f5bf880();
    void f5bd990(bool reset);
    friend class AMission;
    friend class AVisRideComponent;

private:
    void FreeCachedPhotoTextures();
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
    /* 0x08 */ unsigned char m_unk08[0x8];
    /* 0x10 */ APhoto* m_pFirstPhoto;
    /* 0x14 */ unsigned char m_unk14[0x4];
    /* 0x18 */ int m_iPhotoCount;
    /* 0x1C */ unsigned char m_unk1C[0x10];
    /* 0x2C */ APhotoAnalyser* m_pAnalyser;
    /* 0x30 */ unsigned char m_unk30[8];
    /* 0x38 */ int m_iObjectiveScore;
    /* 0x3C */ unsigned char m_ucFlags;
    /* 0x40 */ unsigned char m_unk40[0x10];
    /* 0x50 */ float m_fPenalty;
    /* 0x54 */ bool m_bDialogEnabled;
};

#endif
