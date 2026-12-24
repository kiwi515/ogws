#include <Pack/RPAssert.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#if defined(PACK_SPORTS)
#include <Pack/RPSports/RPSportsCommon.h>
#elif defined(PACK_PARTY)
#include <Pack/RPParty/RPPartyCommon.h>
#endif

#include <nw4r/ut.h>

#include <cstring>

RP_SINGLETON_IMPL(RPSysResourceManager);

/**
 * @brief List of scenes whose resources should be cached
 */
const RPSysSceneCreator::ESceneID RPSysResourceManager::cCachedSceneSet[] = {
#if defined(PACK_SPORTS)
    RPSysSceneCreator::cSceneID_RPSportsPlayerSelectScene,
    RPSysSceneCreator::cSceneID_RPSportsNunchukCheckScene,
    RPSysSceneCreator::cSceneID_RPBsbScene,
    RPSysSceneCreator::cSceneID_RPBowScene,
    RPSysSceneCreator::cSceneID_RPGolScene,
    RPSysSceneCreator::cSceneID_RPTnsScene,
    RPSysSceneCreator::cSceneID_RPBoxScene,
    RPSysSceneCreator::cSceneID_RPSportsPackTitleScene,
    RPSysSceneCreator::cSceneID_RPSportsMainScene,
    RPSysSceneCreator::cSceneID_RPSportsTrainingMenuScene,
    RPSysSceneCreator::cSceneID_RPSportsPhysicalMenuScene,
    RPSysSceneCreator::cSceneID_RPSportsPhysicalExplainScene,
    RPSysSceneCreator::cSceneID_RPSportsPhysicalResultScene,
    RPSysSceneCreator::cSceneID_RPGolCourseSelectScene,
#elif defined(PACK_PARTY)
    RPSysSceneCreator::cSceneID_RPPartyPlayerSelectScene,
    RPSysSceneCreator::cSceneID_RPPartyNunchukCheckScene,
    RPSysSceneCreator::cSceneID_RPFshScene,
    RPSysSceneCreator::cSceneID_RPHkyScene,
    RPSysSceneCreator::cSceneID_RPDucScene,
    RPSysSceneCreator::cSceneID_RPPnpScene,
    RPSysSceneCreator::cSceneID_RPBilScene,
    RPSysSceneCreator::cSceneID_RPCowScene,
    RPSysSceneCreator::cSceneID_RPWlyScene,
    RPSysSceneCreator::cSceneID_RPTnkScene,
    RPSysSceneCreator::cSceneID_RPBomScene,
    RPSysSceneCreator::cSceneID_RPPartyPackTitleScene,
    RPSysSceneCreator::cSceneID_RPPartyRootScene,
    RPSysSceneCreator::cSceneID_RPPartyMainScene,
#endif
};

/**
 * @brief Static directory names for each pack
 */
// clang-format off
const char* RPSysResourceManager::cStaticDirNames[RPSysSceneCreator::cPackType_Max] = {
    "SportsStatic/", // cPackType_SportsPack
    "PartyStatic/",  // cPackType_PartyPack
    "HealthStatic/", // cPackType_HealthPack
    "MusicStatic/",  // cPackType_MusicPack
};
// clang-format on

/**
 * @brief Absolute path to the kokeshi asset archive
 */
const char* RPSysResourceManager::cKokeshiArchivePath =
    "Common/Kokeshi/common.carc";

/**
 * @brief Constructor
 */
RPSysResourceManager::RPSysResourceManager() {
    NW4R_UT_LIST_INIT(mCacheList, RPSysFile);
    NW4R_UT_LIST_INIT(mFileList, RPSysFile);

    mpFileNameBuffer = new char[RPSysFile::cPathMax];
}

/**
 * @brief Destructor
 */
RPSysResourceManager::~RPSysResourceManager() {}

/**
 * @brief Gets the path to the common asset folder for the specified scene
 *
 * @param[out] pBuffer Path output buffer
 * @param maxlen Output buffer size
 * @param id Scene ID (defaults to the current scene)
 */
void RPSysResourceManager::GetGameCommonPath(char* pBuffer, u32 /* maxlen */,
                                             s32 id) {
    RP_ASSERT(pBuffer != NULL);

    RPSysSceneCreator* pSceneCreator = RP_GET_INSTANCE(RPSysSceneCreator);
    RP_ASSERT(pSceneCreator != NULL);

    std::strcpy(pBuffer, "Common/");
    std::strcat(pBuffer, pSceneCreator->getResDirName(id));
}

/**
 * @brief Loads the common asset archive for the specified scene
 *
 * @param id Scene ID (defaults to the current scene)
 * @param pHeap Heap to use for allocations (defaults to the current heap)
 */
EGG::Archive* RPSysResourceManager::LoadGameCommonArchive(s32 id,
                                                          EGG::Heap* pHeap) {

    RP_GET_INSTANCE(RPSysResourceManager)
        ->GetGameCommonPath(
            RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
            RPSysFile::cPathMax, id);

    std::strcat(RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
                "common.carc");

    if (pHeap == NULL) {
        pHeap = EGG::Heap::getCurrentHeap();
    }
    RP_ASSERT(pHeap != NULL);

    void* pArcBinary =
        RP_GET_INSTANCE(RPSysResourceManager)
            ->LoadCompressed(
                RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer, pHeap);
    RP_ASSERT(pArcBinary != NULL);

    EGG::Archive* pArchive = EGG::Archive::mount(pArcBinary, pHeap);
    RP_ASSERT(pArchive != NULL);

    return pArchive;
}

/**
 * @brief Gets the path to the local asset folder for the specified scene
 *
 * @param[out] pBuffer Path output buffer
 * @param maxlen Output buffer size
 * @param id Scene ID (defaults to the current scene)
 */
void RPSysResourceManager::GetGameLocalPath(char* pBuffer, u32 /* maxlen */,
                                            s32 id) {
    RP_ASSERT(pBuffer != NULL);

    RPSysSceneCreator* pSceneCreator = RP_GET_INSTANCE(RPSysSceneCreator);
    RP_ASSERT(pSceneCreator != NULL);
    RPSysProjectLocal* pProjectLocal = RP_GET_INSTANCE(RPSysProjectLocal);
    RP_ASSERT(pProjectLocal != NULL);

    pBuffer[0] = '\0';
    pProjectLocal->appendLocalDirectory(pBuffer);

    std::strcat(pBuffer, pSceneCreator->getResDirName(id));
}

/**
 * @brief Loads the local asset archive for the specified scene
 *
 * @param id Scene ID (defaults to the current scene)
 * @param pHeap Heap to use for allocations (defaults to the current heap)
 */
EGG::Archive* RPSysResourceManager::LoadGameLocalArchive(s32 id,
                                                         EGG::Heap* pHeap) {
    RP_GET_INSTANCE(RPSysResourceManager)
        ->GetGameLocalPath(
            RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
            RPSysFile::cPathMax, id);

    std::strcat(RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
                "local.carc");

    if (pHeap == NULL) {
        pHeap = EGG::Heap::getCurrentHeap();
    }
    RP_ASSERT(pHeap != NULL);

    void* pArcBinary =
        RP_GET_INSTANCE(RPSysResourceManager)
            ->LoadCompressed(
                RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer, pHeap);
    RP_ASSERT(pArcBinary != NULL);

    EGG::Archive* pArchive = EGG::Archive::mount(pArcBinary, pHeap);
    RP_ASSERT(pArchive != NULL);

    return pArchive;
}

/**
 * @brief Gets the path to the stage asset folder for the specified scene
 *
 * @param[out] pBuffer Path output buffer
 * @param maxlen Output buffer size
 * @param id Scene ID (defaults to the current scene)
 */
void RPSysResourceManager::GetGameStagePath(char* pBuffer, u32 /* maxlen */,
                                            s32 id) {
    RP_ASSERT(pBuffer != NULL);

    RPSysSceneCreator* pSceneCreator = RP_GET_INSTANCE(RPSysSceneCreator);
    RP_ASSERT(pSceneCreator != NULL);

    std::strcpy(pBuffer, "Stage/");
    std::strcat(pBuffer, pSceneCreator->getResDirName(id));
}

/**
 * @brief Loads the specified archive from the current scene's stage assets
 *
 * @param pName Archive name
 */
EGG::Archive* RPSysResourceManager::LoadGameStageArchive(const char* pName) {
    RP_GET_INSTANCE(RPSysResourceManager)
        ->GetGameStagePath(
            RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
            RPSysFile::cPathMax);
    std::strcat(RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer, pName);

    EGG::Heap* pHeap = EGG::Heap::getCurrentHeap();
    RP_ASSERT(pHeap != NULL);

    void* pArcBinary =
        RP_GET_INSTANCE(RPSysResourceManager)
            ->LoadCompressed(
                RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer, pHeap);
    RP_ASSERT(pArcBinary != NULL);

    EGG::Archive* pArchive = EGG::Archive::mount(pArcBinary, pHeap);
    RP_ASSERT(pArchive != NULL);

    return pArchive;
}

/**
 * @brief Gets the specified file from the provided archive
 *
 * @param pArchive Archive containing the file
 * @param pName File name
 * @param[out] pSize Size of the specified file
 */
void* RPSysResourceManager::GetFileFromArchive(EGG::Archive* pArchive,
                                               const char* pName, u32* pSize) {
    RP_ASSERT(pArchive != NULL);
    RP_ASSERT(pName != NULL);

    EGG::Archive::FileInfo fileInfo;
    void* pFile = pArchive->getFile(pName, &fileInfo);
    RP_ASSERT(pFile != NULL);

    if (pSize != NULL) {
        *pSize = fileInfo.getLength();
    }

    return pFile;
}

/**
 * @brief Gets the specified file from the message archive
 *
 * @param pName Message file name
 */
void* RPSysResourceManager::GetMessageResource(const char* pName) {
    return GetFileFromArchive(GetMessageArchive(), pName);
}

/**
 * @brief Tests whether a file exists at the specified path
 *
 * @param pPath Path to examine
 */

bool RPSysResourceManager::IsExist(const char* pPath) {
    EGG::DvdFile f;
#if defined(VERSION_RSPE01_00)
    return f.open(pPath);
#elif defined(VERSION_RSPE01_01)
    return f.open(pPath, GetMultiHandle());
#endif
}

/**
 * @brief Removes a file from the list of decompressed files
 * @note RPSysFile automatically removes itself when it is destroyed.
 *
 * @param pFile File to remove
 */
void RPSysResourceManager::RemoveFromFileList(RPSysFile* pFile) {
    nw4r::ut::List_Remove(&mFileList, pFile);
}

/**
 * @brief Loads all archives and other assets with static lifetime
 */
void RPSysResourceManager::LoadStaticArchives() {
    RPSysProjectLocal* pProjectLocal = RP_GET_INSTANCE(RPSysProjectLocal);
    EGG::Heap* pResHeap = RP_GET_INSTANCE(RPSysSystem)->getResourceHeap();

    mpStaticCommonArchive =
        LoadStaticCommonArchive(cStaticDirNames[pProjectLocal->getPackType()]);

    mpStaticLocalArchive =
        LoadStaticLocalArchive(cStaticDirNames[pProjectLocal->getPackType()]);

#if defined(PACK_SPORTS)
    mpAppMiiManager = new (pResHeap) RPSportsAppMiiManager(pResHeap);
    mpAppMiiManager->LoadResource();
#endif

    LoadMessageArchive();
    LoadFontArchive();

    RPSysKokeshiManager* pKokeshiManager = RP_GET_INSTANCE(RPSysKokeshiManager);
#if defined(PACK_SPORTS)
    pKokeshiManager->SetBodyManager(new (pResHeap) RPSportsBodyManager());
#elif defined(PACK_PARTY)
    pKokeshiManager->SetBodyManager(new (pResHeap) RPPartyBodyManager());
#endif

    RP_GET_INSTANCE(RPSysFontManager)->LoadResFonts();
}

/**
 * @brief Loads the specified file and adds it to the resource cache
 * @details If the file has already been cached, this function does nothing.
 *
 * @param pPath File path
 * @param pHeap Heap to use for allocations
 */
void RPSysResourceManager::LoadCachedFile(const char* pPath, EGG::Heap* pHeap) {
    RPSysFile* pFile = FindFromCacheList(pPath);
    if (pFile != NULL) {
        return;
    }

    s32 fileSize = 0;
    u8* pFileData =
        LoadFromDVD(pPath, pHeap, EGG::DvdRipper::ALLOC_DIR_TAIL, &fileSize);

    RP_ASSERT(pFileData != NULL);

    DCFlushRange(pFileData, fileSize);
    AddToCacheList(pPath, fileSize, pFileData, pHeap);
}

/**
 * @brief Loads all archives designated for cached access
 */
void RPSysResourceManager::LoadCacheArchives() {
    EGG::Heap* pResHeap = RP_GET_INSTANCE(RPSysSystem)->getResourceHeap();
    RP_ASSERT(pResHeap != NULL);

    for (int i = 0; i < static_cast<int>(ARRAY_SIZE(cCachedSceneSet)); i++) {
        GetGameCommonPath(
            RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
            RPSysFile::cPathMax, cCachedSceneSet[i]);

        std::strcat(RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
                    "common.carc");
        LoadCachedFile(RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
                       pResHeap);

        // Local archives in Wii Play are small enough to also cache
#if defined(PACK_PARTY)
        GetGameLocalPath(
            RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
            RPSysFile::cPathMax, cCachedSceneSet[i]);

        std::strcat(RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
                    "local.carc");
        LoadCachedFile(RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
                       pResHeap);
#endif
    }
}

/**
 * @brief Loads the archive containing all kokeshi assets
 */
void RPSysResourceManager::LoadKokeshiArchive() {
    EGG::Heap* pResHeap = RP_GET_INSTANCE(RPSysSystem)->getResourceHeap();
    RP_ASSERT(pResHeap != NULL);

    std::strcpy(RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
                cKokeshiArchivePath);

    void* pArcBinary =
        RP_GET_INSTANCE(RPSysResourceManager)
            ->LoadCompressed(
                RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
                pResHeap);
    RP_ASSERT(pArcBinary != NULL);

    mpKokeshiArchive = EGG::Archive::mount(pArcBinary, pResHeap);
    RP_ASSERT(mpKokeshiArchive != NULL);
}

/**
 * @brief Gets the path to the common sound folder
 *
 * @param[out] pBuffer Path output buffer
 * @param maxlen Output buffer size
 */
void RPSysResourceManager::GetStaticSoundCommonPath(char* pBuffer,
                                                    u32 /* maxlen */) {
    RP_ASSERT(pBuffer != NULL);

    RPSysProjectLocal* pProjectLocal = RP_GET_INSTANCE(RPSysProjectLocal);
    RP_ASSERT(pProjectLocal != NULL);

    std::strcpy(pBuffer, "Sound/");
    std::strcat(pBuffer, cStaticDirNames[pProjectLocal->getPackType()]);
}

/**
 * @brief Gets the path to the local sound folder
 *
 * @param[out] pBuffer Path output buffer
 * @param maxlen Output buffer size
 */
void RPSysResourceManager::GetStaticSoundLocalPath(char* pBuffer,
                                                   u32 /* maxlen */) {
    RP_ASSERT(pBuffer != NULL);

    RPSysProjectLocal* pProjectLocal = RP_GET_INSTANCE(RPSysProjectLocal);
    RP_ASSERT(pProjectLocal != NULL);

    std::strcpy(pBuffer, "Sound/");
    std::strcat(pBuffer, cStaticDirNames[pProjectLocal->getPackType()]);
    pProjectLocal->appendLocalDirectory(pBuffer);
}

/**
 * @brief Gets the path to the common sound folder for the specified scene
 *
 * @param[out] pBuffer Path output buffer
 * @param maxlen Output buffer size
 * @param id Scene ID (defaults to the current scene)
 */
void RPSysResourceManager::GetGameSoundCommonPath(char* pBuffer,
                                                  u32 /* maxlen */, s32 id) {
    RP_ASSERT(pBuffer != NULL);

    RPSysSceneCreator* pSceneCreator = RP_GET_INSTANCE(RPSysSceneCreator);
    RP_ASSERT(pSceneCreator != NULL);

    std::strcpy(pBuffer, "Sound/");
    std::strcat(pBuffer, pSceneCreator->getResDirName(id));
}

/**
 * @brief Gets the path to the local sound folder for the specified scene
 *
 * @param[out] pBuffer Path output buffer
 * @param maxlen Output buffer size
 * @param id Scene ID (defaults to the current scene)
 */
void RPSysResourceManager::GetGameSoundLocalPath(char* pBuffer,
                                                 u32 /* maxlen */, s32 id) {
    RP_ASSERT(pBuffer != NULL);

    RPSysSceneCreator* pSceneCreator = RP_GET_INSTANCE(RPSysSceneCreator);
    RP_ASSERT(pSceneCreator != NULL);
    RPSysProjectLocal* pProjectLocal = RP_GET_INSTANCE(RPSysProjectLocal);
    RP_ASSERT(pProjectLocal != NULL);

    std::strcpy(pBuffer, "Sound/");
    std::strcat(pBuffer, pSceneCreator->getResDirName(id));
    pProjectLocal->appendLocalDirectory(pBuffer);
}

/**
 * @brief Loads the local archive in the specified static asset directory
 *
 * @param pStaticDir Static asset directory
 */
EGG::Archive*
RPSysResourceManager::LoadStaticLocalArchive(const char* pStaticDir) {
    RP_ASSERT(pStaticDir != NULL);

    RPSysSceneCreator* pSceneCreator = RP_GET_INSTANCE(RPSysSceneCreator);
    RPSysProjectLocal* pProjectLocal = RP_GET_INSTANCE(RPSysProjectLocal);
    RP_ASSERT(pProjectLocal != NULL);

    mpFileNameBuffer[0] = '\0';
    pProjectLocal->appendLocalDirectory(mpFileNameBuffer);

    std::strcat(mpFileNameBuffer, pStaticDir);
    std::strcat(mpFileNameBuffer, "local.carc");

    EGG::Heap* pResHeap = RP_GET_INSTANCE(RPSysSystem)->getResourceHeap();
    RP_ASSERT(pResHeap != NULL);

    void* pArcBinary =
        RP_GET_INSTANCE(RPSysResourceManager)
            ->LoadCompressed(
                RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
                pResHeap);
    RP_ASSERT(pArcBinary != NULL);

    EGG::Archive* pArchive = EGG::Archive::mount(pArcBinary, pResHeap);
    RP_ASSERT(pArchive != NULL);

    return pArchive;
}

/**
 * @brief Loads the common archive in the specified static asset directory
 *
 * @param pStaticDir Static asset directory
 */
EGG::Archive*
RPSysResourceManager::LoadStaticCommonArchive(const char* pStaticDir) {
    RP_ASSERT(pStaticDir != NULL);

    std::strcpy(mpFileNameBuffer, "Common/");
    std::strcat(mpFileNameBuffer, pStaticDir);
    std::strcat(mpFileNameBuffer, "common.carc");

    EGG::Heap* pResHeap = RP_GET_INSTANCE(RPSysSystem)->getResourceHeap();
    RP_ASSERT(pResHeap != NULL);

    void* pArcBinary = LoadCompressed(mpFileNameBuffer, pResHeap);
    RP_ASSERT(pArcBinary != NULL);

    EGG::Archive* pArchive = EGG::Archive::mount(pArcBinary, pResHeap);
    RP_ASSERT(pArchive != NULL);

    return pArchive;
}

DECOMP_FORCEACTIVE(RPSysResourceManager_cpp,
                   "effect.carc",
                   "local.carc");

/**
 * @brief Loads the archive containing all message data
 */
void RPSysResourceManager::LoadMessageArchive() {
    EGG::Heap* pResHeap = RP_GET_INSTANCE(RPSysSystem)->getResourceHeap();
    RP_ASSERT(pResHeap != NULL);
    RPSysProjectLocal* pProjectLocal = RP_GET_INSTANCE(RPSysProjectLocal);
    RP_ASSERT(pProjectLocal != NULL);

    RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer[0] = '\0';
    pProjectLocal->appendLocalDirectory(
        RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer);
    std::strcat(RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
                "Message/message.carc");

    void* pArcBinary =
        RP_GET_INSTANCE(RPSysResourceManager)
            ->LoadCompressed(
                RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
                pResHeap);
    RP_ASSERT(pArcBinary != NULL);

    mpMessageArchive = EGG::Archive::mount(pArcBinary, pResHeap);
    RP_ASSERT(mpMessageArchive != NULL);
}

/**
 * @brief Loads the archive containing all font data
 */
void RPSysResourceManager::LoadFontArchive() {
    EGG::Heap* pResHeap = RP_GET_INSTANCE(RPSysSystem)->getResourceHeap();
    RP_ASSERT(pResHeap != NULL);
    RPSysProjectLocal* pProjectLocal = RP_GET_INSTANCE(RPSysProjectLocal);
    RP_ASSERT(pProjectLocal != NULL);

    RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer[0] = '\0';
    pProjectLocal->appendLocalDirectory(
        RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer);
    std::strcat(RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
                "Font/font.carc");

    void* pArcBinary =
        RP_GET_INSTANCE(RPSysResourceManager)
            ->LoadCompressed(
                RP_GET_INSTANCE(RPSysResourceManager)->mpFileNameBuffer,
                pResHeap);
    RP_ASSERT(pArcBinary != NULL);

    mpFontArchive = EGG::Archive::mount(pArcBinary, pResHeap);
    RP_ASSERT(mpFontArchive != NULL);
}

/**
 * @brief Loads the specified file from the DVD, decompressing its contents
 * if applicable
 *
 * @param pPath File path
 * @param pHeap Heap to use for allocations
 * @return Raw file contents
 */
u8* RPSysResourceManager::LoadCompressed(const char* pPath, EGG::Heap* pHeap) {
    RP_ASSERT(pPath != NULL);

    RPSysFile* pFile = NULL;

    // See if the file has already been decompressed
    pFile = FindFromFileList(pPath);
    if (pFile != NULL) {
        return const_cast<u8*>(pFile->GetData());
    }

    s32 fileSize = 0;
    pFile = FindFromCacheList(pPath);

    // If the file is waiting in the cache, decompress it
    if (pFile != NULL) {
        u8* pFileData = const_cast<u8*>(pFile->GetData());
        RP_ASSERT(pFileData != NULL);

        fileSize = pFile->GetSize();

        s32 expandSize = 0;
        u8* pExpandData =
            ExpandCompressed(pFileData, fileSize, &expandSize, pHeap);
        RP_ASSERT(pExpandData != NULL);

        DCFlushRange(pExpandData, expandSize);

        AddToFileList(pPath, expandSize, pExpandData, pHeap);
        return pExpandData;
    }
    // Cache miss, need to load AND decompress the file
    else {
        u8* pFileData = LoadFromDVD(pPath, pHeap,
                                    EGG::DvdRipper::ALLOC_DIR_HEAD, &fileSize);

        s32 expandSize = 0;
        u8* pExpandData =
            ExpandCompressed(pFileData, fileSize, &expandSize, pHeap);
        RP_ASSERT(pExpandData != NULL);

        DCFlushRange(pExpandData, expandSize);

        // Original compressed data is temporary memory
        delete pFileData;

        AddToFileList(pPath, expandSize, pExpandData, pHeap);
        return pExpandData;
    }
}

/**
 * @brief Loads the specified file from the DVD
 *
 * @param pPath Path to the file
 * @param pHeap Heap to use for allocations
 * @param allocDir Direction of heap allocations
 * @param[out] pSize Size of the specified file
 */
u8* RPSysResourceManager::LoadFromDVD(const char* pPath, EGG::Heap* pHeap,
                                      EGG::DvdRipper::EAllocDirection allocDir,
                                      s32* pSize) {
    RP_ASSERT(pPath != NULL);

    EGG::DvdFile f;

#if defined(VERSION_RSPE01_00)
    if (!f.open(pPath)) {
        return NULL;
    }
#elif defined(VERSION_RSPE01_01)
    if (!f.open(pPath, GetMultiHandle())) {
        return NULL;
    }
#endif

    s32 fileSize = ROUND_UP(f.getFileSize(), 32);

    if (pSize != NULL) {
        *pSize = fileSize;
    }

    int align = 32;
    if (allocDir != EGG::DvdRipper::ALLOC_DIR_TAIL) {
        align = -32;
    }

    u8* pBuffer = new (pHeap, align) u8[fileSize];

    if (pBuffer == NULL) {
        return NULL;
    }

    return EGG::DvdRipper::loadToMainRAM(&f, pBuffer, pHeap,
                                         EGG::DvdRipper::ALLOC_DIR_HEAD);
}

DECOMP_FORCEACTIVE(RPSysResourceManager_cpp_1,
                   "/",
                   "Effect/",
                   "Stage/",
                   "",
                   "Common/");

/**
 * @brief Searches the decompressed files for the provided filepath
 *
 * @param pPath File path
 */
RPSysFile* RPSysResourceManager::FindFromFileList(const char* pPath) const {
    RP_ASSERT(pPath != NULL);

    RP_NW4R_LIST_FOREACH (RPSysFile, it, mFileList) {
        if (std::strcmp(pPath, it->GetPath()) == 0) {
            return it;
        }
    }

    return NULL;
}

/**
 * @brief Adds a new entry to the list of decompressed files
 *
 * @param pPath File path
 * @param size File size
 * @param pData File data
 * @param pHeap Heap to use for allocations
 */
void RPSysResourceManager::AddToFileList(const char* pPath, s32 size,
                                         const void* pData, EGG::Heap* pHeap) {
    RPSysFile* pFile = new (pHeap) RPSysFile(pPath, size, pData);
    RP_ASSERT(pFile != NULL);

    nw4r::ut::List_Append(&mFileList, pFile);
}

/**
 * @brief Searches the cached files for the provided filepath
 *
 * @param pPath File path
 */
RPSysFile* RPSysResourceManager::FindFromCacheList(const char* pPath) const {
    RP_ASSERT(pPath != NULL);

    RP_NW4R_LIST_FOREACH (RPSysFile, it, mCacheList) {
        if (std::strcmp(pPath, it->GetPath()) == 0) {
            return it;
        }
    }

    return NULL;
}

/**
 * @brief Adds a new entry to the list of cached files
 *
 * @param pPath File path
 * @param size File size
 * @param pData File data
 * @param pHeap Heap to use for allocations
 */
void RPSysResourceManager::AddToCacheList(const char* pPath, s32 size,
                                          const void* pData, EGG::Heap* pHeap) {
    RPSysFile* pFile = new (pHeap) RPSysFile(pPath, size, pData);
    RP_ASSERT(pFile != NULL);

    nw4r::ut::List_Append(&mCacheList, pFile);
}

/**
 * @brief Decompresses the contents of the specified data
 * @details If the data is not compressed, this function returns the
 * original file contents
 *
 * @param pData File data
 * @param size Data size
 * @param[out] pExpandSize The data size after decompression
 * @param pHeap Heap to use for allocations
 * @return Decompressed data
 */
u8* RPSysResourceManager::ExpandCompressed(u8* pData, s32 size,
                                           s32* pExpandSize,
                                           EGG::Heap* pHeap) const {
    RP_ASSERT(pData != NULL);
    RP_ASSERT(pExpandSize != NULL);

    u8* pExpandData = NULL;

    if (EGG::Decomp::checkCompressed(pData) != EGG::Decomp::cCompress_None) {
        *pExpandSize = EGG::Decomp::getExpandSize(pData);
        pExpandData = new (pHeap, 32) u8[*pExpandSize];
        RP_ASSERT(pExpandData != NULL);

        EGG::Decomp::decode(pData, pExpandData);
    } else {
        *pExpandSize = size;
        pExpandData = new (pHeap, 32) u8[*pExpandSize];
        RP_ASSERT(pExpandData != NULL);

        std::memcpy(pExpandData, pData, *pExpandSize);
    }

    return pExpandData;
}
