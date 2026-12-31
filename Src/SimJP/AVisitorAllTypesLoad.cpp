// AVisitorAllTypes: the visitor types of one section of the visitor file.
#include "AVisitorInterface.h"
#include "AUnitFactoryUnitType.h"
#include "PProperties.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include "AAttachmentObject.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "AMoveAnimationSet.h"

extern float g_8c4c28;      // the modifier of a visitor's own kind of experience

void AVisitorAllTypes::Create()
{
    PPropertyReader reader;
    PProperties properties;
    if (reader.Load("Data/VTypes.ini", properties) == false)
    {
        return;
    }
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    const PPropertyValue* namesValue = properties.GetProperty(pool->Get("VisitorNames"));
    const PProperties* names = namesValue->GetProperties();
    AUnitFactoryUnitType::GetUnitAttribute(m_unk18, "NumMaleFirstNames", names);
    AUnitFactoryUnitType::GetUnitAttribute(m_unk14, "NumFemaleFirstNames", names);
    AUnitFactoryUnitType::GetUnitAttribute(m_unk1C, "NumLastNames", names);
    AUnitFactoryUnitType::GetUnitAttribute(m_unk20, "NumLocations", names);
    AUnitFactoryUnitType::GetUnitAttribute(m_unk24, "BaseNumLocations", names);
    const PProperties* section = properties.GetProperty(pool->Get("NeutralTypes"))->GetProperties();
    LoadTypeSection(section, static_cast<AVisitorTypeInfo::VisitorExperienceType>(3));
    section = properties.GetProperty(pool->Get("ViolentTypes"))->GetProperties();
    LoadTypeSection(section, static_cast<AVisitorTypeInfo::VisitorExperienceType>(0));
    section = properties.GetProperty(pool->Get("NonViolentTypes"))->GetProperties();
    LoadTypeSection(section, static_cast<AVisitorTypeInfo::VisitorExperienceType>(1));
    section = properties.GetProperty(pool->Get("EnvironmentalTypes"))->GetProperties();
    LoadTypeSection(section, static_cast<AVisitorTypeInfo::VisitorExperienceType>(2));
    section = properties.GetProperty(pool->Get("Attachments"))->GetProperties();
    LoadAttachments(section);

    // Each kind of visitor weighs only its own kind of experience; the neutral visitors (3) weigh all three at 1.
    for (int i = 0; i < 4; i++)
    {
        float other = (i == 3) ? 1.0f : 0.0f;
        float values[3];
        values[0] = (i == 0) ? g_8c4c28 : other;
        values[1] = (i == 1) ? g_8c4c28 : other;
        values[2] = (i == 2) ? g_8c4c28 : other;
        m_aExperienceModifiers[i].SetValues(values);
    }
}

void AVisitorAllTypes::LoadTypeSection(const PProperties* properties, AVisitorTypeInfo::VisitorExperienceType experienceType)
{
    int numTypes = 0;
    AUnitFactoryUnitType::GetUnitAttribute(numTypes, "NumTypes", properties);
    for (int i = 0; i < numTypes; i++)
    {
        const PProperties* section = AUnitFactoryUnitType::GetSubSection("Type", i, properties);
        Toshi::TPCString typeName;
        AUnitFactoryUnitType::GetUnitAttribute(typeName, "TypeName", section);
        AVisitorTypeInfo* typeInfo = new AVisitorTypeInfo;
        typeInfo->Load(typeName, experienceType, section);
        m_apTypeInfo.Add(typeInfo);
    }
}

// One show (set 0) or hide (set 1) animation of an attachment type: the animations of the object and of its owner,
// and when the object is attached
void AVisitorAllTypes::LoadAttachments(const PProperties* properties)
{
    // A visitor with an attachment idles with the umbrella animation.
    m_oMoveAnimations.m_sIdle = "umb_lp";
    m_oMoveAnimations.m_unk70[0] = "umb_lp";
    // The file gives the count, but the game always loads all seven attachments.
    int numAttachments = 0;
    AUnitFactoryUnitType::GetUnitAttribute(numAttachments, "NumAttachments", properties);
    for (int i = 0; i < NUM_ATTACHMENT_TYPES; i++)
    {
        const PProperties* section = AUnitFactoryUnitType::GetSubSection("Attachment", i, properties);
        int numStartData = 0;
        int numEndData = 0;
        AUnitFactoryUnitType::GetUnitAttribute(numStartData, "NumStartData", section);
        AUnitFactoryUnitType::GetUnitAttribute(numEndData, "NumEndData", section);
        m_apAttachmentTypeData[i] = new AAttachmentObjectTypeData(numStartData, numEndData);
        AUnitFactoryUnitType::GetUnitAttribute(m_apAttachmentTypeData[i]->m_oModel, "Model", section);
        AUnitFactoryUnitType::GetUnitAttribute(m_apAttachmentTypeData[i]->m_iMaterial, "Skin", section);
        AUnitFactoryUnitType::GetUnitAttribute(m_apAttachmentTypeData[i]->m_fShadowRadius, "ShadowRadius", section);
        for (int start = 0; start < numStartData; start++)
        {
            LoadAttachmentDataSection(i, 0, start, AUnitFactoryUnitType::GetSubSection("StartData", start, section));
        }
        for (int end = 0; end < numEndData; end++)
        {
            LoadAttachmentDataSection(i, 1, end, AUnitFactoryUnitType::GetSubSection("EndData", end, section));
        }
        if (i <= 3)
        {
            m_apAttachmentTypeData[i]->m_pMoveAnimationSet = &m_oMoveAnimations;
        }
        // The animals (4 to 6) use the same set as the people (0 to 3).
        else if (i == 4 || i == 5 || i == 6)
        {
            m_apAttachmentTypeData[i]->m_pMoveAnimationSet = &m_oMoveAnimations;
        }
    }
}

void AVisitorAllTypes::LoadAttachmentDataSection(int type, int set, int index, const PProperties* properties)
{
    AAttachmentObjectTypeData* data = m_apAttachmentTypeData[type];
    AAttachmentAnimation& animation = (set == 0 ? data->m_pAnimations : data->m_pHideAnimations)[index];
    {
        Toshi::TPCString name;
        AUnitFactoryUnitType::GetUnitAttribute(name, "OwnerAnim", properties);
        animation.m_oOwnerAnim.Initialise(name->GetString(0));
    }
    {
        Toshi::TPCString name;
        AUnitFactoryUnitType::GetUnitAttribute(name, "ObjectAnim", properties);
        animation.m_oObjectAnim.Initialise(name->GetString(0));
    }
    AUnitFactoryUnitType::GetUnitAttribute(animation.m_fAttachTime, "AttachTime", properties);
}
