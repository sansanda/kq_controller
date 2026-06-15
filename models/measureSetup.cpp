#include "measureSetup.h"


MeasureSetup::MeasureSetup( QString                 *_name,
                            InstrumentsSetup        *_iSetup/*,
                            MeasureStepsSetup       *_mss*/):Setup(_name)
{
    setInstrumentsSetup     (_iSetup);
    //setMeasureStepsSetup    (_mss);
}

MeasureSetup::MeasureSetup():Setup()
{
    is = new InstrumentsSetup();
    //setInstrumentsSetup(new InstrumentsSetup());
    //setMeasureStepsSetup(new MeasureStepsSetup());
}
MeasureSetup::~MeasureSetup(){}

/**
 * @brief Updates instruments and measure steps setup.
 * @param Setup parameter with the new setup.
 * @return none
 */
void MeasureSetup::updateSetup(Setup* _s)
{
#if DEBUG == 1
    std::cout<<"Measure Setup: updateSetup: updates instruments setups for the measure"<<std::endl;
#endif

    if(_s->inherits("InstrumentsSetup")){updateInstrumentsSetup((InstrumentsSetup*)_s);}
    //if(_s->inherits("MeasureStepsSetup")){updateMeasureStepsSetup((MeasureStepsSetup*)_s);}
}

/**
 * @brief Updates instruments setup.
 * @param InstrumentsSetup parameter with the new setup.
 * @return none
 */
void MeasureSetup::updateInstrumentsSetup(InstrumentsSetup* _iSetup)
{
#if DEBUG == 1
    std::cout<<"Measure Setup: updateInstrumentsSetup: updating instruments setup..."<<std::endl;
#endif
    setInstrumentsSetup(_iSetup);
}

/**
 * @brief Updates measure steps setup.
 * @param MeasureStepsSetup parameter with the new setup.
 * @return none
 */
//void MeasureSetup::updateMeasureStepsSetup(MeasureStepsSetup *_mss){setMeasureStepsSetup(_mss);}

/**
 * @brief Writes instruments and measure steps setup in child elements for xml format.
 * @param none
 * @return QDomElement with the global setup in xml format.
 */
QDomElement MeasureSetup::toQDomElement()
{
#if DEBUG == 1
    std::cout<<"Measure Setup: toQDomElement: preparing measure setup write it in a .xml file"<<std::endl;
#endif

    QDomDocument doc("MyML");

    QDomElement root = doc.createElement("MeasureSetup");
    doc.appendChild(root);

    root.setAttribute("filePath",*getFilePath());
    root.setAttribute("isSaved",QString::number(isSaved()));

    root.appendChild(getInstrumentsSetup()->toQDomElement());

    return root;
}
