#include <Pack/RPSystem.h>

/******************************************************************************
 *
 * RPSysTagParm
 *
 ******************************************************************************/

/**
 * @brief Constructor
 *
 * @param pParent Parent container
 * @param pTag Parameter tag
 */
RPSysTagParm::RPSysTagParm(RPSysTagParameters* pParent, char* pTag)
    : mpTag(pTag), mpNext(NULL) {

    pParent->add(this);
}

/**
 * @brief Gets this parameter's tag name
 */
char* RPSysTagParm::getTag() {
    return mpTag;
}

/**
 * @brief Accesses the next parameter
 */
RPSysTagParm* RPSysTagParm::getNext() {
    return mpNext;
}

/**
 * @brief Sets the next parameter
 *
 * @param pNext Next parameter
 */
void RPSysTagParm::setNext(RPSysTagParm* pNext) {
    mpNext = pNext;
}

/******************************************************************************
 *
 * RPSysPrimTagParm<int>
 *
 ******************************************************************************/

/**
 * @brief Reads this parameter's value
 *
 * @param rStream Input stream
 */
template <> void RPSysPrimTagParm<int>::read(EGG::Stream& rStream) {
    mValue = rStream.read_s32();
}

/**
 * @brief Writes this parameter's value
 *
 * @param rStream Output stream
 */
template <> void RPSysPrimTagParm<int>::write(EGG::Stream& rStream) {
    rStream.write_s32(mValue);
}

/**
 * @brief Prints this parameter's value
 */
template <> void RPSysPrimTagParm<int>::dump() {}

/******************************************************************************
 *
 * RPSysStringTagParm
 *
 ******************************************************************************/

/**
 * @brief Constructor
 *
 * @param pParent Parent container
 * @param pTag Parameter tag
 */
RPSysStringTagParm::RPSysStringTagParm(RPSysTagParameters* pParent, char* pTag)
    : RPSysTagParm(pParent, pTag), mpValue(NULL) {}

/**
 * @brief Reads this parameter's value
 *
 * @param rStream Input stream
 */
void RPSysStringTagParm::read(EGG::Stream& rStream) {
    mpValue = const_cast<char*>(rStream.readString(NULL, 0));
}

/**
 * @brief Writes this parameter's value
 *
 * @param rStream Output stream
 */
void RPSysStringTagParm::write(EGG::Stream& rStream) {
    rStream.writeString(const_cast<char*>(mpValue));
}

/**
 * @brief Prints this parameter's value
 */
void RPSysStringTagParm::dump() {}

/******************************************************************************
 *
 * RPSysTagParameters
 *
 ******************************************************************************/

/**
 * @brief Constructor
 *
 * @param pName Parameter group name
 */
RPSysTagParameters::RPSysTagParameters(char* pName)
    : mpName(pName), mpParameters(NULL) {}

/**
 * @brief Appends a new child parameter to this group
 *
 * @param pChild Child parameter
 */
void RPSysTagParameters::add(RPSysTagParm* pChild) {
    if (mpParameters != NULL) {
        pChild->setNext(mpParameters);
        mpParameters = pChild;
    } else {
        mpParameters = pChild;
    }
}

/******************************************************************************
 *
 * RPSysTagParm implementation
 *
 ******************************************************************************/

/**
 * @brief Reads this parameter's value
 *
 * @param rStream Input stream
 */
void RPSysTagParm::read(EGG::Stream& /* rStream */) {}

/**
 * @brief Writes this parameter's value
 *
 * @param rStream Output stream
 */
void RPSysTagParm::write(EGG::Stream& /* rStream */) {}

/**
 * @brief Prints this parameter's value
 */
void RPSysTagParm::dump() {}
