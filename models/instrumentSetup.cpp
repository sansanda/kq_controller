#include "instrumentSetup.h"


InstrumentSetup::InstrumentSetup(QString* _name,
                                 QString* _idn,
                                 QString* _reference,
                                 QString* _manufacturer,
                                 QString* _obs):Setup(_name)
{
    setIDN(_idn);
    setReference(_reference);
    setManufacturer(_manufacturer);
    setObs(_obs);
}

InstrumentSetup::InstrumentSetup()
{
    setIDN(new QString("default IDN"));
    setReference(new QString("default reference"));
    setManufacturer(new QString("default manufacturer"));
    setObs(new QString("default obs"));
}
InstrumentSetup::~InstrumentSetup(){}

/**
 * @brief Transliterate the instrument parameters to write them as a child elements for a xml file.
 * @param none
 * @return QDomElement parameter with the child elements for the xml file.
 */
QDomElement InstrumentSetup::toQDomElement()
{
#if DEBUG == 1
    std::cout<<"Instrument Setup: toQDomElement: preparing instrument parameters to be written in a .xml file"<<std::endl;
#endif

    QDomDocument doc("MyML");

    QDomElement root = doc.createElement("InstrumentSetup");
    doc.appendChild(root);

    QDomElement nameTag = doc.createElement("name");
    root.appendChild(nameTag);

    QDomText nameText = doc.createTextNode(*getName());
    nameTag.appendChild(nameText);

    QDomElement idnTag = doc.createElement("idn");
    root.appendChild(idnTag);

    QDomText idnText = doc.createTextNode(*getIDN());
    idnTag.appendChild(idnText);

    QDomElement refTag = doc.createElement("reference");
    root.appendChild(refTag);

    QDomText refText = doc.createTextNode(*getReference());
    refTag.appendChild(refText);

    QDomElement manufactTag = doc.createElement("manufacturer");
    root.appendChild(manufactTag);

    QDomText manufactText = doc.createTextNode(*getManufacturer());
    manufactTag.appendChild(manufactText);

    QDomElement obsTag = doc.createElement("obsevations");
    root.appendChild(obsTag);

    QDomText obsText = doc.createTextNode(*getObs());
    obsTag.appendChild(obsText);

    return root;
}
