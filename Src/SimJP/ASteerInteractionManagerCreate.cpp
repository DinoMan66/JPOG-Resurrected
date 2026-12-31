// ASteerInteractionManager: the kinds of interaction from Data/IntnList.ini.
#include "ASteerInteractions.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"

// Every entry "Interaction" names a class; those of the type "AtRoadPoint" are only looked for at road points
bool ASteerInteractionManager::Create()
{
    PPropertyReader reader;
    PProperties properties;
    if (reader.Load("Data/IntnList.ini", properties) == false)
    {
        return false;
    }
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TPCString interactionName = pool->Get("Interaction");
    Toshi::TPCString className = pool->Get("Class");
    Toshi::TQList<PProperties::PProperty>::Iterator it = properties.Begin();
    const PProperties::PProperty* property;
    while ((property = properties.FindProperty(interactionName, it)) != 0)
    {
        const PProperties* interaction = property->GetValue()->GetProperties();
        const Toshi::TClass* nodeClass = Toshi::TClass::Find(interaction->GetProperty(className)->GetTPCString()->GetString(0), &ASteerInteractionNode::m_sClass);
        if (nodeClass)
        {
            Toshi::TNodeList<ASteerInteractionNode>* nodes = &m_oNodes;
            static Toshi::TPCString s_oType = pool->Get("Type");
            const PPropertyValue* type = interaction->GetProperty(s_oType);
            if (type)
            {
                static Toshi::TPCString s_oAtRoadPoint = pool->Get("AtRoadPoint");
                if (type->GetTPCString().GetCString().CompareNoCase("AtRoadPoint", -1) == 0)
                {
                    nodes = &m_oRoadPointNodes;
                }
            }
            ASteerInteractionNode* node = static_cast<ASteerInteractionNode*>(nodeClass->CreateObject());
            if (node->Initialise(interaction))
            {
                nodes->InsertTail(node);
            }
            else
            {
                delete node;
            }
        }
    }
    return true;
}
