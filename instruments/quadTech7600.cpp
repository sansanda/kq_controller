#include "quadTech7600.h"
#include <QApplication>
#include "iostream"

Quadtech7600::Quadtech7600(QString* _name,
                           QString* _idn,
                           QString* _reference,
                           QString* _manufacturer,
                           int      _gpibAddress);

Quadtech7600::Quadtech7600();
Quadtech7600::~Quadtech7600();

int Quadtech7600::checkPresence(){

    int status = EXIT_SUCCESS;
    qDebug()<<"Q7600: Checking the presence of the instrument";

    status = gpib->checkPresence();
    //status = Gpib::checkPresence();

    return status;
}

/**
 * @brief Requests the instrument identification.
 * @param none
 * @return QString parameter with the instrument identification.
 */
QString Quadtech7600::getIDN()
{
    QString output = scpicf->idnQuery();

    if(gpib->isNoError())
        gpib->write(output.toLocal8Bit().data());

    QString result = "";

    gpib->sendReadQueryAndGetResultAsString(100, result);
    return result;
    //return idnQuery().toString();
}

/**
 * @brief Sets the primary parameter following the user instructions. Also, the information is translated to
 *        do the communication with the instrument.
 * @param integer of the combobox element selected by the user in the Instrument Configuration View.
 * @returns none
 */
void Quadtech7600::setPrimaryParameter(int _pPar){

    QString output = QString(PRIMARY_PARAMETER);

    switch(_pPar){
    case INDEX_PPAR_CS:
        output.append(SERIE_CAPACITOR);
        break;
    case INDEX_PPAR_CP:
        output.append(PARALLEL_CAPACITOR);
        break;
    default:
        output.append(SERIE_CAPACITOR);
        break;
    }

    //writeToGPIB(output);
    gpib->write(output);
}

/**
 * @brief Sets the secondary parameter following the user instructions. Also, the information is translated to
 *        do the communication with the instrument.
 * @param integer of the combobox element selected by the user in the Instrument Configuration View.
 * @return none
 */
void Quadtech7600::setSecondaryParameter(int _sPar){

    QString output = QString(SECONDARY_PARAMETER);
    switch(_sPar){
    case INDEX_SPAR_NONE:
        output.append(NO_SEC_PARAMETER);
        break;
    case INDEX_SPAR_RS:
        output.append(SERIE_RESISTANCE);
        break;
    case INDEX_SPAR_RP:
        output.append(PARALLEL_RESISTANCE);
        break;
    default:
        output.append(NO_SEC_PARAMETER);
        break;
    }

    //writeToGPIB(output);
    gpib->write(output);
}

/**
 * @brief Sets the desired value for the frequency in the Quadtech7600.
 * @param double parameter with the desired value.
 * @return none
 */
void Quadtech7600::setFrequency(double _freq){

    QString output = QString(FREQUENCY).arg(_freq);

    //writeToGPIB(output);
    gpib->write(output);
}

/**
 * @brief Configures the measure range for the Quadtech 7600.
 * @param none
 * @return none
 */
void Quadtech7600::setRange(){
    QString output = QString("CONF:RANG AUTO");

    //writeToGPIB(output);
    gpib->write(output);
}

/**
 * @brief Sets the delay time between measures of the Quadtech 7600.
 * @param integer parameter with the desired tiem between measures (in miliseconds)
 * @return none
 */
void Quadtech7600::setMeasurementDelay(int _md){

    QString output;
    if(_md == 0) {output = QString(MEASUREMENT_DELAY).arg("AUTO");}
    else {output = QString(MEASUREMENT_DELAY).arg(_md);}

    //writeToGPIB(output);
    gpib->write(output);
}

/**
 * @brief Configures the AC Signal appllied to do the measures. Only voltage mode available.
 * @param none
 * @return none
 */
void Quadtech7600::setACSignal(){

    QString output = QString("CONF:ACTY V");
    //writeToGPIB(output);
    gpib->write(output);
}

/**
 * @brief Sets the AC signal amplitude (it has to be called after the setACSignal method).
 * @param double parameter with the desired value.
 * @return none
 */
void Quadtech7600::setACValue(double _acv){

    QString output = QString(AC_VALUE).arg(_acv);

    //writeToGPIB(output);
    gpib->write(output);
}

/**
 * @brief Quadtech7600::setDCVoltageBias sets the external DV Voltage Mode
 * @param _index: int parameter with the desired selection (0 = Off; 1 = INTernal; 2 = EXTernal)
 * @return none
 */
void Quadtech7600::setDCVoltageBias(int _index)
{
    QString output = QString("CONF:BIAS ");

    switch(_index)
    {
    case INDEX_BIAS_OFF:
        output.append("OFF");
        break;
    case INDEX_BIAS_INT:
        output.append("INT");
        break;
    case INDEX_BIAS_EXT:
        output.append("EXT");
        break;
    }

    if(gpib->isNoError())
        gpib->write(output);
}

/**
 * @brief Sets the measure accuracy of the Quadtech 7600. (e.g. FAST: faster but lower precission). Also does
 *        the translation for the GPIB interface communication.
 * @param integer parameter with the index of the selected parameter in the Instruments Configuration View
 * @return none
 */
void Quadtech7600::setMeasurementAccuracy(int _ma){

    QString output = QString(MEASUREMENT_ACCURACY);

    switch(_ma){
    case INDEX_MAC_FAST:
        output.append(MA_FAST);
        break;
    case INDEX_MAC_MEDIUM:
        output.append(MA_MEDIUM);
        break;
    case INDEX_MAC_SLOW:
        output.append(MA_SLOW);
        break;
    default:
        output.append(MA_MEDIUM);
        break;
    }

    //writeToGPIB(output);
    gpib->write(output);
}

/**
 * @brief Configure the number of measures to be taken before show an average value as the final result of the measure.
 * @param integer value with the desired number of measures.
 * @return none
 */
void Quadtech7600::setMeasuresToAverage(int _am){

    QString output;

    if(_am == 0) output = QString(AVERAGE_MEASURES).arg(1);
    else output = QString(AVERAGE_MEASURES).arg(_am);

    //writeToGPIB(output);
    gpib->write(output);
}

void Quadtech7600::getMeasure()
{
    QString output = QString(MEASURE);
    //writeToGPIB(output);
    gpib->write(output);
}

/**
 * @brief Returns the value of the measured primary parameter.
 * @param none
 * @return double parameter with the primary parameter's measure result.
 */
double Quadtech7600::getPrimaryParameter()
{
    QVariant measure = fetch();
    QString resultPP = measure.toString();

    int rem = resultPP.length() - resultPP.indexOf("F") + 1;
    resultPP = resultPP.remove(resultPP.indexOf("F"), rem);
    resultPP = resultPP.remove(resultPP.indexOf("C"), resultPP.indexOf("C")+3);

    double value = resultPP.toDouble();

    return value;

}

/**
 * @brief Returns the value of the measured secondary parameter.
 * @param none
 * @return double parameter with the secondary parameter's measure result.
 */
double Quadtech7600::getSecondaryParameter()
{
    QVariant measure = fetch();
    QString resultSP = measure.toString();

    resultSP = resultSP.remove(resultSP.indexOf("C"), resultSP.indexOf("R")+3);
    int rem2 = resultSP.length() - resultSP.indexOf("S") + 10;
    resultSP = resultSP.remove(resultSP.indexOf("O"), rem2);

    double value = resultSP.toDouble();

    return value;

}

/**
 * @brief Demands to the Quadtech to show the most recent measurement results.
 * @param none
 * @return QVariant parameter with the requested values. It can be a value or a list of values depending on
 *         the number of the new measurements done.
 */
QVariant Quadtech7600::fetch(){
    QString output = QString("FETC?");
    qDebug()<<output.toLocal8Bit().data();
    if(gpib->isNoError()){
        gpib->write(output.toLocal8Bit().data());
    }
    int size = 42;
    QVariant result;
    gpib->read(size, result);

    return result;
}

/**
 * @brief Set display type to measured parameter
 * @param none
 * @return none
 */
void Quadtech7600::setDisplayType(){

    QString output = QString("CONF:DISP M");
    //writeToGPIB(output);
    gpib->write(output);
}

/**
 * @brief Sets the result format. There are two options: scientific or engineering format.
 *        By now, only available SCI option.
 * @param none
 * @return none
 */
void Quadtech7600::setResultFormat(){

    //QString opt = QString("SCI");//ENG
    QString output = QString("CONF:FRES SCI"); //%1").arg(opt);

    //writeToGPIB(output);
    gpib->write(output);
}

/**
 * @brief Resets QuadTech's buffer
 * @param none
 * @return none
 */
void Quadtech7600::reset()
{
    QString output = QString("RST");
    //writeToGPIB(output);
    gpib->write(output);
}

void Quadtech7600::stopMeasure()
{
    QString output = QString("STOP");
    //writeToGPIB(output);
    gpib->write(output);
}

void Quadtech7600::configTrigger(){

    QString opt = QString("EXT");//INT or EXT
    QString output = QString("CONF:TRIG ").append(opt);

    //writeToGPIB(output);
    gpib->write(output);
}
void Quadtech7600::configTriggerAsInt()
{
    QString output = QString("CONF:TRIG INT");

    //writeToGPIB(output);
    gpib->write(output);
}

void Quadtech7600::configTriggerAsExt()
{
    QString output = QString("CONF:TRIG EXT");

    //writeToGPIB(output);
    gpib->write(output);
}

