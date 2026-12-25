// AGeomTemplate and AGeomTemplateInstance (SimJP.exe): the collision shapes of a kind of unit and of one object.
#ifndef AGEOMTEMPLATE_H
#define AGEOMTEMPLATE_H
#include "AGeom.h"
#include "TArray.h"
#include "TObject.h"
#include "TPString.h"

class AAnimatableObject;
class AGeomTemplateInstance;

class AGeomTemplate : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGeomTemplate)
    friend class AGeomTemplateInstance;

public:
    // A shape that follows a bone. The original does not name it: name guess (AddBoneGeom).
    struct BoneGeom
    {
        /* 0x00 */ AGeom* m_pGeom;
        /* 0x04 */ Toshi::TPCString m_oBoneName;
        /* 0x08 */ int m_iBone;
    };

    AGeomTemplate();
    virtual ~AGeomTemplate();
    void AddBoneGeom(AGeom* geom, const Toshi::TPCString& boneName);
    void AddGeom(AGeom* geom);
    AGeomTemplateInstance* CreateInstance(AAnimatableObject* object) const;

private:
    /* 0x04 */ int m_iRevision;      // name: guess (raised by AddBoneGeom, compared by the instances)
    /* 0x08 */ Toshi::TArray<AGeom*> m_aGeoms;
    /* 0x18 */ Toshi::TArray<BoneGeom> m_aBoneGeoms;
};

// exported as a whole class: the implicit copy constructor and assignment are exported too
class __declspec(dllexport) AGeomTemplateInstance : public AGeom
{
    TOSHI_DECLARE_CLASS(AGeomTemplateInstance)

public:
    // The placed copy of one bone shape
    class __declspec(dllexport) BoneGeomInstance : public AGeom
    {
        TOSHI_DECLARE_CLASS(BoneGeomInstance)

    public:
        BoneGeomInstance() : m_pGeom(0), m_iBone(-1)
        {
        }
        BoneGeomInstance(const BoneGeomInstance& other);
        BoneGeomInstance(const AGeom* geom, int bone);
        virtual ~BoneGeomInstance()
        {
        }
        BoneGeomInstance& operator=(const BoneGeomInstance& other);
        void Set(const AGeom* geom, int bone);
        const AGeom* GetGeom() const
        {
            return m_pGeom;
        }
        virtual void UpdateGeom()
        {
        }
        virtual void Traverse(AGeom::ConstVisitor& visitor, const ATransform& transform) const;
        virtual bool Imp_FindRayIntersect(const ATransform& transform, const Toshi::TVector3& start, const Toshi::TVector3& direction,
                                          float maxDistance, AGeomRayIntersectResult& result) const;
        virtual bool Imp_FindIntersect(const ATransform& transform, const AGeom* other, const ATransform& otherTransform,
                                       AGeomIntersectResult& result) const;

    private:
        /* 0x4C */ const AGeom* m_pGeom;
        /* 0x50 */ int m_iBone;
    };

    AGeomTemplateInstance();
    AGeomTemplateInstance(const AGeomTemplate* geomTemplate, AAnimatableObject* object);
    virtual ~AGeomTemplateInstance();
    virtual void UpdateGeom();
    virtual void Traverse(AGeom::ConstVisitor& visitor, const ATransform& transform) const;
    virtual bool Imp_FindRayIntersect(const ATransform& transform, const Toshi::TVector3& start, const Toshi::TVector3& direction,
                                      float maxDistance, AGeomRayIntersectResult& result) const;
    virtual bool Imp_FindIntersect(const ATransform& transform, const AGeom* other, const ATransform& otherTransform,
                                   AGeomIntersectResult& result) const;

private:
    void UpdateBoneGeom();
    void CreateBoneInstances();

    /* 0x4C */ const AGeomTemplate* m_pTemplate;
    /* 0x50 */ AAnimatableObject* m_pObject;
    /* 0x54 */ int m_iRevision;      // the template's revision the bone shapes were made from
    /* 0x58 */ Toshi::TArray<BoneGeomInstance> m_aBoneGeoms;
};

#endif
