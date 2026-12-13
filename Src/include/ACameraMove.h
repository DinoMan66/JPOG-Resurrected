// ACameraMove (SimJP.exe): the scripted camera moves and the transitions between them. Only the class registration functions are decompiled so
// far; members and each direct base class (declared as Toshi::TObject, the root of every registered class) are not recovered yet.
#ifndef ACAMERAMOVE_H
#define ACAMERAMOVE_H
#include "TVector.h"
#include "TObject.h"

namespace Toshi
{
class TVector3;
}

namespace Toshi
{
class TQuaternion;
}

class ASaveData;

namespace ACameraMove
{
using Toshi::TClass;
using Toshi::TObject;

struct DynamicCameraUpdateEvent;

class Camera : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(Camera)

public:
    Camera();

private:
    /* 0x04 */ Toshi::TVector3 m_oPosition;
    /* 0x10 */ Toshi::TQuaternion m_oFacing;
    /* 0x20 */ float m_fFieldOfView;

public:
    float GetFieldOfView() const;
    void SetFrom(const Camera& camera);
    bool Serialise(ASaveData& data);
    void SetFieldOfView(float fieldOfView);
    bool Deserialise(ASaveData& data);

public:
    void GetFacing(Toshi::TQuaternion&) const;
    void GetFacing(Toshi::TVector3& direction) const;

public:
    void SetFacing(Toshi::TQuaternion const&);

public:
    Toshi::TVector3 const& GetPosition() const;

public:
    void SetPosition(Toshi::TVector3 const&);
};

class Transition : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(Transition)

public:
    __declspec(dllexport) Transition() {}
    __declspec(dllexport) Transition(const Transition& other) : Toshi::TObject(other) {}
    __declspec(dllexport) virtual ~Transition() {}
    virtual void GetStartFrame(Camera& camera);
    virtual void GetEndFrame(Camera& camera);
    virtual float GetLength();
    virtual void GetFrameData(float time, Camera& camera);
    virtual bool Serialise(ASaveData&);
    virtual bool Deserialise(ASaveData&);
};

class SequenceTransition : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(SequenceTransition)

public:
    SequenceTransition();

private:
    /* 0x04 */ unsigned char m_unk04[0x4];
    /* 0x08 */ int m_iNumTransitions;
    /* 0x0C */ unsigned char m_unk0C[0x4];
    /* 0x10 */ Transition** m_ppTransitions;

public:
    int GetNumTransitions() const;
    Transition* operator[](int index);
};

class TimeScaleTransition : public Transition
{
    TOSHI_DECLARE_CLASS(TimeScaleTransition)

public:
    TimeScaleTransition();
    TimeScaleTransition(const TimeScaleTransition& other);
    virtual float GetLength();

private:
    /* 0x04 */ Transition* m_pChild;
    /* 0x08 */ float m_fTimeScale;
    /* 0x0C */ int m_unk0C;

public:
    TimeScaleTransition(Transition* transition, float timeScale);

private:
    void SetTimeScale(float timeScale);
};

class ReverseTransition : public Transition
{
    TOSHI_DECLARE_CLASS(ReverseTransition)

public:
    __declspec(dllexport) ReverseTransition();

private:
    /* 0x04 */ Transition* m_pChild;
    /* 0x08 */ float m_fLength;

public:
    virtual float GetLength();
    virtual void GetStartFrame(Camera& camera);
    virtual void GetEndFrame(Camera& camera);

public:
    ReverseTransition(Transition* transition);
};

class DirectTransition : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(DirectTransition)

public:
    DirectTransition();

private:
    /* 0x04 */ Camera m_oStartFrame;
    /* 0x28 */ Camera m_oEndFrame;
    /* 0x4C */ float m_fLength;

public:
    virtual float GetLength();

public:
    void SetTime(float time);
    void SetStartFrame(const Camera& camera);
    void SetEndFrame(const Camera& camera);
    virtual void GetStartFrame(Camera& camera);
    virtual void GetEndFrame(Camera& camera);

public:
    virtual bool Deserialise(ASaveData& data);
    virtual bool Serialise(ASaveData& data);
};

class StaticCameraTransition : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(StaticCameraTransition)

public:
    __declspec(dllexport) StaticCameraTransition() {}

private:
    /* 0x04 */ Camera m_oCamera;

public:
    virtual void GetStartFrame(Camera& camera);
    virtual void GetEndFrame(Camera& camera);

public:
    ACameraMove::Camera& GetCamera();

public:
    ACameraMove::Camera const& GetCamera() const;

public:
    virtual bool Serialise(ASaveData&);

public:
    virtual void GetFrameData(float, ACameraMove::Camera&);

public:
    virtual float GetLength();
};

class DynamicCameraTransition : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(DynamicCameraTransition)

public:
    DynamicCameraTransition() : m_oUpdateEmitter(this) {}

private:
    /* 0x04 */ Toshi::TEmitter<DynamicCameraTransition, DynamicCameraUpdateEvent> m_oUpdateEmitter;
    /* 0x10 */ Camera m_oCamera;

public:
    virtual bool Serialise(ASaveData& data);

public:
    ACameraMove::Camera& GetCamera();

public:
    ACameraMove::Camera const& GetCamera() const;

public:
    virtual float GetLength();
};

class BlendInOutTransition : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(BlendInOutTransition)

public:
    BlendInOutTransition();
    BlendInOutTransition(const BlendInOutTransition& other);

private:
    /* 0x04 */ int m_unk04;
    /* 0x08 */ int m_unk08;
    /* 0x0C */ float m_unk0C;
    /* 0x10 */ float m_unk10;
};

class BlendOutTransition : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(BlendOutTransition)

public:
    BlendOutTransition() : m_unk04(0), m_unk08(0), m_unk0C(0.0f), m_unk10(0.0f) {}

private:
    /* 0x04 */ int m_unk04;
    /* 0x08 */ int m_unk08;
    /* 0x0C */ float m_unk0C;
    /* 0x10 */ float m_unk10;
};

class BlendTransition : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(BlendTransition)

public:
    BlendTransition();
    BlendTransition(const BlendTransition& other);

private:
    /* 0x04 */ int m_unk04;
    /* 0x08 */ int m_unk08;
    /* 0x0C */ float m_unk0C;
    /* 0x10 */ float m_unk10;
};

class AttachmentTransition : public Transition
{
    TOSHI_DECLARE_CLASS(AttachmentTransition)

public:
    AttachmentTransition();
    AttachmentTransition(const AttachmentTransition& other);

private:
    /* 0x04 */ int m_unk04;
    /* 0x08 */ int m_unk08;
    /* 0x0C */ float m_unk0C;
    /* 0x10 */ float m_unk10;

public:
    virtual bool Deserialise(ASaveData&);

public:
    virtual bool Serialise(ASaveData&);

public:
    virtual ~AttachmentTransition();
};

class HermiteKey : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(HermiteKey)

public:
    /* 0x04 */ unsigned char m_unk04[0x34];
    /* 0x38 */ float m_unk38;
};

class HermiteTransition : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(HermiteTransition)

public:
    HermiteTransition();

private:
    /* 0x04 */ unsigned char m_unk04[0x8];
    /* 0x0C */ ACameraMove::HermiteKey* m_pFirstKey;
    /* 0x10 */ ACameraMove::HermiteKey* m_pLastKey;
    /* 0x14 */ int m_unk14;

public:
    virtual float GetLength();
    ACameraMove::HermiteKey* GetLastKey();

public:
    ACameraMove::HermiteKey* GetFirstKey();
};

class ReferenceTransition : public Transition
{
    TOSHI_DECLARE_CLASS(ReferenceTransition)

public:
    __declspec(dllexport) ReferenceTransition() : m_pChild(0) {}
    __declspec(dllexport) ReferenceTransition(Transition* child) : m_pChild(child) {}
    ReferenceTransition(const ReferenceTransition& other);
    virtual void GetStartFrame(Camera& camera);
    virtual void GetEndFrame(Camera& camera);
    virtual float GetLength();
    virtual void GetFrameData(float time, Camera& camera);

private:
    /* 0x04 */ Transition* m_pChild;

public:
    virtual bool Serialise(ASaveData&);
    virtual bool Deserialise(ASaveData&);
    virtual void SetChild(Transition* child);

public:
    virtual ~ReferenceTransition();
};

} // namespace ACameraMove

#endif
