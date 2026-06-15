#include "quadtech7600setup.h"

Quadtech7600Setup::Quadtech7600Setup(QString* _name,
                                     QString* _idn,
                                     QString* _reference,
                                     QString* _manufacturer,
                                     QString* _obs):InstrumentSetup(_name, _idn, _reference, _manufacturer, _obs)
{
    qaddr = new GPIBPort();
    initializeParameters();
}

Quadtech7600Setup::Quadtech7600Setup():InstrumentSetup()
{
    qaddr = new GPIBPort;
    initializeParameters();
}
Quadtech7600Setup::~Quadtech7600Setup(){}

/**
 * @brief Initialize Quadtech setup parameters with default values.
 * @param none
 * @return none
 */
void Quadtech7600Setup::initializeParameters()
{
#if DEBUG == 1
    std::cout<<"QuadTech 7600 Setup: initializeParameters: initializing Quadtech Parameters"<<std::endl;
#endif

    gpibAddr = 15;
    //qaddr->setAddress(4);
    setQuadtechReference(QString("Quadtech 7600 GPIB Addr"));
    setPrimaryParameter(0);
    setSecondaryParameter(0);
    frequency = 1000000;
    rangeHold = 0;
    rangeLocked = 0;
    delayTime = 0;
    voltageAmplitude = 0.5;
    voltageBias = 0;
    setMeasureAccuracy(1);
    averageMeasures = 8;
    stabilizationTime = 1;

}

/**
 * @brief Sets a new Quadtech setup from a xml file.
 * @param QDomElement with child elements that the function has to transliterate for quadtech setup.
 * @return 0 if the loading process ends properly.
 * @return -1 if there is any problem during the loading process.
 */
int Quadtech7600Setup::setSetup (QDomElement _elem)
{
#if DEBUG == 1
    std::cout<<"QuadTech 7600 Setup: setSetup: updating QuadTech setup..."<<std::endl;
#endif
    // Get the first child of the root who is QuadTech7600Setup
    QDomElement QuadTech7600SetupElement        =_elem.firstChildElement("QuadTech7600Setup").toElement();

    QDomNode nameNode           = QuadTech7600SetupElement.firstChildElement("name").toElement().firstChild();
    QDomNode idnNode            = QuadTech7600SetupElement.firstChildElement("idn").toElement().firstChild();
    QDomNode referenceNode      = QuadTech7600SetupElement.firstChildElement("reference").toElement().firstChild();
    QDomNode gpibAddrNode       = QuadTech7600SetupElement.firstChildElement("gpibAddr").toElement().firstChild();
    QDomNode primNode           = QuadTech7600SetupElement.firstChildElement("PrimaryParameter").toElement().firstChild();
    QDomNode secNode            = QuadTech7600SetupElement.firstChildElement("SecondaryParameter").toElement().firstChild();
    QDomNode frequencyNode      = QuadTech7600SetupElement.firstChildElement("Frequency").toElement().firstChild();
    QDomNode delayNode          = QuadTech7600SetupElement.firstChildElement("DelayTime").toElement().firstChild();
    QDomNode voltNode           = QuadTech7600SetupElement.firstChildElement("VoltageAmplitude").toElement().firstChild();
    QDomNode vBiasNode          = QuadTech7600SetupElement.firstChildElement("VoltageBias").toElement().firstChild();
    QDomNode accNode            = QuadTech7600SetupElement.firstChildElement("MeasureAccuracy").toElement().firstChild();
    QDomNode avNode             = QuadTech7600SetupElement.firstChildElement("AverageMeasures").toElement().firstChild();

    if (QuadTech7600SetupElement.isNull()   or nameNode.isNull()        or
        idnNode.isNull()                    or referenceNode.isNull()   or
        gpibAddrNode.isNull()               or primNode.isNull()        or
        secNode.isNull()                    or frequencyNode.isNull()   or
        delayNode.isNull()                  or voltNode.isNull()        or
        accNode.isNull()                    or avNode.isNull()) return -1;

    if(vBiasNode.isNull()) voltageBias = 0;
    else setDCVoltageBias(vBiasNode.toText().data().toInt());

    this->setName(new QString(nameNode.toText().data()));
    this->setIDN(new QString(idnNode.toText().data()));
    this->setQuadtechReference(QString(referenceNode.toText().data()));
    this->gpibAddr = gpibAddrNode.toText().data().toInt();
    //this->qaddr->setAddress(gpibAddrNode.toText().data().toInt());
    this->setPrimaryParameter(QString(primNode.toText().data()).toInt());
    this->setSecondaryParameter(QString(secNode.toText().data()).toInt());
    this->setFrequency(QString(frequencyNode.toText().data()).toDouble());
    this->setVoltageAmplitude(QString(voltNode.toText().data()).toDouble());
    this->setDelayTime(QString(delayNode.toText().data()).toInt());
    this->setMeasureAccuracy(QString(accNode.toText().data()).toInt());
    this->setAverageMeasures(QString(avNode.toText().data()).toInt());

    return 0;
}

/**
 * @brief Transliterates quadtech setup parameters to write them in xml format.
 * @param none
 * @return QDomElement parameter with the quadtech setup parameters ready to write in a xml file.
 */
QDomElement Quadtech7600Setup::toQDomElement()
{
#if DEBUG == 1
    std::cout<<"QuadTech 7600 Setup: toQDomElement: preparing Quadtech setup to write it in a .xml file..."<<std::endl;
#endif

    QDomDocument doc("MyML");

    QDomElement root = doc.createElement("QuadTech7600Setup");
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

    QDomText refText = doc.createTextNode(getQuadtechReference());
    refTag.appendChild(refText);

    QDomElement gpibAddrTag = doc.createElement("gpibAddr");
    root.appendChild(gpibAddrTag);

    QDomText gpibAddrText = doc.createTextNode(QString::number(gpibAddr));
    //QDomText gpibAddrText = doc.createTextNode(QString::number(qaddr->getAddress()));
    gpibAddrTag.appendChild(gpibAddrText);

    QDomElement primParTag = doc.createElement("PrimaryParameter");
    root.appendChild(primParTag);
    QDomText primParText = doc.createTextNode(QString::number(getPrimaryParameter()));
    primParTag.appendChild(primParText);

    QDomElement secParTag = doc.createElement("SecondaryParameter");
    root.appendChild(secParTag);
    QDomText secParText = doc.createTextNode(QString::number(getSecondaryParameter()));
    secParTag.appendChild(secParText);

    QDomElement frequencyTag = doc.createElement("Frequency");
    root.appendChild(frequencyTag);
    QDomText frequencyText = doc.createTextNode(QString::number(frequency));
    frequencyTag.appendChild(frequencyText);

    QDomElement vAmpTag = doc.createElement("VoltageAmplitude");
    root.appendChild(vAmpTag);
    QDomText vAmpText = doc.createTextNode(QString::number(voltageAmplitude));
    vAmpTag.appendChild(vAmpText);

    QDomElement vBiasTag = doc.createElement("VoltageBias");
    root.appendChild(vBiasTag);
    QDomText vBiasText = doc.createTextNode(QString::number(voltageBias));
    vBiasTag.appendChild(vBiasText);

    QDomElement delayTag = doc.createElement("DelayTime");
    root.appendChild(delayTag);
    QDomText delayText = doc.createTextNode(QString::number(delayTime));
    delayTag.appendChild(delayText);

    QDomElement measAcTag = doc.createElement("MeasureAccuracy");
    root.appendChild(measAcTag);
    QDomText measAcText = doc.createTextNode(QString::number(getMeasureAccuracy()));
    measAcTag.appendChild(measAcText);

    QDomElement avMeasTag = doc.createElement("AverageMeasures");
    root.appendChild(avMeasTag);
    QDomText avMeasText = doc.createTextNode(QString::number(averageMeasures));
    avMeasTag.appendChild(avMeasText);

    return root;
}

QString Quadtech7600Setup::toString()
{
#if DEBUG == 1
    std::cout<<"Quadtech 7600 Setup: toQString: sets Quadtech setup to QString mode"<<std::endl;
#endif

    QString res;
    QTextStream stream(&res);

    QString asteriscSeparator = "*****************************************************";

    stream<<""<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<"QuadTech Reference: "<<getQuadtechReference()<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<"*****************QuadTech Setup**********************"<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<"****************QuadTech Source**********************"<<endl;
    stream<<"Primary Parameter: "<<primaryParameter<<endl;
    stream<<"Secondary Parameter: "<<secondaryParameter<<endl;
    stream<<"Frequency: "<<QString::number(frequency)<<" Hz"<<endl;
    stream<<"AC Voltage Amplitude: "<<QString::number(voltageAmplitude)<<" V"<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<"****************QuadTech Measure*********************"<<endl;
    stream<<"Delay Time: "<<QString::number(delayTime)<<" ms"<<endl;
    stream<<"Measure Accuracy: "<<measureAccuracy<<endl;
    stream<<"Measures to Average: "<<QString::number(averageMeasures)<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<""<<endl;

    return res;

}
