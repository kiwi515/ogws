#include <Pack/RPAssert.h>
#include <Pack/RPSystem.h>

#include <cstring>

RP_SINGLETON_IMPL_EX(RPSysProjectLocal);

/**
 * @brief Constructor
 *
 * @param pHeap Parent heap
 */
RPSysProjectLocal::RPSysProjectLocal(EGG::Heap* pHeap)
    : mpParentHeap(pHeap),
      mRegion(cRegion_US),
      mLanguage(cLanguage_US),
      mSystemLanguage(cLanguage_US),
      mFrameRate(cFrameRate_60Hz),
      mSoundStorage(cStorage_Dvd),

#if defined(PACK_SPORTS)
      mPackType(RPSysSceneCreator::cPackType_SportsPack)
#elif defined(PACK_PARTY)
      mPackType(RPSysSceneCreator::cPackType_PartyPack)
#endif
{
}

/**
 * @brief Destructor
 */
RPSysProjectLocal::~RPSysProjectLocal() {}

/**
 * @brief Appends the locale directory to the specified path
 *
 * @param pPath Path to append to
 * @param pSuffix Optional suffix to append after the locale
 */
void RPSysProjectLocal::appendLocalDirectory(char* pPath, const char* pSuffix) {
    switch (mLanguage) {
    case cLanguage_EN: {
        std::strcat(pPath, "EN/");
        break;
    }

    case cLanguage_FR: {
        std::strcat(pPath, "FR/");
        break;
    }

    case cLanguage_GE: {
        std::strcat(pPath, "GE/");
        break;
    }

    case cLanguage_IT: {
        std::strcat(pPath, "IT/");
        break;
    }

    case cLanguage_SP: {
        std::strcat(pPath, "SP/");
        break;
    }

    case cLanguage_NL: {
        std::strcat(pPath, "EN/");
        break;
    }

    case cLanguage_JP: {
        std::strcat(pPath, "JP/");
        break;
    }

    case cLanguage_US: {
        std::strcat(pPath, "US/");
        break;
    }

    default: {
        RP_PANIC("language error");
        break;
    }
    }

    if (pSuffix != NULL) {
        std::strcat(pPath, pSuffix);
    }
}

/**
 * @brief Sets the current game language
 *
 * @param lang Language
 */
void RPSysProjectLocal::setLanguage(ELanguage lang) {
    mLanguage = lang;
}

/**
 * @brief Sets the current system language
 *
 * @param lang Language
 */
void RPSysProjectLocal::setSystemLanguage(ELanguage lang) {
    mSystemLanguage = lang;
}
