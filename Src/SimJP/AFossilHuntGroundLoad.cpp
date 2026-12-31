// AFossilHuntGround: reading a ground from the game's data and from a saved game.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AFossilHuntGround.h"
#include "AApplication.h"
#include "AFossilHuntDigSite.h"
#include "AGUISystem.h"
#include "AMissionController.h"
#include "ARootTask.h"
#include "ASaveData.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TGUIInterface.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;
extern int g_84f944;                    // the number of the ground that is read next (StartDeserialisation)

bool AFossilHuntGround::Load(const Toshi::TPCString& name, PProperties* properties, AFossilHuntManager* manager)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString periodKey = pool->Get("period");
    static Toshi::TPCString locationKey = pool->Get("location");
    static Toshi::TPCString positionKey = pool->Get("position");
    static Toshi::TPCString dinosaursKey = pool->Get("dinosaurs");
    static Toshi::TPCString reqdinosKey = pool->Get("reqdinos");
    static Toshi::TPCString optdinosKey = pool->Get("optdinos");
    static Toshi::TPCString auxdinosKey = pool->Get("auxdinos");
    static Toshi::TPCString titleKey = pool->Get("title");
    static Toshi::TPCString descriptionKey = pool->Get("description");
    static Toshi::TPCString textureKey = pool->Get("texture");
    static Toshi::TPCString digSiteKey = pool->Get("DigSite");
    static Toshi::TPCString goldKey = pool->Get("gold");
    static Toshi::TPCString costKey = pool->Get("cost");
    static Toshi::TPCString linkedtosetKey = pool->Get("linkedtoset");
    static Toshi::TPCString matlibKey = pool->Get("matlib");
    m_oName = name;
    const PPropertyValue* value = properties->GetRequiredProperty(periodKey, PPropertyValue::TYPE_TPCSTRING);
    if (value)
    {
        m_ePeriod = ADinoConstants::TranslatePeriodName(value->GetTPCString());
        if (m_ePeriod == -1)
        {
            return false;
        }
    }
    value = properties->GetRequiredProperty(locationKey, PPropertyValue::TYPE_TPCSTRING);
    if (value)
    {
        m_eLocation = ADinoConstants::TranslateLocationName(value->GetTPCString());
        if (m_eLocation == -1)
        {
            return false;
        }
    }
    value = properties->GetRequiredProperty(matlibKey, PPropertyValue::TYPE_TPCSTRING);
    if (value)
    {
        m_unk84 = value->GetTPCString();
        m_iMaterialLibary = g_oTheApp.GetRootTask()->FindMaterialLibrary(m_unk84.GetCString().GetString(0));
    }
    value = properties->GetRequiredProperty(titleKey, PPropertyValue::TYPE_TLSTRING);
    if (value)
    {
        m_oTitle = value->GetTLString();
    }
    value = properties->GetRequiredProperty(descriptionKey, PPropertyValue::TYPE_TLSTRING);
    if (value)
    {
        m_oDescription = value->GetTLString();
    }
    value = properties->GetRequiredProperty(positionKey, PPropertyValue::TYPE_ARRAY);
    if (value && !value->GetArray()->GetTVector2(m_oPosition))
    {
        return false;
    }
    value = properties->GetRequiredProperty(textureKey, PPropertyValue::TYPE_TPCSTRING);
    if (value)
    {
        m_oTextureName = value->GetTPCString();
        m_pBackground = AGUISystem::GetGUISystem()->GetGUIInterface()->FindTextureSection(m_oTextureName);
        if (!m_pBackground)
        {
            return false;
        }
    }
    value = properties->GetOptionalProperty(goldKey, PPropertyValue::TYPE_INT);
    if (value)
    {
        m_unk78 = value->GetInteger();
    }
    value = properties->GetOptionalProperty(costKey, PPropertyValue::TYPE_INT);
    if (value)
    {
        m_iUnlockCost = value->GetInteger();
    }
    value = properties->GetOptionalProperty(linkedtosetKey, PPropertyValue::TYPE_INT);
    if (value)
    {
        m_bLinkedToGroundSet = value->GetInteger() != 0;
    }
    LoadDinoList(reqdinosKey, m_aChosenDinos, properties);
    LoadDinoList(optdinosKey, m_aOptionalDinos, properties);
    LoadDinoList(auxdinosKey, m_unk54, properties);
    for (Toshi::TQList<PProperties::PProperty>::Iterator it = properties->Begin(); it != properties->End(); ++it)
    {
        const PPropertyName& propertyName = it->GetName();
        if (propertyName.GetName() == digSiteKey)
        {
            const PPropertyValue* siteValue = it->GetValue();
            if (siteValue->GetType() != PPropertyValue::TYPE_PROPS)
            {
                return false;
            }
            AFossilHuntDigSite* digSite = new AFossilHuntDigSite(this);
            digSite->Load(propertyName.GetSubName(), siteValue->GetProperties(), manager);
            m_oDigSites.InsertTail(digSite);
            m_bEnabled = true;
        }
    }
    return true;
}

// Files of the first version hold no description of the ground: the five grounds of the game follow each other in it.
bool AFossilHuntGround::Deserialise(ASaveData& data)
{
    if (m_bUnlocked)
    {
        UndoUnlockGround();
    }
    m_iMaterialLibary = ARootTask::NUM_MATERIAL_LIBRARIES;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    int majorVersion = data.GetClassVersionMajor(m_sClass);
    if (majorVersion < 2)
    {
        Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
        switch (g_84f944)
        {
        case 0:
            m_oTitle = locale->Get("FossilHunt_Morrison_Title");
            m_oPosition.x = 50.0f;
            m_oPosition.y = 99.0f;
            m_oTextureName = pool->Get("FoslHunt/fossil6.ppm");
            m_ePeriod = static_cast<ADinoConstants::Period>(1);
            m_eLocation = static_cast<ADinoConstants::Location>(0);
            break;
        case 1:
            m_oTitle = locale->Get("FossilHunt_JudithRiver_Title");
            m_oPosition.x = 48.0f;
            m_oPosition.y = 70.0f;
            m_oTextureName = pool->Get("FoslHunt/fossil1.ppm");
            m_ePeriod = static_cast<ADinoConstants::Period>(1);
            m_eLocation = static_cast<ADinoConstants::Location>(0);
            break;
        case 2:
            m_oTitle = locale->Get("FossilHunt_TendegaruBeds_Title");
            m_oPosition.x = 130.0f;
            m_oPosition.y = 109.0f;
            m_oTextureName = pool->Get("FoslHunt/fossil2.ppm");
            m_ePeriod = static_cast<ADinoConstants::Period>(1);
            m_eLocation = static_cast<ADinoConstants::Location>(2);
            break;
        case 3:
            m_oTitle = locale->Get("FossilHunt_Chenini_Title");
            m_oPosition.x = 151.0f;
            m_oPosition.y = 147.0f;
            m_oTextureName = pool->Get("FoslHunt/fossil5.ppm");
            m_ePeriod = static_cast<ADinoConstants::Period>(1);
            m_eLocation = static_cast<ADinoConstants::Location>(2);
            break;
        case 4:
            m_oTitle = locale->Get("FossilHunt_FlamingCliffs_Title");
            m_oPosition.x = 189.0f;
            m_oPosition.y = 78.0f;
            m_oTextureName = pool->Get("FoslHunt/fossil3.ppm");
            m_ePeriod = static_cast<ADinoConstants::Period>(1);
            m_eLocation = static_cast<ADinoConstants::Location>(2);
            break;
        }
        m_bEnabled = true;
        m_bUnlocked = false;
        m_bLinkedToGroundSet = false;
        m_iUnlockCost = 60000;
    }
    else
    {
        data.GetValue("Title", m_oTitle);
        data.GetValue("Position", m_oPosition);
        Toshi::TPCString noName;
        data.GetValue("Name", m_oName, noName);
        data.GetValue("TextureName", m_oTextureName);
        int period;
        data.GetValue("Period", period);
        m_ePeriod = static_cast<ADinoConstants::Period>(period);
        int location;
        data.GetValue("Location", location);
        m_eLocation = static_cast<ADinoConstants::Location>(location);
        Toshi::TCString description;
        data.GetValue("Description", description);
        if (!description.IsEmpty())
        {
            m_oDescription = Toshi::TSystem::GetLocale()->Get(description.GetString(0));
        }
        data.GetValue("Enabled", m_bEnabled);
        data.GetValue("LinkedToSet", m_bLinkedToGroundSet);
        data.GetValue("Unlocked", m_bUnlocked);
        data.GetValue("UnlockCost", m_iUnlockCost);
        if (majorVersion >= 3)
        {
            data.GetValue("MaterialLibary", m_iMaterialLibary);
            if (majorVersion < 4)
            {
                if (m_iMaterialLibary != -1 && m_iMaterialLibary != ARootTask::NUM_MATERIAL_LIBRARIES)
                {
                    m_unk84 = pool->Get(g_oTheApp.GetRootTask()->GetMaterialLibraryName(m_iMaterialLibary));
                }
            }
            else
            {
                data.GetValue("MaterialLibaryName", m_unk84);
                m_iMaterialLibary = g_oTheApp.GetRootTask()->FindMaterialLibrary(m_unk84.GetCString().GetString(0));
            }
        }
    }
    if (AMissionController::GetInstance()->IsFossilGroundUnlocked(m_oName) == true)
    {
        m_bUnlocked = true;
    }
    Toshi::TCString textureName(m_oTextureName.GetCString());
    ConvertTextureName(textureName);
    m_oTextureName = Toshi::TSystem::GetCStringPool()->Get(textureName);
    m_pBackground = AGUISystem::GetGUISystem()->GetGUIInterface()->FindTextureSection(m_oTextureName);
    m_aChosenDinos.Clear();
    data.StartSubSection("SimpleArray");
    int length = 0;
    data.GetValue("ArrayLength", length);
    for (int i = 0; i < length; i++)
    {
        int node;
        data.GetValue("Node", node);
        m_aChosenDinos.Add(node);
    }
    data.EndSubSection("SimpleArray");
    int numDigSites;
    data.GetValue("NumDigSites", numDigSites, 3);
    for (int j = 0; j < numDigSites; j++)
    {
        AFossilHuntDigSite* digSite = new AFossilHuntDigSite(this);
        data.f5949e0(digSite);
        m_oDigSites.InsertTail(digSite);
    }
    if (majorVersion == 1)
    {
        data.GetValue("Unlocked", m_bUnlocked);
    }
    g_84f944++;
    if (m_bUnlocked)
    {
        m_bUnlocked = false;
        UnlockGround();
    }
    return true;
}
