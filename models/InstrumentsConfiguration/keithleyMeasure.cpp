#include "keithleyMeasure.h"


KeithleyMeasure::KeithleyMeasure(){initializeMeasureParameters();}

KeithleyMeasure::~KeithleyMeasure(){}

/**
 * @brief Initialize the measure parameters of the Keithley. The parameters are filled with default values.
 * @param none
 * @return none
 */
void KeithleyMeasure::initializeMeasureParameters()
{
#if DEBUG == 1
    std::cout<<"Keithley Measure: initializeMeasureParameters: initializing keithley measure parameters"<<std::endl;
#endif

    readbackVoltage = false;
    voltageName = QString("Voltage");
    measureCurrent = true;
    currentName = QString("Current");
    //measurementRange = 0;
    setMeasurementRange(0);
    collectTimestamps = false;
    integration = 1;
    filterType = QString("No Filter");
    filterCount = 0;
}

int KeithleyMeasure::setSetup(QDomElement _elem)
{
#if DEBUG == 1
    std::cout<<"Keithley Measure: setSetup: updates keithley measure setup"<<std::endl;
#endif

    QDomElement keithley2410MeasureElement = _elem.firstChildElement("Keithley2410MeasureParameters").toElement();

    QDomNode voltageNode     = keithley2410MeasureElement.firstChildElement("ReadbackVoltage").toElement().firstChild();
    QDomNode voltNameNode    = keithley2410MeasureElement.firstChildElement("VoltageName").toElement().firstChild();
    QDomNode measCurrNode    = keithley2410MeasureElement.firstChildElement("MeasureCurrent").toElement().firstChild();
    QDomNode currNameNode    = keithley2410MeasureElement.firstChildElement("CurrentName").toElement().firstChild();
    QDomNode measRangeNode   = keithley2410MeasureElement.firstChildElement("CurrentMeasureRange").toElement().firstChild();
    QDomNode timestampsNode  = keithley2410MeasureElement.firstChildElement("CollectTimestamps").toElement().firstChild();
    QDomNode integrationNode = keithley2410MeasureElement.firstChildElement("Integration").toElement().firstChild();
    QDomNode filterNode      = keithley2410MeasureElement.firstChildElement("FilterType").toElement().firstChild();
    QDomNode fCountNode      = keithley2410MeasureElement.firstChildElement("FilterCount").toElement().firstChild();

    if(keithley2410MeasureElement.isNull()  or voltageNode.isNull()     or
       voltNameNode.isNull()                or measCurrNode.isNull()    or
       currNameNode.isNull()                or measRangeNode.isNull()   or
       timestampsNode.isNull()              or integrationNode.isNull() or
       filterNode.isNull()                  or fCountNode.isNull()){
        std::cout<<QString::number(keithley2410MeasureElement.isNull()).toStdString()<<std::endl;
        std::cout<<QString::number(voltageNode.isNull()).toStdString()<<std::endl;
        std::cout<<QString::number(voltNameNode.isNull()).toStdString()<<std::endl;
        std::cout<<QString::number(measCurrNode.isNull()).toStdString()<<std::endl;
        std::cout<<QString::number(currNameNode.isNull()).toStdString()<<std::endl;
        std::cout<<QString::number(measRangeNode.isNull()).toStdString()<<std::endl;
        std::cout<<QString::number(timestampsNode.isNull()).toStdString()<<std::endl;
        std::cout<<QString::number(integrationNode.isNull()).toStdString()<<std::endl;
        std::cout<<QString::number(filterNode.isNull()).toStdString()<<std::endl;
        std::cout<<QString::number(fCountNode.isNull()).toStdString()<<std::endl;

        return -1;}

    this->setReadbackVoltage(QString(voltageNode.toText().data()).toInt());
    this->setVoltageName(QString(voltNameNode.toText().data()));
    this->setMeasureCurrent(QString(measCurrNode.toText().data()).toInt());
    this->setCurrentName(QString(currNameNode.toText().data()));
    this->setMeasurementRange(QString(measRangeNode.toText().data()).toDouble());
    this->setCollectTimestamps(QString(timestampsNode.toText().data()).toInt());
    this->setIntegration(QString(integrationNode.toText().data()).toInt());
    this->setFilterType(QString(filterNode.toText().data()).toInt());
    this->setFilterCount(QString(fCountNode.toText().data()).toInt());

    return 0;
}

QDomElement KeithleyMeasure::toQDomElement()
{
#if DEBUG == 1
    std::cout<<"Keithley Measure: toQDomElement: preparing keithley measure parameters to write them in a .xml document"<<std::endl;
#endif

    QDomDocument doc("MyML");

    QDomElement root = doc.createElement("Keithley2410MeasureParameters");
    doc.appendChild(root);

    QDomElement readbackTag = doc.createElement("ReadbackVoltage");
    root.appendChild(readbackTag);
    QDomText readbackText = doc.createTextNode(QString::number(readbackVoltage));
    readbackTag.appendChild(readbackText);

    QDomElement voltageNameTag = doc.createElement("VoltageName");
    root.appendChild(voltageNameTag);
    QDomText voltageNameText = doc.createTextNode(voltageName);
    voltageNameTag.appendChild(voltageNameText);

    QDomElement measCurrentTag = doc.createElement("MeasureCurrent");
    root.appendChild(measCurrentTag);
    QDomText measCurrText = doc.createTextNode(QString::number(measureCurrent));
    measCurrentTag.appendChild(measCurrText);

    QDomElement currentNameTag = doc.createElement("CurrentName");
    root.appendChild(currentNameTag);
    QDomText currentNameText = doc.createTextNode(currentName);
    currentNameTag.appendChild(currentNameText);

    QDomElement measRangTag = doc.createElement("CurrentMeasureRange");
    root.appendChild(measRangTag);
    QDomText measRangText = doc.createTextNode(QString::number(getMeasurementRangeIndex()/*measurementRange*/));
    measRangTag.appendChild(measRangText);

    QDomElement timestampsTag = doc.createElement("CollectTimestamps");
    root.appendChild(timestampsTag);
    QDomText timestampsText = doc.createTextNode(QString::number(collectTimestamps));
    timestampsTag.appendChild(timestampsText);

    QDomElement integrationTag = doc.createElement("Integration");
    root.appendChild(integrationTag);
    QDomText integrationText = doc.createTextNode(QString::number(getIntegration()));
    integrationTag.appendChild(integrationText);

    QDomElement filterTypeTag = doc.createElement("FilterType");
    root.appendChild(filterTypeTag);
    QDomText filterTypeText = doc.createTextNode(QString::number(getFilterType()));
    filterTypeTag.appendChild(filterTypeText);

    QDomElement filterCountTag = doc.createElement("FilterCount");
    root.appendChild(filterCountTag);
    QDomText filterCountText = doc.createTextNode(QString::number(filterCount));
    filterCountTag.appendChild(filterCountText);

    return root;
}


QString KeithleyMeasure::toString()
{
#if DEBUG == 1
    std::cout<<"Keithley Measure: toString: converts keithley measure parameters to QString format"<<std::endl;
#endif

    QString measure;
    QTextStream stream(&measure);

    QString asteriscSeparator = "*****************************************************";

    stream<<asteriscSeparator<<endl;
    stream<<"****************Keithley Measure*********************"<<endl;
    stream<<"Readback Voltage (1=checked, 0=unchecked): "<< QString::number(readbackVoltage)<<endl;
    stream<<"Voltage Name: "<< voltageName<<endl;
    stream<<"Measure Current(1=checked, 0=unchecked): "<< QString::number(measureCurrent)<<endl;
    stream<<"Current Name: "<< currentName<<endl;
    stream<<"Current Measure Range: "<< QString::number(measurementRange)<<" (A)"<<endl;
    stream<<"Collect Timestamps(1=checked, 0=unchecked): "<< QString::number(collectTimestamps)<<endl;
    stream<<"Integration NPLCs: "<< QString::number(integration)<<endl;
    stream<<"Filter Type: "<< filterType<<endl;
    stream<<"Filter Count: "<< QString::number(filterCount)<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<""<<endl;

    return measure;
}
