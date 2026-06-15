#include "keithley2410Setup.h"

Keithley2410Setup::Keithley2410Setup(QString*         _name,
                                     QString*         _idn,
                                     QString*         _reference,
                                     QString*         _manufacturer,
                                     QString*         _obs,
                                     KeithleyMeasure* _keithleyMeasure,
                                     KeithleySource*  _keithleySource): InstrumentSetup(_name, _idn, _reference, _manufacturer, _obs)
{
    kaddr = new GPIBPort();
    initializeParameters();
    setKeithleyMeasure(_keithleyMeasure);
    setKeithleySource(_keithleySource);
}

Keithley2410Setup::Keithley2410Setup():InstrumentSetup()
{
    kaddr = new GPIBPort();
    initializeParameters();
    setKeithleyMeasure(new KeithleyMeasure());
    setKeithleySource(new KeithleySource());
}

Keithley2410Setup::~Keithley2410Setup(){}

/**
 * @brief Sets the GPIB address.
 * @param none
 * @return none
 */
void Keithley2410Setup::initializeParameters()
{
#if DEBUG == 1
    std::cout<<"Keithley2410 Setup: initializeParameters: initializing Keithley parameters..."<<std::endl;
#endif
    gpibAddr = 30;
    rearTerminals = false;
    setKeithleyReference(QString("Keithley 2410 GPIB Addr"));
    //kaddr->setAddress(24);
}

/**
 * @brief If a saved setup is opened, the loaded keithley setup  is transliterated from the xml format and the setup
 *        is updated with the new values.
 * @param QDomElement parameter with the loaded setup.
 * @return 0 if the loading process has ended successfully
 * @return -1 if a problem has been found.
 */
int Keithley2410Setup::setSetup (QDomElement _elem)
{
#if DEBUG == 1
    std::cout<<"Keithley 2410 Setup: setSetup: updates Keithley setup"<<std::endl;
#endif

    // Get the first child of the root who is Keithley2410Setup
    QDomElement keithley2410SetupElement        = _elem.firstChildElement("Keithley2410Setup").toElement();

    QDomNode nameNode           = keithley2410SetupElement.firstChildElement("name").toElement().firstChild();
    QDomNode idnNode            = keithley2410SetupElement.firstChildElement("idn").toElement().firstChild();
    QDomNode referenceNode      = keithley2410SetupElement.firstChildElement("reference").toElement().firstChild();
    QDomNode gpibAddrNode       = keithley2410SetupElement.firstChildElement("gpibAddr").toElement().firstChild();
    QDomNode terminalsNode      = keithley2410SetupElement.firstChildElement("rearTerminals").toElement().firstChild();

    if (keithley2410SetupElement.isNull() or
        nameNode.isNull() or
        idnNode.isNull() or
        referenceNode.isNull() or
        gpibAddrNode.isNull() //or
            ) return -1;

    if(terminalsNode.isNull()) this->rearTerminals = false;
    else this->rearTerminals = terminalsNode.toText().data().toInt();

    this->setName(new QString(nameNode.toText().data()));
    this->setIDN(new QString(idnNode.toText().data()));
    this->setKeithleyReference(QString(referenceNode.toText().data()));
    //this->kaddr->setAddress(gpibAddrNode.toText().data().toInt());
    this->gpibAddr = gpibAddrNode.toText().data().toInt();

    if(this->getKeithleyMeasure()->setSetup(keithley2410SetupElement) == -1){return NULL;}
    if(this->getKeithleySource()->setSetup(keithley2410SetupElement) == -1){return NULL;}

    return 0;
}

/**
 * @brief Writes the keithley setup parameters in xml format to save the setup.
 * @param none
 * @return QDomElement with the setup parameters in child xml format.
 */
QDomElement Keithley2410Setup::toQDomElement()
{
#if DEBUG == 1
    std::cout<<"Keithley 2410 Setup: toQDomElement: preparing Keithley setup to write it in a .xml document"<<std::endl;
#endif

    QDomDocument doc("MyML");

    QDomElement root = doc.createElement("Keithley2410Setup");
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

    QDomText refText = doc.createTextNode(getKeithleyReference());
    refTag.appendChild(refText);

    QDomElement gpibAddrTag = doc.createElement("gpibAddr");
    root.appendChild(gpibAddrTag);

    QDomText gpibAddrText = doc.createTextNode(QString::number(gpibAddr));
    //QDomText gpibAddrText = doc.createTextNode(QString::number(kaddr->getAddress()));
    gpibAddrTag.appendChild(gpibAddrText);

    QDomElement rearTerSelTag = doc.createElement("rearTerminals");
    root.appendChild(rearTerSelTag);
    QDomText rearTerSelText = doc.createTextNode(QString::number(rearTerminals));
    rearTerSelTag.appendChild(rearTerSelText);

    root.appendChild(getKeithleyMeasure()->toQDomElement());
    root.appendChild(getKeithleySource()->toQDomElement());

    return root;
}


QString Keithley2410Setup::toString()
{
#if DEBUG == 1
    std::cout<<"Keithley 2410 Setup: toString: sets the Keithley parameters into QString type"<<std::endl;
#endif

    QString measure;
    QTextStream stream(&measure);

    QString asteriscSeparator = "*****************************************************";

    stream<<""<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<"Keitheley Reference: "<<getKeithleyReference()<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<"*****************Keithley Setup**********************"<<endl;
    stream<<asteriscSeparator<<endl;

    stream<<keithleySource->toString()<<endl;
    stream<<keithleyMeasure->toString()<<endl;

    return measure;

}
