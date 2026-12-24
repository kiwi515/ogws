#ifndef RP_SYSTEM_SCENE_H
#define RP_SYSTEM_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>

#include <egg/core.h>

//! @addtogroup rp_system
//! @{

// Forward declarations
class RPSysCommonObject;

/**
 * @brief Pack Project scene
 */
class RPSysScene : public EGG::Scene, public IRPGrpDrawObject {
    friend class RPSysSceneCreator;

public:
    struct UnkStruct {
        u32 unk0;
        UnkStruct() : unk0(0) {}
    };

public:
    /**
     * @brief Constructor
     */
    RPSysScene();

    /**
     * @name Internal events
     * @brief These functions are internal, and should not be overriden.
     */
    /**@{*/
    /**
     * @brief Updates this scene's state
     */
    virtual void calc() override; // at 0xC

    /**
     * @brief Renders this scene's state
     */
    virtual void draw() override; // at 0x10

    /**
     * @brief Enters this scene
     */
    virtual void enter() override; // at 0x14

    /**
     * @brief Exits this scene
     */
    virtual void exit() override; // at 0x18

    /**
     * @brief Re-initializes this scene
     */
    virtual void reinit() override; // at 0x1C

    /**
     * @brief Prepares for destruction of (and transition from) a child scene
     */
    virtual void incoming_childDestroy() override; // at 0x20

    /**
     * @brief Prepares for creation of (and transition to) a child scene
     */
    virtual void outgoing_childCreate() override; // at 0x24
    /**@}*/

    /**
     * @name Lifecycle hooks
     * @brief These functions are mostly empty stubs, and should be overridden
     * to provide scene functionality.
     */
    /**@{*/
    virtual UnkStruct& vf3C() {
        return lbl_804BF4D0;
    } // at 0x3C

    /**
     * @brief Callback for pause menu changes
     *
     * @param enter Whether the pause menu is being entered
     */
    virtual void pauseCallBack(bool /* enter */) {} // at 0x40

    /**
     * @brief Initializes this scene's state for the first time
     */
    virtual void Configure() {} // at 0x44

    /**
     * @brief Loads the assets required by this scene
     */
    virtual void LoadResource() {} // at 0x48

    /**
     * @brief Re-initializes this scene's state
     */
    virtual void Reset() {} // at 0x4C

    /**
     * @brief Updates this scene's state
     */
    virtual void Calculate() {} // at 0x50

    /**
     * @brief Exits this scene
     */
    virtual void Exit() {} // at 0x54

    /**
     * @brief Runs an asynchronous task on the DVD thread
     */
    virtual void taskAsync() {} // at 0x58
    /**@}*/

    /**
     * @brief Tests whether this scene is fully visible
     */
    bool isSceneDisplay() const;

    /**
     * @brief Tests whether this scene is visibly obscured
     */
    bool isSceneBlank() const;

    /**
     * @brief Tests whether a scene change is allowed
     */
    bool isSceneChangeEnable() const;

    /**
     * @brief Tests whether NAND access is allowed
     */
    bool isNandAccessEnable() const;

    /**
     * @brief Sets the duration of all faders
     *
     * @param frame Fade duration, in frames
     */
    void setFadeFrame(u16 frame);

    /**
     * @brief Gets the color of the manager fader
     */
    nw4r::ut::Color getFadeColor() const;

    /**
     * @brief Sets the color of all faders
     *
     * @param color Fade color
     */
    void setFadeColor(nw4r::ut::Color color);

    /**
     * @brief Sets the color of the scene fader
     *
     * @param color Fade color
     */
    void setSceneFadeColor(nw4r::ut::Color color);

    /**
     * @brief Begins fading in the scene fader
     *
     * @return Success
     */
    bool startFadeIn();

    /**
     * @brief Begins fading out the scene fader
     *
     * @return Success
     */
    bool startFadeOut();

    /**
     * @brief Toggles screen dimming
     * @note If "Screen Saver Mode" is disabled, dimming is always OFF.
     *
     * @param enable Whether to dim the screen
     */
    void setDimming(bool enable);

    /**
     * @brief Sets this scene's parent/creator ID
     *
     * @param id ID of this scene's parent/creator
     */
    void setCreatorSceneID(s32 id);

    /**
     * @brief Gets this scene's parent/creator ID
     */
    s32 getCreatorSceneID() const;

    /**
     * @brief Marks this scene as a null/root scene
     */
    void setNullScene();

    /**
     * @brief Marks that this scene requires an asynchronous task
     */
    void setTaskAsync();

    /**
     * @brief Tests whether this scene's asynchronous task has finished
     */
    bool isTaskAsyncFinish() const;

    /**
     * @brief Displays the game's build date timestamp
     *
     * @param color Text color
     */
    void drawTimeStamp(nw4r::ut::Color color);

    /**
     * @brief Gets this scene's renderer
     */
    RPGrpRenderer* getSceneRenderer() const {
        return mpSceneRenderer;
    }

    /**
     * @brief Gets this scene's effect creator
     */
    RPSysEffectCreator* getSceneEffect() const {
        return mpSceneEffect;
    }

private:
    /**
     * @brief Constructs this scene's members
     */
    void construct();

    /**
     * @brief Initializes this scene
     */
    void init();

    /**
     * @brief Finalizes this scene after being exited
     */
    void exitScenePost();

    /**
     * @brief Prepares this scene to be exited
     */
    void outgoingScene();

    /**
     * @brief Updates this scene's state during the load process
     */
    void updateLoad();

    /**
     * @brief Enables the loading screen display
     */
    void enableSceneLoading();

    /**
     * @brief Loads this scene's resources asynchronously
     */
    void load();

    /**
     * @brief Loads this scene's resources asynchronously and displays a loading
     * screen
     */
    void loadWithSceneLoading();

    /**
     * @brief Creates the task thread for asset loading
     */
    void initLoadResource();

    /**
     * @brief Creates the asynchronous task thread if requested by this scene
     */
    void initTaskAsync();

    /**
     * @brief Polls the status of the DVD task thread
     */
    void updateDvdEndMessage();

    /**
     * @brief Polls the status of the NAND task thread
     */
    void updateNandEndMessage();

    /**
     * @brief Thread function for the LoadResource phase
     *
     * @param pArg Thread function argument
     */
    static void loadResourceFunc(void* pArg);

    /**
     * @brief Thread function for this scene's task
     *
     * @param pArg Thread function argument
     */
    static void taskAsyncFunc(void* pArg);

private:
    /**
     * @brief Scene setting flags
     */
    enum {
        cFlag_SceneLoading, //!< Display the loading screen
        cFlag_TaskAsync,    //!< This scene requested an asynchronous task
        cFlag_DoTask,       //!< The asynchronous task is running
        cFlag_Null,         //!< This scene is a null/root scene
    };

private:
    //! Unused data
    static UnkStruct lbl_804BF4D0;

    //! Scene renderer
    RPGrpRenderer* mpSceneRenderer; // at 0x2C
    //! Common functionality
    RPSysCommonObject* mpCommonObject; // at 0x30
    //! Scene effect creator
    RPSysEffectCreator* mpSceneEffect; // at 0x34
    //! Scene heap
    EGG::Heap* mpSceneHeap; // at 0x38
    //! Scene settings
    EGG::TBitFlag<u32> mSceneSetting; // at 0x3C
    //! ID of the previous scene
    s32 mCreatorSceneID; // at 0x40
};

//! @}

#endif
