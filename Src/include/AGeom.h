// AGeom (SimJP.exe): a collision primitive placed in space.
#ifndef AGEOM_H
#define AGEOM_H
#include "ATransform.h"
#include "TObject.h"
#include "TPString.h"
#include "TVector.h"

class APrim;
class AGeomRayIntersectResult;
class AGeomIntersectResult;

using Toshi::TClass;
using Toshi::TObject;

class AGeom : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGeom)

public:
    __declspec(dllexport) AGeom() : m_pPrim(0), m_oTransform(g_8b09c0) {}
    __declspec(dllexport) virtual ~AGeom() {}
    const APrim* GetPrim() const;
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const ATransform& GetTransform() const
    {
        return m_oTransform;
    }
    const Toshi::TVector3& GetTranslate() const;

    // Visited by Traverse with each geometry and its world transform
    class ConstVisitor
    {
    public:
        virtual void Visit(const AGeom* geom, const ATransform& transform) = 0;     // name: guess
    };

    // Virtual slots 3 to 7 in the original order
    virtual AGeom* Clone() const;
    virtual void UpdateGeom();
    virtual void Traverse(ConstVisitor& visitor, const ATransform& transform) const;
    virtual bool Imp_FindRayIntersect(const ATransform& transform, const Toshi::TVector3& start, const Toshi::TVector3& direction,
                                      float maxDistance, AGeomRayIntersectResult& result) const;
    virtual bool Imp_FindIntersect(const ATransform& transform, const AGeom* other, const ATransform& otherTransform,
                                   AGeomIntersectResult& result) const;
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const Toshi::TPCString& GetName() const
    {
        return m_oName;
    }
    AGeom(const APrim* prim, const ATransform& transform);
    // In-class inlines: the original never calls them out of line.
    __declspec(dllexport) void SetTransform(const Toshi::TMatrix44& matrix)
    {
        m_oTransform.f64cd20(matrix);
    }
    __declspec(dllexport) void SetTransform(const ATransform& transform)
    {
        m_oTransform.f64cc00(transform);
    }
    void SetTranslate(const Toshi::TVector3& translate);
    __declspec(dllexport) void SetName(const Toshi::TPCString& name)
    {
        m_oName = name;
    }

    bool FindRayIntersect(const Toshi::TVector3& start, const Toshi::TVector3& direction, float maxDistance,
                          AGeomRayIntersectResult& result) const;
    bool FindIntersect(const AGeom* other, AGeomIntersectResult& result) const;

protected:
    AGeom(const AGeom& other);
    AGeom& operator=(const AGeom& other);

    /* 0x04 */ APrim* m_pPrim;
    /* 0x08 */ Toshi::TPCString m_oName;
    /* 0x0C */ ATransform m_oTransform;
};

#endif
