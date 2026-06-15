#include "keithleySource.h"


KeithleySource::KeithleySource(){initializeSourceParameters();}

KeithleySource::~KeithleySource(){}

/**
 * @brief Initialize the source parameters for the Keithley. The parameters are filled with default values.
 * @param none
 * @return none
 */
void KeithleySource::initializeSourceParameters()
{
#if DEBUG == 1
    std::cout<<"KeithleySource: initializeSourceParameters: initialize keithley source parameters"<<std::endl;
#endif

    startVoltage = 0;
    stopVoltage = 100;
    nPoints = 101;
    compliance = 0.000001;
    sweepDelay = 0;
}

int KeithleySource::setSetup(QDomElement _elem)
{
#if DEBUG == 1
    std::cout<<"Keithley Source: setSetup: updates keithley source setup values"<<std::endl;
#endif

    QDomElement keithley2410SourceElement = _elem.firstChildElement("Keithley2410SourceParameters").toElement();

    QDomNode startNode = keithley2410SourceElement.firstChildElement("StartVoltage").toElement().firstChild();
    QDomNode stopNode = keithley2410SourceElement.firstChildElement("StopVoltage").toElement().firstChild();
    QDomNode pointsNode = keithley2410SourceElement.firstChildElement("NumberOfPoints").toElement().firstChild();
    QDomNode cmplNode = keithley2410SourceElement.firstChildElement("CurrentCompliance").toElement().firstChild();
    //QDomNode delayNode = keithley2410SourceElement.firstChildElement("SweepDelay").toElement().firstChild();

    if(keithley2410SourceElement.isNull()   or startNode.isNull()   or
       stopNode.isNull()                    or pointsNode.isNull()    or
       cmplNode.isNull()                    /*or delayNode.isNull()*/) return -1;

    this->setStartVoltage(QString(startNode.toText().data()).toDouble());
    this->setStopVoltage(QString(stopNode.toText().data()).toDouble());
    this->setNPoints(QString(pointsNode.toText().data()).toInt());
    this->setCompliance(QString(cmplNode.toText().data()).toDouble());
    //this->setSweepDelay(QString(delayNode.toText().data()).toInt());

    return 0;
}

QDomElement KeithleySource::toQDomElement()
{
#if DEBUG == 1
    std::cout<<"Keithley Source: toQDomElement: preparing keithley source parameters to write them in a .xml document with the setup"<<std::endl;
#endif

    QDomDocument doc("MyML");

    QDomElement root = doc.createElement("Keithley2410SourceParameters");
    doc.appendChild(root);

    QDomElement startTag = doc.createElement("StartVoltage");
    root.appendChild(startTag);
    QDomText startText = doc.createTextNode(QString::number(startVoltage));
    startTag.appendChild(startText);

    QDomElement stopTag = doc.createElement("StopVoltage");
    root.appendChild(stopTag);
    QDomText stopText = doc.createTextNode(QString::number(stopVoltage));
    stopTag.appendChild(stopText);

    QDomElement pointsTag = doc.createElement("NumberOfPoints");
    root.appendChild(pointsTag);
    QDomText pointsText = doc.createTextNode(QString::number(nPoints));
    pointsTag.appendChild(pointsText);

    QDomElement complianceTag = doc.createElement("CurrentCompliance");
    root.appendChild(complianceTag);
    QDomText currentNameText = doc.createTextNode(QString::number(compliance));
    complianceTag.appendChild(currentNameText);

//    QDomElement delayTag = doc.createElement("SweepDelay");
//    root.appendChild(delayTag);
//    QDomText delayText = doc.createTextNode(QString::number(sweepDelay));
//    delayTag.appendChild(delayText);

    return root;
}

QString KeithleySource::toString()
{
#if DEBUG == 1
    std::cout<<"Keithley Source: toString: preparing keithley source parameters to write them in a .txt file"<<std::endl;
#endif

    QString measure;
    QTextStream stream(&measure);

    QString asteriscSeparator = "*****************************************************";

    stream<<asteriscSeparator<<endl;
    stream<<"****************Keithley Source**********************"<<endl;
    stream<<"Start Voltage: "<< QString::number(startVoltage)<<" V"<<endl;
    stream<<"Stop Voltage: "<< QString::number(stopVoltage)<<" V"<<endl;
    stream<<"Number of Measures: "<< QString::number(nPoints)<<endl;
    stream<<"Current Compliance: "<< QString::number(compliance)<<" A"<<endl;
    //stream<<"Sweep Delay: "<< QString::number(sweepDelay)<<" s"<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<""<<endl;

    return measure;
}
