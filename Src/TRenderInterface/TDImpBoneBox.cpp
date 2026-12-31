// TDImp::ComputeBoneBox (apart from BoneSpaceTransform, which the original calls: TU-split rule).
#include "TNewDelete.h"
#include "TDImp.h"
#include "TVector.h"
#include <stdio.h>

extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* text);

namespace Toshi {

// Prints a box around the vertices of each bone. The boxes are thrown away again, and the meshes of the first level of
// detail are gone through once for every bone: both are the original's.
bool TDImp::ComputeBoneBox(TDImp* imp, TBone* bone, bool indexed)
{
    TNodeList<TBone>* boneList = m_pSkeleton->GetBoneList();
    TNodeList<TBoneNameNode> boneNames;
    unsigned int numBones = boneList->Count();
    TAABox* boxes = new TAABox[numBones];
    bool* used = new bool[numBones];
    TBone** bones = new TBone*[numBones];
    unsigned int i;
    for (i = 0; i < numBones; i++) {
        used[i] = false;
        boxes[i].m_oBounds = TVector3::VEC_ZERO;
        boxes[i].m_oCentre = TVector3::VEC_ZERO;
    }
    int index = 0;
    for (TNodeList<TBone>::Iterator it = boneList->Begin(); it != boneList->End(); ++it) {
        bones[index++] = it.Get();
    }

    for (i = 0; i < numBones; i++) {
        TNodeList<TSkinMesh>* meshes = GetSkinMeshList(0);
        for (TNodeList<TSkinMesh>::Iterator mesh = meshes->Begin(); mesh != meshes->End(); ++mesh) {
            TNodeList<TSubMesh>* subMeshes = mesh->GetSubMeshList();
            for (TNodeList<TSubMesh>::Iterator subMesh = subMeshes->Begin(); subMesh != subMeshes->End(); ++subMesh) {
                TNodeList<TSubMesh> unusedMeshes;
                for (unsigned int vertex = 0; vertex < subMesh->m_uiNumVertices; vertex++) {
                    unsigned int weight;
                    if (indexed == true) {
                        // the vertex says itself which bones move it
                        SkinVertexP& skinVertex = static_cast<SkinVertexP*>(subMesh->GetVertices())[vertex];
                        for (weight = 0; weight < 4; weight++) {
                            if (skinVertex.m_afData[8 + weight] > 0.0f) {
                                unsigned int boneIndex = subMesh->m_puiBones[skinVertex.m_aucBones[weight]];
                                BoneSpaceTransform(bones[boneIndex], reinterpret_cast<TVector3&>(skinVertex), boxes[boneIndex], used[boneIndex]);
                            }
                        }
                    } else {
                        SkinVertex& skinVertex = subMesh->GetVertices()[vertex];
                        for (weight = 0; weight < 4; weight++) {
                            if (skinVertex.m_afData[8 + weight] > 0.0f) {
                                unsigned int boneIndex = subMesh->m_puiBones[weight];
                                BoneSpaceTransform(bones[boneIndex], reinterpret_cast<TVector3&>(skinVertex), boxes[boneIndex], used[boneIndex]);
                            }
                        }
                    }
                }
            }
        }
    }

    static char text[256];
    for (i = 0; i < numBones; i++) {
        TBone* current = bones[i];
        static TQuaternion rotation;
        static TVector3 translation;
        current->GetPoseC(rotation, translation);
        sprintf(text,
                "Bone=[%s], Pos[%3.2f,%3.2f,%3.2f] Q[%3.2f,%3.2f,%3.2f,%3.2f]\nCentre[%3.2f,%3.2f,%3.2f] Bound[%3.2f,%3.2f,%3.2f] [%s]\n\n",
                current->GetName(), translation.x, translation.y, translation.z, rotation.x, rotation.y, rotation.z, rotation.w,
                boxes[i].m_oCentre.x, boxes[i].m_oCentre.y, boxes[i].m_oCentre.z, boxes[i].m_oBounds.x, boxes[i].m_oBounds.y,
                boxes[i].m_oBounds.z, used[i] == true ? "Vertices" : "No Vertices");
        OutputDebugStringA(text);
    }
    delete[] boxes;
    delete[] used;
    delete[] bones;
    return true;
}

} // namespace Toshi
