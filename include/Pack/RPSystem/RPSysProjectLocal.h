#ifndef RP_SYSTEM_PROJECT_LOCAL_H
#define RP_SYSTEM_PROJECT_LOCAL_H
#include <Pack/types_pack.h>

#include <Pack/RPSingleton.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

#include <egg/core.h>

//! @addtogroup rp_system
//! @{

/**
 * @brief Runtime project localization
 */
class RPSysProjectLocal {
    RP_SINGLETON_DECL_EX(RPSysProjectLocal);

public:
    /**
     * @brief World region
     */
    enum ERegion {
        cRegion_JP, //!< Japan
        cRegion_US, //!< Americas/Asia
        cRegion_EU, //!< Europe/Oceania
        cRegion_CN, //!< China
        cRegion_KR, //!< Korea
        cRegion_TW, //!< Taiwan
    };

    /**
     * @brief World language
     */
    enum ELanguage {
        cLanguage_EN, //!< English (UK)
        cLanguage_FR, //!< French
        cLanguage_GE, //!< German
        cLanguage_IT, //!< Italian
        cLanguage_SP, //!< Spanish
        cLanguage_NL, //!< Dutch
        cLanguage_JP, //!< Japanese
        cLanguage_US, //!< English (US)
        cLanguage_FU, //!< French (US)
        cLanguage_SU, //!< Spanish (US)
        cLanguage_CN, //!< Chinese
        cLanguage_KR, //!< Korean
        cLanguage_TW, //!< Taiwanese
    };

    /**
     * @brief Target framerate
     */
    enum EFrameRate {
        cFrameRate_60Hz, //!< NTSC/PAL60 (60Hz)
        cFrameRate_50Hz, //!< PAL50 (50Hz)
    };

    /**
     * @brief Storage device
     */
    enum EStorage {
        cStorage_Dvd,    //!< Stream from DVD
        cStorage_Cnt,    //!< Load from NAND app content into memory
        cStorage_DvdMem, //!< Load from DVD into memory
    };

public:
    /**
     * @brief Appends the locale directory to the given path
     *
     * @param pPath Path to append to
     * @param pSuffix Optional suffix to append after the locale
     */
    void appendLocalDirectory(char* pPath, const char* pSuffix = "");

    /**
     * @brief Gets the current game region
     */
    ERegion getRegion() const {
        return mRegion;
    }

    /**
     * @brief Gets the current Pack Project game type
     */
    RPSysSceneCreator::EPackType getPackType() const {
        return mPackType;
    }

    /**
     * @brief Gets the current game language
     */
    ELanguage getLanguage() const {
        return mLanguage;
    }
    /**
     * @brief Sets the current game language
     *
     * @param lang Language
     */
    void setLanguage(ELanguage lang);

    /**
     * @brief Gets the current system language
     */
    ELanguage getSystemLanguage() const {
        return mSystemLanguage;
    }
    /**
     * @brief Sets the current system language
     *
     * @param lang Language
     */
    void setSystemLanguage(ELanguage lang);

    /**
     * @brief Gets the target framerate
     */
    EFrameRate getFrameRate() const {
        return mFrameRate;
    }

    /**
     * @brief Gets the storage device where sound data is located
     */
    EStorage getSoundStorage() const {
        return mSoundStorage;
    }

private:
    //! Game region
    ERegion mRegion; // at 0x8
    //! Pack Project game type
    RPSysSceneCreator::EPackType mPackType; // at 0xC
    //! Game language
    ELanguage mLanguage; // at 0x10
    //! System language
    ELanguage mSystemLanguage; // at 0x14
    //! Target framerate
    EFrameRate mFrameRate; // at 0x18
    //! Sound archive storage device
    EStorage mSoundStorage; // at 0x1C
};

//! @}

#endif
