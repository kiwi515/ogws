#include <Pack/RPAssert.h>
#include <Pack/RPAudio.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <egg/core.h>

#include <revolution/GX.h>

//! Unused data
RPSysScene::UnkStruct RPSysScene::lbl_804BF4D0;

/**
 * @brief Tests whether this scene is fully visible
 */
bool RPSysScene::isSceneDisplay() const {
    return RP_GET_INSTANCE(RPSysSceneMgr)->isDisplay();
}

/**
 * @brief Tests whether this scene is visibly obscured
 */
bool RPSysScene::isSceneBlank() const {
    return RP_GET_INSTANCE(RPSysSceneMgr)->isBlank();
}

/**
 * @brief Tests whether a scene change is allowed
 */
bool RPSysScene::isSceneChangeEnable() const {
    return RP_GET_INSTANCE(RPSysSceneMgr)->isSceneChangeEnable();
}

/**
 * @brief Tests whether NAND access is allowed
 */
bool RPSysScene::isNandAccessEnable() const {
    return !RP_GET_INSTANCE(RPSysSceneMgr)->isFadeOut() &&
           RP_GET_INSTANCE(RPSysSceneMgr)->isTaskFinished();
}

/**
 * @brief Sets the duration of all faders
 *
 * @param frame Fade duration, in frames
 */
void RPSysScene::setFadeFrame(u16 frame) {
    RP_GET_INSTANCE(RPSysSceneMgr)->setFadeFrame(frame);
}

/**
 * @brief Gets the color of the manager fader
 */
nw4r::ut::Color RPSysScene::getFadeColor() const {
    return RP_GET_INSTANCE(RPSysSceneMgr)->getFadeColor();
}

/**
 * @brief Sets the color of all faders
 *
 * @param color Fade color
 */
void RPSysScene::setFadeColor(nw4r::ut::Color color) {
    RP_GET_INSTANCE(RPSysSceneMgr)->setFadeColor(color);
}

/**
 * @brief Sets the color of the scene fader
 *
 * @param color Fade color
 */
void RPSysScene::setSceneFadeColor(nw4r::ut::Color color) {
    RP_GET_INSTANCE(RPSysSceneMgr)->setSceneFadeColor(color);
}

/**
 * @brief Begins fading in the scene fader
 *
 * @return Success
 */
bool RPSysScene::startFadeIn() {
    return RP_GET_INSTANCE(RPSysSceneMgr)->startSceneFadeIn();
}

/**
 * @brief Begins fading out the scene fader
 *
 * @return Success
 */
bool RPSysScene::startFadeOut() {
    return RP_GET_INSTANCE(RPSysSceneMgr)->startSceneFadeOut();
}

/**
 * @brief Toggles screen dimming
 * @note If "Screen Saver Mode" is disabled, dimming is always OFF.
 *
 * @param enable Whether to dim the screen
 */
void RPSysScene::setDimming(bool enable) {
    RP_GET_INSTANCE(RPSysSystem)->setDimming(enable);
}

/**
 * @brief Constructor
 */
RPSysScene::RPSysScene()
    : mpSceneRenderer(NULL),
      mpCommonObject(NULL),
      mpSceneEffect(NULL),
      mpSceneHeap(NULL),
      mCreatorSceneID(-1) {}

/**
 * @brief Enters this scene
 */
void RPSysScene::enter() {
    construct();
    Configure();

    if (!mSceneSetting.onBit(cFlag_Null)) {
        RP_GET_INSTANCE(RPSysSceneMgr)->drawMgrFader();

        load();
        loadWithSceneLoading();
    }

    init();
    Reset();

    if (!mSceneSetting.onBit(cFlag_Null)) {
        RP_GET_INSTANCE(RPSysSceneMgr)->startMgrFadeIn();
    }
}

/**
 * @brief Re-initializes this scene
 */
void RPSysScene::reinit() {
    outgoingScene();

    init();
    Reset();

    if (!mSceneSetting.onBit(cFlag_Null)) {
        RP_GET_INSTANCE(RPSysSceneMgr)->startMgrFadeIn();
    }
}

/**
 * @brief Prepares for destruction of (and transition from) a child scene
 */
void RPSysScene::incoming_childDestroy() {
    init();
    Reset();

    if (!mSceneSetting.onBit(cFlag_Null)) {
        RP_GET_INSTANCE(RPSysSceneMgr)->startMgrFadeIn();
    }
}

/**
 * @brief Updates this scene's state
 */
void RPSysScene::calc() {
    RP_ASSERT(mSceneSetting.offBit(cFlag_Null));

    if (!RP_GET_INSTANCE(RPSysDvdStatus)->isErrorOccured()) {
        mpCommonObject->preUpdate();

        updateLoad();

        if (RP_GET_INSTANCE(RPSysSceneMgr)->isNormalState() &&
            !RP_GET_INSTANCE(RPSysHomeMenuMgr)->isActive() &&
            !RP_GET_INSTANCE(RPSysPauseMgr)->isPause()) {

            mpSceneRenderer->PreCalculate();
            Calculate();
            mpSceneRenderer->PostCalculate();
        } else {
            mpSceneRenderer->CalculateInPause();
        }

        RP_GET_INSTANCE(RP_DEBUG_STUB_0)->Calculate();
        RP_GET_INSTANCE(RPSysHostIOSocketManager)->Update();

        mpCommonObject->postUpdate();
    }

    updateDvdEndMessage();
    updateNandEndMessage();
}

/**
 * @brief Renders this scene's state
 */
void RPSysScene::draw() {
    RP_ASSERT(mSceneSetting.offBit(cFlag_Null));

    RP_GET_INSTANCE(RPSysKokeshiManager)->UpdateStoreManager();

    RPGrpRenderer::Begin();
    {
        mpSceneRenderer->Rendering();

        RPGrpRenderer::StartDebugDraw();
        RP_GET_INSTANCE(RP_DEBUG_STUB_0)->DebugDraw();
    }
    RPGrpRenderer::End();
}

/**
 * @brief Prepares for creation of (and transition to) a child scene
 */
void RPSysScene::outgoing_childCreate() {
    outgoingScene();
}

/**
 * @brief Exits this scene
 */
void RPSysScene::exit() {
    outgoingScene();
    Exit();
    exitScenePost();
}

/**
 * @brief Constructs this scene's members
 */
void RPSysScene::construct() {
    EGG::Allocator* pAllocator = new EGG::Allocator(getHeap());
    RP_ASSERT(pAllocator != NULL);

    mpSceneRenderer = RPGrpRenderer::Construct(pAllocator, getSceneID());
    RP_ASSERT(mpSceneRenderer != NULL);

    mpSceneRenderer->BecomeCurrent();
    RPGrpRenderer::GetCurrent()->AppendDrawObject(*this);

    mpCommonObject = new RPSysCommonObject();
    RP_ASSERT(mpCommonObject != NULL);

    mpSceneEffect = new RPSysEffectCreator(RPSysEffectMgr::cCreatorType_Scene);
    RP_ASSERT(mpSceneEffect != NULL);

    RP_GET_INSTANCE(RPSysKokeshiManager)->Reset();

    RPSysSceneCreator::EAudioType audioType =
        RP_GET_INSTANCE(RPSysSceneCreator)->getAudioType(getSceneID());

    if (audioType == RPSysSceneCreator::cAudioType_Common) {
        RP_GET_INSTANCE(RPSndAudioMgr)->configureTitle();
    }

    RPSysSceneCreator::EAttribute attribute =
        RP_GET_INSTANCE(RPSysSceneCreator)->getAttribute(getSceneID());

    if (attribute == RPSysSceneCreator::cAttribute_MiniGame) {
        RP_GET_INSTANCE(RPSysPlayerMgr)->loadAllData();

    } else if (attribute == RPSysSceneCreator::cAttribute_Title ||
               attribute == RPSysSceneCreator::cAttribute_Menu) {

        RP_GET_INSTANCE(RPSysPlayerMgr)->reset();
    }
}

/**
 * @brief Initializes this scene
 */
void RPSysScene::init() {
    RPSysCoreController::initScene();

    RP_GET_INSTANCE(RPSysTextWriter)->Reset();

    if (!mSceneSetting.onBit(cFlag_Null)) {
        initTaskAsync();
    }

    mpSceneRenderer->BecomeCurrent();
    mpCommonObject->init();

    RP_GET_INSTANCE(RPSysSceneMgr)->resetFadeColor();
    RP_GET_INSTANCE(RPSysSceneMgr)->resetFadeFrame();
    RP_GET_INSTANCE(RPSysSceneMgr)
        ->setSceneStatus(EGG::Fader::STATUS_PREPARE_OUT);

    RP_GET_INSTANCE(RPSysSceneMgr)->resetGuard();
    setDimming(true);

    RP_GET_INSTANCE(RPSysEffectMgr)
        ->setCreator(mpSceneEffect, RPSysEffectMgr::cCreatorType_Scene);
}

/**
 * @brief Finalizes this scene after being exited
 */
void RPSysScene::exitScenePost() {
    GXDrawDone();
    mpSceneRenderer->Destruct();

    if (mpSceneHeap != NULL) {
        RP_GET_INSTANCE(RPSysSystem)->destroyHeap(mpSceneHeap);
    }

    RP_ASSERT(mSceneSetting.offBit(cFlag_TaskAsync) || mSceneSetting.offBit(cFlag_DoTask));
}

/**
 * @brief Prepares this scene to be exited
 */
void RPSysScene::outgoingScene() {
    RPSysCoreController::stopMotorAll();

    RP_GET_INSTANCE(RPSysEffectMgr)->stopAllEffect();
    RP_GET_INSTANCE(RPSysEffectMgr)->resetCreator(mpSceneEffect);
}

/**
 * @brief Sets this scene's parent/creator ID
 *
 * @param id ID of this scene's parent/creator
 */
void RPSysScene::setCreatorSceneID(s32 id) {
    mCreatorSceneID = id;
}

/**
 * @brief Gets this scene's parent/creator ID
 */
s32 RPSysScene::getCreatorSceneID() const {
    return mCreatorSceneID;
}

/**
 * @brief Marks this scene as a null/root scene
 */
void RPSysScene::setNullScene() {
    mSceneSetting.setBit(cFlag_Null);
}
