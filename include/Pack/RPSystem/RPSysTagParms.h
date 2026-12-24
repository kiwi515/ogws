#ifndef RP_SYSTEM_TAG_PARMS_H
#define RP_SYSTEM_TAG_PARMS_H
#include <Pack/types_pack.h>

#include <egg/core.h>

//! @addtogroup rp_system
//! @{

// Forward declarations
class RPSysTagParameters;

/**
 * @brief Base class for tag parameters
 */
class RPSysTagParm {
public:
    /**
     * @brief Constructor
     *
     * @param pParent Parent container
     * @param pTag Parameter tag
     */
    RPSysTagParm(RPSysTagParameters* pParent, char* pTag);

    /**
     * @brief Reads this parameter's value
     *
     * @param rStream Input stream
     */
    virtual void read(EGG::Stream& rStream); // at 0x8
    /**
     * @brief Writes this parameter's value
     *
     * @param rStream Output stream
     */
    virtual void write(EGG::Stream& rStream); // at 0xC
    /**
     * @brief Prints this parameter's value
     */
    virtual void dump(); // at 0x10

    /**
     * @brief Gets this parameter's tag name
     */
    char* getTag();

    /**
     * @brief Accesses the next parameter
     */
    RPSysTagParm* getNext();
    /**
     * @brief Sets the next parameter
     *
     * @param pNext Next parameter
     */
    void setNext(RPSysTagParm* pNext);

private:
    //! Parameter tag
    char* mpTag; // at 0x4
    //! Next parameter in group
    RPSysTagParm* mpNext; // at 0x8
};

/**
 * @brief Primitive-typed tag parameter
 *
 * @tparam T Parameter primitive type
 */
template <typename T> class RPSysPrimTagParm : public RPSysTagParm {
public:
    /**
     * @brief Constructor
     *
     * @param pParent Parent container
     * @param pTag Parameter tag
     */
    RPSysPrimTagParm(RPSysTagParameters* pParent, char* pTag)
        : RPSysTagParm(pParent, pTag) {}

    /**
     * @brief Reads this parameter's value
     *
     * @param rStream Input stream
     */
    virtual void read(EGG::Stream& rStream) override; // at 0x8
    /**
     * @brief Writes this parameter's value
     *
     * @param rStream Output stream
     */
    virtual void write(EGG::Stream& rStream) override; // at 0xC
    /**
     * @brief Prints this parameter's value
     */
    virtual void dump() override; // at 0x10

    /**
     * @brief Sets this parameter's value
     *
     * @param value New value
     */
    void set(T value) {
        mValue = value;
    }

    /**
     * @brief Accesses this parameter's value
     */
    T& operator()() {
        return mValue;
    }

private:
    //! Parameter value
    T mValue; // at 0xC
};

/**
 * @brief String-typed tag parameter
 */
class RPSysStringTagParm : public RPSysTagParm {
public:
    /**
     * @brief Constructor
     *
     * @param pParent Parent container
     * @param pTag Parameter tag
     */
    RPSysStringTagParm(RPSysTagParameters* pParent, char* pTag);

    /**
     * @brief Reads this parameter's value
     *
     * @param rStream Input stream
     */
    virtual void read(EGG::Stream& rStream) override; // at 0x8
    /**
     * @brief Writes this parameter's value
     *
     * @param rStream Output stream
     */
    virtual void write(EGG::Stream& rStream) override; // at 0xC
    /**
     * @brief Prints this parameter's value
     */
    virtual void dump() override; // at 0x10

    /**
     * @brief Sets this parameter's value
     *
     * @param pValue New value
     */
    void set(char* pValue) {
        mpValue = pValue;
    }

    /**
     * @brief Accesses this parameter's value
     */
    char*& operator()() {
        return mpValue;
    }

private:
    //! Parameter value
    char* mpValue; // at 0xC
};

/**
 * @brief Group of tag parameters
 */
class RPSysTagParameters {
public:
    /**
     * @brief Constructor
     *
     * @param pName Parameter group name
     */
    explicit RPSysTagParameters(char* pName);

    /**
     * @brief Appends a new child parameter to this group
     *
     * @param pChild Child parameter
     */
    void add(RPSysTagParm* pChild);

private:
    //! Name of parameter group
    char* mpName; // at 0x0
    //! Child parameters
    RPSysTagParm* mpParameters; // at 0x4
};

//! @}

#endif
