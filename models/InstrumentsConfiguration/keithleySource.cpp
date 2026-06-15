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
    sweepType = LINEAR;

    voltageStep = (stopVoltage-startVoltage)/(nPoints-1);


    for (int i=0;i<nPoints;i++)
    {
        sweepVoltageList.push_back(startVoltage + i*voltageStep);
        voltageList.append(startVoltage + i*voltageStep);
    }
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
    QDomNode voltageStepNode = keithley2410SourceElement.firstChildElement("VoltageStep").toElement().firstChild();
    QDomNode cmplNode = keithley2410SourceElement.firstChildElement("CurrentCompliance").toElement().firstChild();
    QDomNode delayNode = keithley2410SourceElement.firstChildElement("SweepDelay").toElement().firstChild();
    QDomNode sweepVoltageListNode = keithley2410SourceElement.firstChildElement("SweepVoltageList").toElement().firstChild();
    QDomNode sweepTypeNode = keithley2410SourceElement.firstChildElement("SweepType").toElement().firstChild();

    if(keithley2410SourceElement.isNull()   or startNode.isNull()   or
       stopNode.isNull()                    or pointsNode.isNull()  or
       cmplNode.isNull()                    or delayNode.isNull()   or
       voltageStepNode.isNull()             or sweepVoltageListNode.isNull()    or
       sweepTypeNode.isNull() ) return -1;

    //El código comentado se puede utilizar (sustityendo al de la izquierda) para poder modificar la lista de valores de un xml existente y que el programa se lo trage

    /*this->setStartVoltage(QString(startNode.toText().data()).toDouble());*/   this->startVoltage = QString(startNode.toText().data()).toDouble();
    /*this->setStopVoltage(QString(stopNode.toText().data()).toDouble());*/     this->stopVoltage = QString(stopNode.toText().data()).toDouble();
    /*this->setNPoints(QString(pointsNode.toText().data()).toInt());*/          this->nPoints = QString(pointsNode.toText().data()).toInt();

    this->voltageStep = QString(voltageStepNode.toText().data()).toDouble();

    this->setCompliance(QString(cmplNode.toText().data()).toDouble());
    this->setSweepDelay(QString(delayNode.toText().data()).toInt());
    this->setSweepVoltageList((QString(sweepVoltageListNode.toText().data())));
    this->setSweepType(QString(sweepTypeNode.toText().data()).toInt());

    #if DEBUG == 1
        std::cout<<Q_FUNC_INFO<<this->toString().toStdString()<<std::endl;
    #endif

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

    QDomElement voltageStepTag = doc.createElement("VoltageStep");
    root.appendChild(voltageStepTag);

    QString vStep;
    QTextStream stream(&vStep);
    stream << fixed << qSetRealNumberPrecision(5) << getVoltageStep();
    QDomText voltageStepText = doc.createTextNode(vStep);
    voltageStepTag.appendChild(voltageStepText);

    actualizeSweepVoltageList();

    std::cout<<this->toString().toStdString()<<std::endl;

    QDomElement sweepVoltageListTag = doc.createElement("SweepVoltageList");
    root.appendChild(sweepVoltageListTag);

    //std::cout<<getSweepVoltageListAsString().toStdString()<<std::endl;

    QDomText sweepVoltageListText = doc.createTextNode(getSweepVoltageListAsString());
    sweepVoltageListTag.appendChild(sweepVoltageListText);

    QDomElement complianceTag = doc.createElement("CurrentCompliance");
    root.appendChild(complianceTag);
    QDomText currentNameText = doc.createTextNode(QString::number(compliance));
    complianceTag.appendChild(currentNameText);

    QDomElement delayTag = doc.createElement("SweepDelay");
    root.appendChild(delayTag);
    QDomText delayText = doc.createTextNode(QString::number(sweepDelay));
    delayTag.appendChild(delayText);

    QDomElement sweepTypeTag = doc.createElement("SweepType");
    root.appendChild(sweepTypeTag);
    QDomText sweepTypeText = doc.createTextNode(QString::number(sweepType));
    sweepTypeTag.appendChild(sweepTypeText);


    return root;
}
void KeithleySource::setSweepVoltageList(const QString _sweepVoltageList)
{
    sweepVoltageList.clear();
    voltageList.clear();

    sweepVoltageList.push_back(0); //esto lo hacemos porque la primera posicion del vector no es capaz de almacenar un valor seguro

    QStringList strList = _sweepVoltageList.split(";");
    QStringListIterator it(strList);

    //std::cout<<"strList lenght = "<<strList.size()<<std::endl;

    while (it.hasNext())
    {
        //it.next();
        double voltageVal = it.next().toDouble();
        std::cout<<"voltage val = "<<voltageVal<<std::endl;
        sweepVoltageList.push_back(voltageVal);
        voltageList.append(voltageVal);
    }
    std::cout<<"sweepVoltageList lenght = "<<sweepVoltageList.size()<<std::endl;
    std::cout<<"VoltageList lenght = "<<voltageList.size()<<std::endl;
}

QString KeithleySource::getVoltageListAsString() const
{
    QString voltageListAsString;
    QTextStream stream(&voltageListAsString);
    bool first = true;
    for (QList<double>::iterator it = getVoltageList().begin() ; it != getVoltageList().end(); it++)
    {
        if (first)
        {
            stream << fixed << qSetRealNumberPrecision(5) <<  *it;
            first = false;
        }else stream << ';' << fixed << qSetRealNumberPrecision(5) << *it;
    }
    return voltageListAsString;
}


QString KeithleySource::getSweepVoltageListAsString() const
{
    QString sweepVoltageListString;
    QTextStream stream(&sweepVoltageListString);
    bool first = true;
    for (std::vector<double>::iterator it = getSweepVoltageList().begin() ; it != getSweepVoltageList().end(); it++)
    {
        if (first)
        {
            it++; // evitamos la primera posicion del vector la cual contiene un valor no conocido
            stream << fixed << qSetRealNumberPrecision(5) <<  *it;
            first = false;
        }else stream << ';' << fixed << qSetRealNumberPrecision(5) << *it;
    }
    return sweepVoltageListString;
}
void KeithleySource::actualizeSweepVoltageList()
{
    #if DEBUG == 1
        std::cout<<Q_FUNC_INFO<<" Actualizing voltage sweep list"<<std::endl;
        std::cout<<Q_FUNC_INFO<<" Start voltage = "<<startVoltage<<std::endl;
        std::cout<<Q_FUNC_INFO<<" Voltage step = "<<voltageStep<<std::endl;
    #endif

    sweepVoltageList.clear();
    voltageList.clear();

    sweepVoltageList.push_back(0); // esto lo hacemos porque la primera posicion del vector no es capaz de almacenar un valor seguro

    for (int i=0;i<nPoints;i++)
    {
        sweepVoltageList.push_back(startVoltage + i*voltageStep);
        voltageList.append(startVoltage + i*voltageStep);
    }
    #if DEBUG == 1
        //std::cout<<Q_FUNC_INFO<<" Voltage sweep list length = "<<sweepVoltageList.size()<<std::endl;
        //std::cout<<Q_FUNC_INFO<<" Voltage list length = "<<voltageList.size()<<std::endl;
    #endif

}

QString KeithleySource::toString()
{
    #if DEBUG == 1
        std::cout<<Q_FUNC_INFO<<std::endl;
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
    stream<<"Sweep Delay: "<< QString::number(sweepDelay)<<" s"<<endl;
    stream<<"Sweep Type: ";
    if (getSweepType() == LINEAR) {stream << "LINEAR";} else {stream << "CUSTOM";} stream<<endl;
    stream<<"Voltage Step: ";
    if (getSweepType() == LINEAR) {stream << QString::number(getVoltageStep());} else {stream << "NOT DEFINED";} stream<<endl;
    //stream<<"Sweep Voltage List: "; stream<<getSweepVoltageListAsString(); stream<<endl;
    //stream<<"Voltage List: "; stream<<getVoltageListAsString(); stream<<endl;

    stream<<asteriscSeparator<<endl;
    stream<<""<<endl;

    return measure;
}
