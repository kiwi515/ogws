#include <Pack/RPAssert.h>
#include <Pack/RPAudio.h>
#include <Pack/RPSystem.h>

#include <egg/core.h>

#include <revolution/OS.h>

#include <cstring>

#if defined(PACK_SPORTS)
#define RP_COMMON_SOUND_PATH "Sound/RPSportsCommon/rp_Common_Sports.brsar"
#elif defined(PACK_PARTY)
#define RP_COMMON_SOUND_PATH "Sound/RPPartyCommon/rp_Common_Party.brsar"
#endif

#if defined(PACK_SPORTS)
#define RP_BOOT_SCENE_ID RPSysSceneCreator::cSceneID_RPSportsPackBootScene
#elif defined(PACK_PARTY)
#define RP_BOOT_SCENE_ID RPSysSceneCreator::cSceneID_RPPartyPackBootScene
#endif

/**
 * @brief Updates this scene's state during the load process
 */
void RPSysScene::updateLoad() {}

/**
 * @brief Marks that this scene requires an asynchronous task
 */
void RPSysScene::setTaskAsync() {
    mSceneSetting.setBit(cFlag_TaskAsync);
    mSceneSetting.setBit(cFlag_DoTask);
}

/**
 * @brief Tests whether this scene's asynchronous task has finished
 */
bool RPSysScene::isTaskAsyncFinish() const {
    return mSceneSetting.onBit(cFlag_TaskAsync) &&
           mSceneSetting.offBit(cFlag_DoTask);
}

/**
 * @brief Enables the loading screen display
 */
void RPSysScene::enableSceneLoading() {
    mSceneSetting.setBit(cFlag_SceneLoading);
}

/**
 * @brief Loads this scene's resources asynchronously
 */
void RPSysScene::load() {
    if (mSceneSetting.onBit(cFlag_SceneLoading)) {
        // Need to use loadWithSceneLoading()
        return;
    }

    BOOL success = FALSE;
    OSMessage msg;

    initLoadResource();

    do {
        do {
            RP_GET_INSTANCE(RPSysSystem)->loadFrameWork(true);

            RP_ASSERT(RP_GET_INSTANCE(RPSysSystem)->getDvdThread() != NULL);

            EGG::TaskThread* pDvdThread =
                RP_GET_INSTANCE(RPSysSystem)->getDvdThread();

            msg = pDvdThread->waitQueueMessage( //
                pDvdThread->getEndMessageQueue(), &success);

        } while (!success);
    } while (msg != RP_GET_INSTANCE(RPSysSystem)->getDvdEndMessage());
}

/**
 * @brief Loads this scene's resources asynchronously and displays a loading
 * screen
 */
void RPSysScene::loadWithSceneLoading() {
    if (mSceneSetting.offBit(cFlag_SceneLoading)) {
        // Need to use load()
        return;
    }

    bool finished = false;

    RP_GET_INSTANCE(RPSysSceneMgr)
        ->setSceneStatus(EGG::Fader::STATUS_PREPARE_IN);

    RP_GET_INSTANCE(RPSysSceneMgr)->startSceneFadeIn();

    initLoadResource();

    while (true) {
        BOOL success = FALSE;

        RP_GET_INSTANCE(RPSysSystem)->loadFrameWork(false);

        if (RP_GET_INSTANCE(RPSysSceneMgr)->calcSceneFader()) {
            break;
        }

        if (!finished) {
            RP_ASSERT(RP_GET_INSTANCE(RPSysSystem)->getDvdThread() != NULL);

            EGG::TaskThread* pDvdThread =
                RP_GET_INSTANCE(RPSysSystem)->getDvdThread();

            OSMessage msg = pDvdThread->waitQueueMessage( //
                pDvdThread->getEndMessageQueue(), &success);

            if (success &&
                msg == RP_GET_INSTANCE(RPSysSystem)->getDvdEndMessage()) {

                finished = true;
            }

        } else if (RP_GET_INSTANCE(RPSysSceneMgr)->getSceneStatus() ==
                   EGG::Fader::STATUS_PREPARE_OUT) {

            RP_GET_INSTANCE(RPSysSceneMgr)->startSceneFadeOut();
        }
    }
}

/**
 * @brief Creates the task thread for asset loading
 */
void RPSysScene::initLoadResource() {
    RP_ASSERT(RP_GET_INSTANCE(RPSysSystem)->getDvdThread() != NULL);

    RP_GET_INSTANCE(RPSysSystem)
        ->getDvdThread()
        ->request(loadResourceFunc, //
                  this,             //
                  RP_GET_INSTANCE(RPSysSystem)->getDvdEndMessage());
}

/**
 * @brief Creates the asynchronous task thread if requested by this scene
 */
void RPSysScene::initTaskAsync() {
    if (mSceneSetting.onBit(cFlag_TaskAsync) &&
        mSceneSetting.onBit(cFlag_DoTask)) {

        RP_ASSERT(RP_GET_INSTANCE(RPSysSystem)->getDvdThread() != NULL);

        RP_GET_INSTANCE(RPSysSystem)
            ->getDvdThread()
            ->request(taskAsyncFunc, //
                      this,          //
                      RP_GET_INSTANCE(RPSysSystem)->getDvdEndMessage());
    }
}

/**
 * @brief Polls the status of the DVD task thread
 */
void RPSysScene::updateDvdEndMessage() {
    if (mSceneSetting.onBit(cFlag_TaskAsync) &&
        mSceneSetting.onBit(cFlag_DoTask)) {

        BOOL success = FALSE;

        RP_ASSERT(RP_GET_INSTANCE(RPSysSystem)->getDvdThread() != NULL);

        EGG::TaskThread* pDvdThread =
            RP_GET_INSTANCE(RPSysSystem)->getDvdThread();

        OSMessage msg = pDvdThread->waitQueueMessage(
            pDvdThread->getEndMessageQueue(), &success);

        if (success) {
            if (msg == RP_GET_INSTANCE(RPSysSystem)->getDvdEndMessage()) {
                mSceneSetting.resetBit(cFlag_DoTask);
            } else {
                RP_PANIC("error task finish");
            }
        }
    }
}

/**
 * @brief Polls the status of the NAND task thread
 */
void RPSysScene::updateNandEndMessage() {
    if (!RP_GET_INSTANCE(RPSysSaveDataMgr)->isNandAccessFinish()) {
        BOOL success = FALSE;

        RP_ASSERT(RP_GET_INSTANCE(RPSysSystem)->getNandThread() != NULL);

        EGG::TaskThread* pNandThread =
            RP_GET_INSTANCE(RPSysSystem)->getNandThread();

        OSMessage msg = pNandThread->waitQueueMessage(
            pNandThread->getEndMessageQueue(), &success);

        if (success) {
            if (msg == RP_GET_INSTANCE(RPSysSystem)->getNandEndMessage()) {
                RP_GET_INSTANCE(RPSysSaveDataMgr)->finishNandAccess();
            } else {
                RP_PANIC("error task finish");
            }
        }
    }

    if (!RP_GET_INSTANCE(RPSysHomeMenuMgr)->isActive() &&
        !RP_GET_INSTANCE(RPSysPauseMgr)->isPause()) {

        RP_GET_INSTANCE(RPSysSaveDataMgr)->update(isSceneDisplay());
    }
}

/**
 * @brief Thread function for the LoadResource phase
 *
 * @param pArg Thread function argument
 */
void RPSysScene::loadResourceFunc(void* pArg) {
    RPSysScene* p = static_cast<RPSysScene*>(pArg);

    if (RP_GET_INSTANCE(RPSysSceneCreator)->getAudioType(p->getSceneID()) ==
        RPSysSceneCreator::cAudioType_Common) {

        RP_GET_INSTANCE(RPSndAudioMgr)
            ->openArchive(RP_COMMON_SOUND_PATH, NULL,
                          EGG::ArcPlayer::SARC_STORAGE_DVD, NULL);

        if (p->getSceneID() == RP_BOOT_SCENE_ID) {
            RP_GET_INSTANCE(RPSndAudioMgr)->loadGroup("GROUP_LOGO");
        } else {
            RP_GET_INSTANCE(RPSndAudioMgr)->loadGroup("GROUP_COMMON_01");
        }
    }

    p->LoadResource();
}

/**
 * @brief Thread function for this scene's task
 *
 * @param pArg Thread function argument
 */
void RPSysScene::taskAsyncFunc(void* pArg) {
    RPSysScene* p = static_cast<RPSysScene*>(pArg);

    p->taskAsync();
}
