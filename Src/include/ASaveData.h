// ASaveData (SimJP.exe): a save file being read or written.
#ifndef ASAVEDATA_H
#define ASAVEDATA_H
#include "TPString.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

#include "TVector.h"

class PProperties;
namespace Toshi
{
class TFile;
class TCString;
}

class ASaveData : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASaveData)

public:
    enum SAVEDATA_ERROR { };
    enum SAVEFILE_TYPE { };

    bool IsClassVersionsAvailable() const;
    bool IsASCII() const;
    SAVEDATA_ERROR GetLastError();
    SAVEFILE_TYPE GetFileType() const;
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

private:
    /* 0x04 */ SAVEFILE_TYPE m_eFileType;
    /* 0x08 */ unsigned char m_unk08[4];
    /* 0x0C */ bool m_bClassVersionsAvailable;
    /* 0x0D */ unsigned char m_unk0D[0x4B];
    /* 0x58 */ PProperties* m_pProperties;
    /* 0x5C */ unsigned char m_unk5C[0x1C];
    /* 0x78 */ Toshi::TFile* m_pFile;
    /* 0x7C */ unsigned char m_unk7C[0x24];
    /* 0xA0 */ int m_iSaveSize;
    /* 0xA4 */ unsigned char m_unkA4[0x10];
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
            } else {
                value = defaultValue;
            }
        } else {
            GetValue(name, value);
        }
    }
    void GetValue(const char* name, bool& value, bool defaultValue)
    {
        // Text save files may lack a label: keep the default then.
        if (!m_eFileType) {
            if (!IsLabelValid(name)) {
                value = defaultValue;
            } else {
                GetValue(name, value);
            }
        } else {
            GetValue(name, value);
        }
    }
    void GetValue(const char* name, float& value, float defaultValue)
    {
        // Text save files may lack a label: keep the default then.
        if (!m_eFileType) {
            if (!IsLabelValid(name)) {
                value = defaultValue;
            } else {
                GetValue(name, value);
            }
        } else {
            GetValue(name, value);
        }
    }
    void StartSubSection(const char* name);
    void EndSubSection(const char* name);
    void PutValue(const char* name, const Toshi::TVector3& value);
    void PutValue(const char* name, const Toshi::TVector2& value);
    void PutValue(const char* name, const Toshi::TPCString& value);
    void PutValue(const char* name, const int* values, int count);
};

#endif
