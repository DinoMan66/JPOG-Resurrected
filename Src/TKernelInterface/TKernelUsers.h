// TUser / TUserHandler / TRefCounted - kernel-internal declarations.
#ifndef TKERNELUSERS_H
#define TKERNELUSERS_H
#include "TRefCounted.h"

namespace Toshi {

class TUserHandler;

// A named user slot; the handler hands out ids (indices into its table) on registration.
class __declspec(dllexport) TUser
{
public:
    TUser(const char* name);
    TUser(const TUser& other);
    short GetUserID();
    short GetNameLength();
    const char* GetName();
    bool IsRegistered();
    short Register();
    void Deregister();

private:
    friend class TUserHandler;

    const char* m_pName;        // +0x00
    short m_sNameLength;        // +0x04
    short m_sUserID;            // +0x06  -1 while not registered
};

class __declspec(dllexport) TUserHandler
{
public:
    enum { MAX_USERS = 50 };

    short RegisterUser(TUser& user);
    void DeregisterUser(TUser& user);
    TUser* FindUser(const char* name);
    TUser* GetUser(int index);
    int GetUserCount();
    static TUserHandler& __stdcall GetSingleton();

protected:
    TUserHandler();
    ~TUserHandler() {}

private:
    friend class TUser;

    int m_iUserCount;                   // +0x00
    TUser* m_apUsers[MAX_USERS];        // +0x04
    static TUserHandler ms_oSingleton;
};

} // namespace Toshi
#endif
