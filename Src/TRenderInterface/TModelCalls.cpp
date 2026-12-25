// TModel: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TModel.h"
#include "TAnimation.h"
#include "TRenderInterface.h"
#include "TRenderContext.h"
#include "TShader.h"
#include "TFile.h"
#include "TCString.h"

namespace Toshi {

TModelInstance* TModel::CreateInstance()                                // 0x9670
{
    TModelInstance* instance = new TModelInstance(this);
    if (instance)
    {
        instance->m_pSkeletonInstance = m_pSkeleton->CreateInstance(true);
        if (instance->m_pSkeletonInstance)
        {
            m_iInstanceCount++;
            return instance;
        }
        delete instance;
    }
    return 0;
}

} // namespace Toshi
