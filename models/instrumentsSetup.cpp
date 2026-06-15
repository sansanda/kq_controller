#include "instrumentsSetup.h"

InstrumentsSetup::InstrumentsSetup(QString             *_name,
                                   QString              _reference,
                                   Keithley2410Setup   *_keithley2400Setup,
                                   Quadtech7600Setup   *_quadtech7600Setup):Setup(_name)
{
    setDUTReference(_reference);
    setKeithley2410Setup(_keithley2400Setup);
    setQuadtech7600Setup(_quadtech7600Setup);
}
InstrumentsSetup::InstrumentsSetup():Setup()
{
    setDUTReference(QString("Default reference"));
    setKeithley2410Setup(new Keithley2410Setup());
    setQuadtech7600Setup(new Quadtech7600Setup());
}

InstrumentsSetup::~InstrumentsSetup(){}

/**
 * @brief Updates the instruments setup in case there is any change. A previous Setup parameter inheritance comprobation is done
 *        to guarantee the compatibility with the InstrumentsSetup class.
 * @param Setup parameter with the new setup to be implemented.
 * @return none
 */
void InstrumentsSetup::updateSetup(Setup* _s)
{
#if DEBUG == 1
    std::cout<<"Instrument Setup: updateSetup: updates the corresponding instrument setup"<<std::endl;
#endif

    if (_s->inherits("InstrumentsSetup"))
    {
        updateDUTReference      (((InstrumentsSetup*)_s)->getDUTReference());
        updateKeythleySetup     (((InstrumentsSetup*)_s)->getKeithley2410Setup());
        updateQuadtechSetup     (((InstrumentsSetup*)_s)->getQuadtech7600Setup());
    }
}

/**
 * @brief Updates DUT reference
 * @param QString with the new reference
 * @return none
 */
void InstrumentsSetup::updateDUTReference(QString _ref)
{
#if DEBUG == 1
    std::cout<<"Instruments Setup: updateDUTReference: updating SUT Reference..."<<std::endl;
#endif
    setDUTReference(_ref);
}

/**
 * @brief Updates Keithley setup
 * @param Keithley2410Setup parameter with the new keithley setup.
 * @return none
 */
void InstrumentsSetup::updateKeythleySetup(Keithley2410Setup* _k2410)
{
#if DEBUG == 1
    std::cout<<"Instruments Setup: updateKeithleySetup: updating Keithley setup..."<<std::endl;
#endif
    setKeithley2410Setup(_k2410);
}

/**
 * @brief Updates Quadtech setup.
 * @param Quadtech7600Setup parameter with the new quadtech setup.
 * @return none
 */
void InstrumentsSetup::updateQuadtechSetup(Quadtech7600Setup *_q7600)
{
#if DEBUG == 1
    std::cout<<"Instruments Setup: updateQuadtechSetup: updating Quadtech setup..."<<std::endl;
#endif
    setQuadtech7600Setup(_q7600);
}

/**
 * @brief Transliterates the instruments setup elements to child elements to write them in a xml file.
 * @param none
 * @return QDomElement parameter with the child elements written.
 */
QDomElement InstrumentsSetup::toQDomElement()
{
#if DEBUG == 1
    std::cout<<"Instruments Setup: toQDomElement: preparing instruments parameters to write them in a .xml file"<<std::endl;
#endif

    QDomDocument doc("MyML");

    QDomElement root = doc.createElement("InstrumentsSetup");
    doc.appendChild(root);

    QDomElement dutRefTag = doc.createElement("DUTReference");
    root.appendChild(dutRefTag);

    QDomText dutText = doc.createTextNode(getDUTReference());
    dutRefTag.appendChild(dutText);

    //root.appendChild(getDUTReference());
    root.appendChild(getKeithley2410Setup()->toQDomElement());
    root.appendChild(getQuadtech7600Setup()->toQDomElement());

    return root;
}
