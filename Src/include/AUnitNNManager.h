// AUnitNNManager (SimJP.exe): the manager of the unit neural networks.
#ifndef AUNITNNMANAGER_H
#define AUNITNNMANAGER_H
#include "TObject.h"
#include "TNodeList.h"
#include "TCString.h"

class ANeuralNetFile;
class ANeuralNetInterface;
struct NNOutputs;

using Toshi::TClass;
using Toshi::TObject;

class AUnitNNManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitNNManager)

public:
    // The neural network of one kind of unit
    class AUnitNNNode : public Toshi::TNodeList<AUnitNNNode>::TNode
    {
    public:
        AUnitNNNode();
        ~AUnitNNNode();

        /* 0x0C */ Toshi::TCString m_oName;
        /* 0x14 */ ANeuralNetInterface* m_pNeuralNet;   // name: caller (AUnitNNPerception::Create)
        /* 0x18 */ ANeuralNetFile* m_pNetFile;           // name: caller (LoadNetFile)
        /* 0x1C */ const float* m_pfInputs;
        /* 0x20 */ const NNOutputs* m_pOutputs;
        /* 0x24 */ bool m_bInputsZero;
        /* 0x28 */ int m_unk28[4];
    };

    AUnitNNManager();
    virtual ~AUnitNNManager();
    ANeuralNetInterface* CreateNet(AUnitNNNode& node);
    AUnitNNNode* GetUnitNNNode(const Toshi::TCString& name);
    void Create();

private:
    /* 0x04 */ Toshi::TNodeList<AUnitNNNode> m_oNodes;              // name: caller (GetUnitNNNode)

public:
    AUnitNNManager::AUnitNNNode* CreateUnitNNNode(Toshi::TCString const&, bool, bool);

private:
    bool LoadUnitInput(AUnitNNManager::AUnitNNNode& node);
    bool LoadUnitOutput(AUnitNNManager::AUnitNNNode& node);
    bool LoadNetFile(AUnitNNManager::AUnitNNNode& node);
};

#endif
