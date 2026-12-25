// AParticles (SimJP.exe): base class of every particle effect. The class itself is not exported: the slots with a name
// carry the one of the exported overrides (ARopeParticles, AShellParticles).
#ifndef APARTICLES_H
#define APARTICLES_H
#include "TVector.h"
#include "AParticleSystem.h"

class ARoadPoint;
class AUnit;

extern const unsigned char g_d52e10;      // the index that stands for no lens flare

class ALocator;

class AParticles
{
public:
    virtual ~AParticles();
    virtual void Initialize();
    virtual void Deinitialize();
    virtual unsigned int GetVertsPerNumParticles(unsigned int count);
    virtual AParticleSystem::MESH GetMeshType();
    virtual AUnit* GetOwner();                                // name: caller (StopOwnedParticles compares it with the unit)
    virtual unsigned int GetMaxNumParticles();                // name: guess (next to GetMinNumParticles, returns 0x04)
    virtual unsigned int GetMinNumParticles();
    virtual void vf8(unsigned short count);
    virtual void SetNumParticles(unsigned int count);       // name: guess (sets 0x04, at most 0x06)
    virtual float vf10();
    virtual void vf11(float minimum, float maximum);
    virtual bool IsVisible();
    virtual void SetMaterial(AParticleSystem::MATERIAL material); // name: caller (CreateRopeParticles passes MATERIAL_ROPE)
    virtual bool vf14();                                      // true: the system keeps it in the list drawn before the scene
    virtual bool Update(float deltaTime);
    virtual void Render();

    void SetPosition(const Toshi::TVector3& position)
    {
        m_oPosition = position;
    }
    unsigned int GetNumParticles() const
    {
        return m_usNumParticles;
    }
    AParticleSystem::MATERIAL GetMaterial()
    {
        return m_eMaterial;
    }

protected:
    /* 0x04 */ unsigned short m_usNumParticles;
    /* 0x06 */ unsigned short m_usMaxNumParticles;
    /* 0x08 */ Toshi::TVector3 m_oPosition;
    /* 0x14 */ int m_unk14;
    /* 0x18 */ AParticleSystem::MATERIAL m_eMaterial;
};

class AAvoidanceBeconParticles : public AParticles
{
public:
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20(bool waterSplash);                      // name: caller (only CreateWaterSplashParticles calls it)
};

class AFireParticles : public AParticles
{
public:
    void SetStartColour(const float* colour)
    {
        m_afStartColour[0] = colour[0];
        m_afStartColour[1] = colour[1];
        m_afStartColour[2] = colour[2];
        m_afStartColour[3] = colour[3];
    }
    void SetEndColour(const float* colour)
    {
        m_afEndColour[0] = colour[0];
        m_afEndColour[1] = colour[1];
        m_afEndColour[2] = colour[2];
        m_afEndColour[3] = colour[3];
    }
    void SetUnk4C(float value) { m_unk4C = value; }

    /* 0x1C */ unsigned char m_unk1C[0x30];
    /* 0x4C */ float m_unk4C;
    /* 0x50 */ unsigned char m_unk50[0x20];
    /* 0x70 */ float m_afStartColour[4];        // names: caller (AUnitVehicle::CreateFireParticles)
    /* 0x80 */ float m_afEndColour[4];
};

class ASmokeParticles : public AParticles
{
};

class ASplashParticles : public AParticles
{
public:
    virtual void vf17(const Toshi::TVector3& direction);    // name of the parameter: caller (CreateSplashParticles)
    virtual void vf18(float a);
    virtual void vf19(float a);
    virtual void vf20(int a, float b);
    virtual void vf21(float a);
    virtual void vf22(const float* colour);    // name of the parameter: caller (CreateSmokeParticles, m_afStartColour)
    virtual void vf23();
    virtual void vf24(const float* colour);    // m_afEndColour
    virtual void vf25();
    virtual void vf26();
    virtual void vf27(AUnit* owner);    // name of the parameter: caller (CreateDustParticles)
    virtual void vf28();
    virtual void vf29(bool a);
    virtual void vf30(bool a);

    void SetUnk4C(float value) { m_unk4C = value; }
    void SetUnkBC(float value) { m_unkBC = value; }
    void SetUnkC0(float value) { m_unkC0 = value; }
    void SetUnkC4(float value) { m_unkC4 = value; }
    void SetUnkC8(float value) { m_unkC8 = value; }

    /* 0x1C */ unsigned char m_unk1C[0x30];
    /* 0x4C */ float m_unk4C;
    /* 0x50 */ unsigned char m_unk50[8];
    /* 0x58 */ ALocator* m_pLocator;            // name: caller (CreateDustParticles)
    /* 0x5C */ unsigned char m_unk5C[0x60];
    /* 0xBC */ float m_unkBC;
    /* 0xC0 */ float m_unkC0;
    /* 0xC4 */ float m_unkC4;
    /* 0xC8 */ float m_unkC8;
};

class AButterflyParticles : public AParticles
{
};

class ACloudParticles : public AParticles
{
public:
    /* 0x1C */ unsigned char m_unk1C[0x50];
    /* 0x6C */ const Toshi::TVector3* m_pUnk6C;
    /* 0x70 */ float m_unk70;
};

class AElectricFenceParticles : public AParticles
{
public:
    void f6b52c0(int kind);

    /* 0x1C */ int m_unk1C;
    /* 0x20 */ bool m_bUnk20;
};

class AFireDisasterParticles : public AParticles
{
};

class ALandModelParticles : public AParticles
{
public:
    void f6ba020(ARoadPoint* roadPoint);
};

class ALensFlareGroupParticles : public AParticles
{
public:
    void f6bb4d0(int type, unsigned char index);

    /* 0x1C */ unsigned char m_unk1C[0x30];
    /* 0x4C */ int m_unk4C;
    /* 0x50 */ int m_unk50;
    /* 0x54 */ float m_unk54;
};

class ALensFlareLocatorParticles : public AParticles
{
public:
    virtual void vf17();
    virtual void vf18(AUnit* owner);

    // names: guess (AUnitHelicopter::SetRender)
    void FadeIn(float time)
    {
        m_fFadeSpeed = 1.0f / time;
        m_iFadingOut = 0;
    }
    void FadeOut(float time)
    {
        m_fFadeSpeed = 1.0f / time;
        m_iFadingOut = 1;
    }

    /* 0x1C */ int m_unk1C;
    /* 0x20 */ int m_iFadingOut;
    /* 0x24 */ unsigned char m_unk24[0x24];
    /* 0x48 */ float m_fFadeSpeed;
};

class ADebrisParticles : public AParticles
{
public:
    void f6b3b00(int kind);
    void f6b3bb0(const Toshi::TVector3& direction, float a);

    /* 0x1C */ unsigned char m_unk1C[0x40];
    /* 0x5C */ Toshi::TVector3 m_oUnk5C;
    /* 0x68 */ Toshi::TVector3 m_oUnk68;
};

class AMistParticles : public AParticles
{
public:
    virtual void vf17(float a, float b, float c);
};

class APuffCloudParticles : public AParticles
{
public:
    void f6c0b40(bool enabled);
};

class ALensFlareParticles : public AParticles
{
};

class AMusterPulseParticles : public AParticles
{
};

class ATornadoParticles : public AParticles
{
public:
    void f6cb440(AUnit* unit);
};

#endif
