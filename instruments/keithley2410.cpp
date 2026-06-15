#include "keithley2410.h"
#include <QApplication>
#include "iostream"

Keithley2410::Keithley2410(QString* _name,
                     QString* _idn,
                     QString* _reference,
                     QString* _manufacturer,
                     int      _gpibAddress);

Keithley2410::Keithley2410();

Keithley2410::~Keithley2410();


/**
 * @brief check the connection with the instrument sending the IDN query and waiting for an error or not.
 *
 * @param pad is an integer that represents the primary GPIB address where from the Keithley 2400.
 */
int Keithley2410::checkPresence()
{
    int status = EXIT_SUCCESS;
    qDebug()<<"K24XX: Checking the presence of the instrument";
    status = gpib->checkPresence();
    //status = Gpib::errors();

    return status;
}

/**
  * @brief SMU Output Off Mode configuration
  *
  * @param smuOffModeIndex Is an integer used to decode the type of output mode, from the comboBox
  * index(widget) in the keithley2400 config UI.
  */
QString Keithley2410::getIDN()
{
    //idnQuery().toString();
    QString output = scpicf->idnQuery();

    if(gpib->isNoError())
        gpib->write(output.toLocal8Bit().data());

    QString result = "";

    gpib->sendReadQueryAndGetResultAsString(100, result);

    return result;
}

/**
  * @brief
  *
  * @param none
  */
void Keithley2410::sendINIT()
{
    QString output = scpicf->initTrigger();
    if(gpib->isNoError()) gpib->write(output.toLocal8Bit().data());
}

/**
  * @brief
  *
  * @param none
  */
QString Keithley2410::sendFetchQueryAndReadResult()
{
    QString result = "";
    char measure[100 + 50];

    QString output = scpicf->fetchQuery();
    if(gpib->isNoError()) gpib->write(output.toLocal8Bit().data());

    gpib->read( measure,100);
    result = QString(QVariant(measure).toString());

    return result;
}


/**
  * @brief SMU Output Off Mode configuration
  *
  * @param smuOffModeIndex Is an integer used to decode the type of output mode, from the comboBox
  * index(widget) in the keithley2400 config UI.
  */
void Keithley2410::smuOffMode(int smuOffModeIndex)
{
    QString output;
    switch ( smuOffModeIndex ) {
    case NORMAL:
        output = QString(":OUTP:SMOD NORM");
        break;
    case HIGH_Z:
        output = QString(":OUTP:SMOD HIMP");
        break;
    case ZERO:
        output = QString(":OUTP:SMOD ZERO");
        break;
    case GUARD:
        output = QString(":OUTP:SMOD GUAR");
        break;
    default:
        output = QString(":OUTP:SMOD NORM");
        break;
    }
    qDebug() << output.toLocal8Bit().data();
    //writeToGPIB(output);
    gpib->write(output);
}


/**
  * @brief SMU Auto Zero configuration
  *
  * @param smuAutoZeroIndex Is an integer used to decode the type of auto zero config, from
  * combo box index(widget) in the keithley2400 config UI.
  */

void Keithley2410::smuAutoZero(int smuAutoZeroIndex)
{
    QString output;
    switch ( smuAutoZeroIndex ) {
    case AZERO_ALWAYS:
        output = QString(":SYST:AZER:STAT ON");
        break;
    case AZERO_ONCE:
        output = QString(":SYST:AZER:STAT ONCE");
        break;
    case AZERO_OFF:
        output = QString(":SYST:AZER:STAT OFF");
        break;
    default:
        output = QString(":SYST:AZER:STAT ON");
        break;
    }

    qDebug() << output.toLocal8Bit().data();
    //writeToGPIB(output);
    gpib->write(output);
}


/**
  * @brief SMU Source Mode configuration
  *
  * @param sourceModeIndex Is an integer used to decode the type of source mode, from the comboBox
  * index(widget) in the keithley2400 config UI.
  */
void Keithley2410::sourceMode(int sourceModeIndex)
{
    if ( voltageMeasureType( sourceModeIndex ) ) setInVoltageSourceMode();
    else if ( currentMeasureType( sourceModeIndex ) ) setInCurrentSourceMode();
}


/**
  * @author David Sánchez Sánchez
  * @brief SMU Sets the Keithley In Voltage Source Mode
  *
  * @param none
  */
void Keithley2410::setInVoltageSourceMode()
{
    //Scpi::setInVoltageSourceMode();
    QString output = scpicf->setInVoltageSourceMode();

    if(gpib->isNoError())
        gpib->write(output.toLocal8Bit().data());
}

void Keithley2410::setInCurrentSourceMode()
{
    //Scpi::setInCurrentSourceMode();
    QString output = scpicf->setInCurrentSourceMode();

    if(gpib->isNoError())
        gpib->write(output.toLocal8Bit().data());
}

void Keithley2410::setFixedVoltageSourceMode()
{
    //Scpi::setInFixedVoltageSourceMode();
    QString output = scpicf->setInFixedVoltageSourceMode();

    if(gpib->isNoError())
        gpib->write(output.toLocal8Bit().data());
}

void Keithley2410::setFixedCurrentSourceMode()
{
    //Scpi::setInFixedCurrentSourceMode();
    QString output = scpicf->setInCurrentSourceMode();

    if(gpib->isNoError())
        gpib->write(output.toLocal8Bit().data());
}

void Keithley2410::setInVoltageMeasureMode()
{
    //Scpi::setInVoltageMeasureMode();
    QString output = scpicf->setInVoltageMeasureMode();

    if(gpib->isNoError())
        gpib->write(output.toLocal8Bit().data());
}

void Keithley2410::setInCurrentMeasureMode()
{
    //Scpi::setInCurrentMeasureMode();
    QString output = scpicf->setInCurrentMeasureMode();

    if(gpib->isNoError())
        gpib->write(output.toLocal8Bit().data());
}

void Keithley2410::sourceRange(int sourceModeIndex, double sourceRange)
{
    if ( voltageMeasureType( sourceModeIndex ) ) setVoltageSourceRange(sourceRange);
    else if ( currentMeasureType( sourceModeIndex ) ) setCurrentSourceRange(sourceRange);
}

void Keithley2410::setVoltageSourceRange(double _range)
{
    //Scpi::setVoltageSourceRange(_range);
    QString output = scpicf->setVoltageSourceRange(_range);

    if(gpib->isNoError())
        gpib->write(output.toLocal8Bit().data());
}

/**
 * @brief Sets voltage source in auto range mode.
 * @param integer value. 1 to turn on auto range mode and 0 to turn off
 * @return none
 */
void Keithley2410::setVoltageSourceRangeInAuto(int state)
{
    QString output = QString(":SOUR:VOLT:RANG:AUTO %1").arg(state);
    //writeToGPIB(output);
    //write(output);
    gpib->write(output);
}

void Keithley2410::setCurrentSourceRange(double _range)
{
    //Scpi::setCurrentSourceRange(_range);
    QString output = scpicf->setCurrentSourceRange(_range);

    if(gpib->isNoError())
        gpib->write(output.toLocal8Bit().data());
}


/**
  * @brief Data format selection.
  *
  * @param sourceModeIndex An int that cointains the source mode index (current or voltage).
  * @param readbackSource A bool that indicates wether or not readback source value.
  * @param readMeasure A bool that indicates wether or not read the measure result.
  * @param collectTimestamps A bool that indicates wether or not retrieves the time stamps.
  */
void Keithley2410::formatElements(int  sourceModeIndex,
                                  bool readbackSource,
                                  bool readMeasure,
                                  bool collectTimestamps)
{
    QList <QString> formatElements; // A Qlist is filled with all the data elements desired
    // this list is used to generate the proper GPIB instruction

    if( voltageMeasureType( sourceModeIndex ) ){
        if(readbackSource)
            formatElements.append("VOLT");
        if(readMeasure)
            formatElements.append("CURR");
        if(collectTimestamps)
            formatElements.append("TIME");
    }

    else if ( currentMeasureType( sourceModeIndex ) ){
        if(readMeasure)
            formatElements.append("VOLT");
        if(readbackSource)
            formatElements.append("CURR");
        if(collectTimestamps)
            formatElements.append("TIME");
    }

    // Forcing format elements for retrieved data
    // the user has no need control this

    //En caso de que se quiera dar la opcion al usuario mirar keithleyK24xx.cpp en cadec
    QString output = ":FORM:ELEM VOLT, CURR, TIME";

    //writeToGPIB(output);
    gpib->write(output);
}


/**
  * @brief Data format selection to current reading only.
  */

void Keithley2410::setFormatCurrentReadingOnly()
{
    QString output = ":FORM:ELEM CURR";

    //writeToGPIB(output);
    gpib->write(output);
}


/**
  * @brief Data format selection to voltage reading only.
  */
void Keithley2410::setFormatVoltageReadingOnly()
{
    QString output = ":FORM:ELEM VOLT";

    qDebug() << output.toLocal8Bit().data();
    //writeToGPIB(output);
    gpib->write(output);
}


/**
  * @brief Disable all measurement functions.
  */
void Keithley2410::disableAllMeasurementFunctions()
{
    QString output = ":SENS:FUNC:OFF:ALL";
    //writeToGPIB(output);
    gpib->write(output);
}


/**
  * @brief Enable or disable 4 wires measure.
  *
  * @param status Is a bool that eneables or disables 4 wires measure
  */
//void Keithley2410::fourWiresMeasure(bool status)
//{
//    QString output;
//    if( status )
//        output = ":SYST:RSEN ON";
//    else
//        output = ":SYST:RSEN OFF";

//    writeToGPIB( output);
//}

/**
 * @brief Keithley2410::selectRearTerminals sets the input/ouput to the rear panel
 * @param state: boolean parameter to enable (= true) or disable (= false) the rear panel
 * @return none
 */
void Keithley2410::selectRearTerminals(bool state)
{
    QString output = ":ROUT:TERM ";

    if(state)
    {
        output.append("REAR");
    }
    else
    {
        output.append("FRON");
    }

    qDebug()<<output.toLocal8Bit().data();

    if(gpib->isNoError())
        gpib->write(output.toLocal8Bit().data());
}

/**
  * @brief Measure range selection.
  *
  * @param sourceModeIndex An int that contains the source mode index from the keithley
  * ui's combobox( voltage or current ).
  * @param sourceRangeIndex And int that contains the source range index from the keithley ui's
  * combobox.
  */
void Keithley2410::measureRange( int sourceModeIndex, double sourceRange )
{
    if( voltageMeasureType( sourceModeIndex ) ) setCurrentMeasureRange(sourceRange);
    else if ( currentMeasureType( sourceModeIndex ) ) setVoltageMeasureRange(sourceRange);
}


/**
  * @brief Set Voltage Measure Range.
  *
  * @param sourceRangeIndex And int that contains the voltage measure range
  */
void Keithley2410::setVoltageMeasureRange(double sourceRange )
{
    QString output = "";

    if ( sourceRange == AUTO_MEASURE_RANGE_FLAG )
    {
        output = scpicf->setVoltageMeasureRangeInAuto(true);

        if(gpib->isNoError())
            gpib->write(output.toLocal8Bit().data());
    }
        //Scpi::setVoltageMeasureRangeInAuto( true );
    else
    {
        output = scpicf->setVoltageMeasureRange(sourceRange);

        if(gpib->isNoError())
            gpib->write(output.toLocal8Bit().data());
    }//setVoltageMeasureRange( sourceRange );
}


/**
  * @brief Set Current Measure Range.
  *
  * @param sourceRangeIndex And int that contains the current measure range
  */
void Keithley2410::setCurrentMeasureRange(double sourceRange)
{
    QString output = "";

    if ( sourceRange == AUTO_MEASURE_RANGE_FLAG )
    {
        output = scpicf->setCurrentMeasureRangeInAuto(true);//Scpi::setCurrentMeasureRangeInAuto( true );
        qDebug()<<output.toLocal8Bit().data();
        if(gpib->isNoError())
            gpib->write(output.toLocal8Bit().data());
    }
    else
    {
        output = scpicf->setCurrentMeasureRange(sourceRange);//Scpi::setCurrentMeasureRange( sourceRange );
        qDebug()<<output.toLocal8Bit().data();
        if(gpib->isNoError())
            gpib->write(output.toLocal8Bit().data());
    }
}


/**
  * @brief Set measure compliance.
  *
  * @param sourceModeIndex An int that contains the source mode index from the keithley
  * ui's combobox( voltage or current ).
  * @param measureCompliance A double that contains the complaince value desired.
  */

void Keithley2410::measureCompliance(int sourceModeIndex, double measureCompliance)
{
    if ( voltageMeasureType( sourceModeIndex ) ) setCurrentMeasureCompliance( measureCompliance );
    else if ( currentMeasureType( sourceModeIndex ) ) setVoltageMeasureCompliance( measureCompliance );
}


/**
  * @brief Set the current measure compliance.
  *
  * @param measureCompliance A double that contains the complaince value desired.
  */
void Keithley2410::setCurrentMeasureCompliance(double measureCompliance)
{
    //Scpi::setCurrentCompliance( measureCompliance );
    QString output = scpicf->setCurrentCompliance(measureCompliance);
    qDebug()<<output.toLocal8Bit().data();
    if(gpib->isNoError())
        gpib->write(output.toLocal8Bit().data());
}


/**
  * @brief Set the voltage measure compliance.
  *
  * @param measureCompliance A double that contains the complaince value desired.
  */

void Keithley2410::setVoltageMeasureCompliance(double measureCompliance)
{
    //Scpi::setVoltageCompliance( measureCompliance );
    QString output = scpicf->setVoltageCompliance(measureCompliance);

    if(gpib->isNoError())
        gpib->write(output.toLocal8Bit().data());
}


/**
  * @brief set delay time (settling time)
  *
  * @param measureDelay Is a double that holds settling measure time (delay) between 0 and 999.99s.
  */
void Keithley2410::measureDelay( double measureDelay )
{
    QString output = QString( ":SOUR:DEL %1" ).arg( measureDelay );
    qDebug() << output.toLocal8Bit().data();
    //writeToGPIB(output);
    gpib->write(output);
}


/**
  * @brief Enable or disable beeper (sound)
  *
  * @param status A bool that defines wether or not enable or disable the beeper.
  */
void Keithley2410::beeper( bool status )
{
    QString output;
    if( status )
        output = ":SYST:BEEP:STAT ON";
    else
        output = ":SYST:BEEP:STAT OFF";

    //writeToGPIB(output);
    gpib->write(output);
}


/**
  * @brief Executes and set ups a beep tone.
  *
  * @param frequency An int that contains the beep frequency (65 to 2e6 Hz).
  * @param time A double that holds the beep duration (0 to 7.9 seconds).
  */
void Keithley2410::beeperTone( double frequency, double time )
{
    QString output = QString( ":SYST:BEEP %1,%2" ).arg( frequency ).arg( time / 1000 );
    qDebug() << output.toLocal8Bit().data();
    //writeToGPIB(output);
    gpib->write(output);
    //QTest::qSleep(time);
}


/**
  * @brief Sets source level.
  *
  * @param sourceModeIndex An int that contains the source mode index from the keithley
  * ui's combobox( voltage or current ).
  * @param sourceLevel A double that holds desired source level.
  */
void Keithley2410::sourceLevel(int sourceModeIndex, double sourceLevel)
{
    if ( voltageMeasureType( sourceModeIndex ) ) setVoltageSourceLevel(sourceLevel);
    else if ( currentMeasureType( sourceModeIndex ) ) setCurrentSourceLevel(sourceLevel);
}


/**
  * @brief Sets voltage source level.
  *
  * @param sourceLevel A double that holds desired source level.
  */
void Keithley2410::setVoltageSourceLevel(double sourceLevel)
{
    QString output = scpicf->setVoltageSourceLevel(sourceLevel);
    qDebug() << output.toLocal8Bit().data();
    //writeToGPIB(output);
    gpib->write(output);
    //QTest::qSleep(200);//time

}


/**
  * @brief Sets current source level.
  *
  * @param sourceLevel A double that holds desired source level.
  */
void Keithley2410::setCurrentSourceLevel(double sourceLevel)
{
    QString output = scpicf->setCurrentSourceLevel(sourceLevel);

    if(gpib->isNoError())
        gpib->write(output.toLocal8Bit().data());
    //Scpi::setCurrentSourceLevel(sourceLevel);
}


/**
  * @brief Reset timestamp to zero.
  */
void Keithley2410::resetTimestamp()
{
    QString output = QString( "SYST:TIME:RES" );
    qDebug() << output.toLocal8Bit().data();
    //writeToGPIB(output);
    gpib->write(output);
}


/**
  * @brief Enable the desired measure functions( V, C , R).
  *
  * @param sourceModeIndex An int that contains the source mode index from the keithley
  * ui's combobox( voltage or current ).
  * @param enableSource A bool indicates whether or not to enable source measurement.
  * @param enableMeasure A bool indicates whether or not to enable measure measurement.
  * @param enableResistance A bool indicates wether or not to enable resistance measurement.
  *
  * @todo Add resistence capabilities to the rest of the program.
  * @todo Instead of using a dirty if-else method to choose, create a list with the enabled params.
  */
void Keithley2410::enableMeasurementFunctions(int  sourceModeIndex,
                                              bool enableSource,
                                              bool enableMeasure,
                                              bool enableResitence)
{
    QString output = "";

    if( voltageMeasureType( sourceModeIndex ) )
    {

        if( enableSource & enableMeasure & enableResitence ){
            //enableMeasureFunctionsSCPI("\"VOLT\",\"CURR\",\"RES\"");
        output = scpicf->enableMeasureFunctionsSCPI("\"VOLT\",\"CURR\",\"RES\"");

        if(gpib->isNoError())
            gpib->write(output.toLocal8Bit().data());
        }
        else if ( enableSource & enableMeasure ){
            //enableMeasureFunctionsSCPI("\"VOLT\",\"CURR\"");
            output = scpicf->enableMeasureFunctionsSCPI("\"VOLT\",\"CURR\"");

            if(gpib->isNoError())
                gpib->write(output.toLocal8Bit().data());
        }
            }
        else if ( enableSource ){
            //enableMeasureFunctionsSCPI("\"VOLT\"");
            output = scpicf->enableMeasureFunctionsSCPI("\"VOLT\"");

            if(gpib->isNoError())
                gpib->write(output.toLocal8Bit().data());
            }
        else if ( enableMeasure ){
            //enableMeasureFunctionsSCPI("\"CURR\"");
            output = scpicf->enableMeasureFunctionsSCPI("\"CURR\"");

            if(gpib->isNoError())
                gpib->write(output.toLocal8Bit().data());
            }
        else if ( enableResitence ){
            //enableMeasureFunctionsSCPI("\"RES\"");
            output = scpicf->enableMeasureFunctionsSCPI("\"RES\"");

            if(gpib->isNoError())
                gpib->write(output.toLocal8Bit().data());
            }
        else if ( enableSource & enableResitence ){
            //enableMeasureFunctionsSCPI("\"VOLT\",\"RES\"");
            output = scpicf->enableMeasureFunctionsSCPI("\"VOLT\",\"RES\"");

            if(gpib->isNoError())
                gpib->write(output.toLocal8Bit().data());
            }
        else if (enableMeasure & enableResitence){
            //enableMeasureFunctionsSCPI("\"CURR\",\"RES\"");
            output = scpicf->enableMeasureFunctionsSCPI("\"CURR\",\"RES\"");

            if(gpib->isNoError())
                gpib->write(output.toLocal8Bit().data());
            }
    else if ( currentMeasureType( sourceModeIndex ) ){
        if( enableSource & enableMeasure & enableResitence ){
            //enableMeasureFunctionsSCPI("\"VOLT\",\"CURR\",\"RES\"");
            output = scpicf->enableMeasureFunctionsSCPI("\"VOLT\",\"CURR\",\"RES\"");

            if(gpib->isNoError())
                gpib->write(output.toLocal8Bit().data());
        }
        else if ( enableSource & enableMeasure ){
            //enableMeasureFunctionsSCPI("\"VOLT\",\"CURR\"");
            output = scpicf->enableMeasureFunctionsSCPI("\"VOLT\",\"CURR\"");

            if(gpib->isNoError())
                gpib->write(output.toLocal8Bit().data());
        }
        else if ( enableSource ){
            //enableMeasureFunctionsSCPI("\"CURR\"");
            output = scpicf->enableMeasureFunctionsSCPI("\"CURR\"");

            if(gpib->isNoError())
                gpib->write(output.toLocal8Bit().data());
        }
        else if ( enableMeasure ){
            //enableMeasureFunctionsSCPI("\"VOLT\"");
            output = scpicf->enableMeasureFunctionsSCPI("\"VOLT\"");

            if(gpib->isNoError())
                gpib->write(output.toLocal8Bit().data());
        }
        else if ( enableResitence ){
            //enableMeasureFunctionsSCPI("\"RES\"");
            output = scpicf->enableMeasureFunctionsSCPI("\"RES\"");

            if(gpib->isNoError())
                gpib->write(output.toLocal8Bit().data());
        }
        else if ( enableSource & enableResitence ){
            //enableMeasureFunctionsSCPI("\"CURR\",\"RES\"");
            output = scpicf->enableMeasureFunctionsSCPI("\"CURR\",\"RES\"");

            if(gpib->isNoError())
                gpib->write(output.toLocal8Bit().data());
        }
        else if (enableMeasure & enableResitence){
            //enableMeasureFunctionsSCPI("\"VOLT\",\"RES\"");
            output = scpicf->enableMeasureFunctionsSCPI("\"VOLT\",\"RES\"");

            if(gpib->isNoError())
                gpib->write(output.toLocal8Bit().data());
        }
    }
}


/**
  * @brief Enable or disable the pulse mode for keithley 2430.
  *
  * @param enablePulseMode Is a bool that eneables or disables the pulse mode.
  */
void Keithley2410::enablePulseMode( bool enablePulseMode )
{
    QString output;
    if( enablePulseMode )
        output = ":SOUR:FUNC:SHAP PULS";
    else
        output = ":SOUR:FUNC:SHAP DC";

    qDebug() << output.toLocal8Bit().data();
    //writeToGPIB(output);
    gpib->write(output);
}


/**
  * @brief Sets sweep starting point
  *
  * @param sourceModeIndex An int that contains the source mode index from the keithley
  * ui's combobox( voltage or current ).
  * @param sweepStart A double holding the sweep starting point value.
  */
void Keithley2410::setSweepStart( const int sourceModeIndex, const double sweepStart)
{
    QString output = "";
    switch( sourceModeIndex ){
    case VOLTAGE_PULSED_SWEEP:
        //setVoltageSweepStart( sweepStart );
        output = scpicf->setVoltageSweepStart(sweepStart);

        if(gpib->isNoError()){
            gpib->write(output.toLocal8Bit().data());}
        break;
    case CURRENT_PULSED_SWEEP:
        //setCurrentSweepStart( sweepStart );
        output = scpicf->setCurrentSweepStart(sweepStart);

        if(gpib->isNoError()){
            gpib->write(output.toLocal8Bit().data());}
        break;
    default:
        //setVoltageSweepStart( sweepStart );
        output = scpicf->setVoltageSweepStart(sweepStart);

        if(gpib->isNoError()){
            gpib->write(output.toLocal8Bit().data());}
        break;
    }
}


/**
  * @brief Sets sweep lasts point
  *
  * @param sourceModeIndex An int that contains the source mode index from the keithley
  * ui's combobox( voltage or current ).
  * @param sweepStop A double holding the sweep last point.
  */
void Keithley2410::setSweepStop(const int sourceModeIndex, const double sweepStop)
{
    QString output = "";
    switch( sourceModeIndex ){
    case VOLTAGE_PULSED_SWEEP:
        output = scpicf->setVoltageSweepStop(sweepStop);

        if(gpib->isNoError())
            gpib->write(output.toLocal8Bit().data());
        //setVoltageSweepStop( sweepStop );
        break;
    case CURRENT_PULSED_SWEEP:
        output = scpicf->setCurrentSweepStop(sweepStop);

        if(gpib->isNoError())
            gpib->write(output.toLocal8Bit().data());
        //setCurrentSweepStop( sweepStop );
        break;
    default:
        output = scpicf->setVoltageSweepStop(sweepStop);

        if(gpib->isNoError())
            gpib->write(output.toLocal8Bit().data());
        //setVoltageSweepStop( sweepStop );
        break;
    }
}


/**
  * @brief Sets sweep step value
  *
  * @param sourceModeIndex An int that contains the source mode index from the keithley
  * ui's combobox( voltage or current ).
  * @param sweepStep A double holding the sweep step value.
  */
void Keithley2410::setSweepStep(const int sourceModeIndex, const double sweepStep)
{
    QString output = "";
    switch( sourceModeIndex ){
    case VOLTAGE_PULSED_SWEEP:

        output = scpicf->setVoltageSweepStep(sweepStep);

        if(gpib->isNoError())
            gpib->write(output.toLocal8Bit().data());
        //setVoltageSweepStep( sweepStep );
        break;
    case CURRENT_PULSED_SWEEP:
        output = scpicf->setCurrentSweepStep(sweepStep);

        if(gpib->isNoError())
            gpib->write(output.toLocal8Bit().data());
        //setCurrentSweepStep( sweepStep );
        break;
    default:
        output = scpicf->setVoltageSweepStep(sweepStep);

        if(gpib->isNoError())
            gpib->write(output.toLocal8Bit().data());
        //setVoltageSweepStep( sweepStep );
        break;
    }
}


/**
  * @brief Sets sweep mode
  *
  * @param sourceModeIndex An int that contains the source mode index from the keithley
  * ui's combobox( voltage or current ).
  */
void Keithley2410::setSweepMode( const int sourceModeIndex )
{
    QString output = "";

    switch( sourceModeIndex ){
    case VOLTAGE_PULSED_SWEEP:
        output = scpicf->setVoltageSweepMode();

        if(gpib->isNoError())
            gpib->write(output.toLocal8Bit().data());
        //setVoltageSweepMode();
        break;
    case CURRENT_PULSED_SWEEP:
        output = scpicf->setCurrentSweepMode();

        if(gpib->isNoError())
            gpib->write(output.toLocal8Bit().data());
        //setCurrentSweepMode();
        break;
    default:
        output = scpicf->setVoltageSweepMode();

        if(gpib->isNoError())
            gpib->write(output.toLocal8Bit().data());
        //setVoltageSweepMode();
        break;
    }
}


/**
  * @brief Method to know if a of measure is voltage type.
  *
  * @param sourceModeIndex An int that contains the source mode index from the keithley
  * ui's combobox( voltage or current ).
  *
  * @return A bool that indicates wether the measure is voltage type or not.
  */
bool Keithley2410::voltageMeasureType(int sourceModeIndex)
{
    bool status;
    switch( sourceModeIndex ){
    case VOLTAGE_SWEEP:
        status = true;
        break;
    case VOLTAGE_STEP:
        status = true;
        break;
    case VOLTAGE_MEASURE:
        status = true;
        break;
    case VOLTAGE_PULSED_SWEEP:
        status = true;
        break;
    case VOLTAGE_PULSED_NO_MEAS:
        status = true;
        break;
    case CURRENT_SWEEP:
        status = false;
        break;
    case CURRENT_STEP:
        status = false;
        break;
    case CURRENT_MEASURE:
        status = false;
        break;
    case CURRENT_PULSED_SWEEP:
        status = false;
        break;
    case CURRENT_PULSED_NO_MEAS:
        status = false;
        break;
    }
    return status;
}


/**
  * @brief Method to know if a of measure is current type.
  *
  * @param sourceModeIndex An int that contains the source mode index from the keithley
  * ui's combobox( voltage or current ).
  *
  * @return A bool that indicates wether the measure is current type or not.
  */
bool Keithley2410::currentMeasureType(int sourceModeIndex)
{
    bool status;
    switch( sourceModeIndex ){
    case VOLTAGE_SWEEP:
        status = false;
        break;
    case VOLTAGE_STEP:
        status = false;
        break;
    case VOLTAGE_MEASURE:
        status = false;
        break;
    case VOLTAGE_PULSED_SWEEP:
        status = false;
        break;
    case VOLTAGE_PULSED_NO_MEAS:
        status = false;
        break;
    case CURRENT_SWEEP:
        status = true;
        break;
    case CURRENT_STEP:
        status = true;
        break;
    case CURRENT_MEASURE:
        status = true;
        break;
    case CURRENT_PULSED_SWEEP:
        status = true;
        break;
    case CURRENT_PULSED_NO_MEAS:
        status = true;
        break;
    }
    return status;
}

double Keithley2410::readVoltage(){

    char res[] = {0,0,0,0,0,0};
    char res1[] = {0,0,0,0};

    setInVoltageMeasureMode();
    setFormatVoltageReadingOnly();
    setSinglePrecisionDataFormat();

    gpib->sendReadQueryAndGetResultAsCharArray(res, 6);
    //Scpi::readQueryAsCharArray(res, 6);

    res1[3] = res[2];
    res1[2] = res[3];
    res1[1] = res[4];
    res1[0] = res[5];

    double result = NumericalDataFormatConverter::singlePrecisionDataFormatToDouble(res1);

    gpib->clearDevice();

    return result;
    }

double Keithley2410::readCurrent(){

    char res[] = {0,0,0,0,0,0};
    char res1[] = {0,0,0,0};
    std::cout<<"configurando medida"<<std::endl;
    setInCurrentMeasureMode();
    setFormatCurrentReadingOnly();
    setSinglePrecisionDataFormat();
    std::cout<<"iniciando comunicacion"<<std::endl;
    gpib->sendReadQueryAndGetResultAsCharArray(res, 6);
    //Scpi::readQueryAsCharArray(res, 6);

    res1[3] = res[2];
    res1[2] = res[3];
    res1[1] = res[4];
    res1[0] = res[5];

    double result = NumericalDataFormatConverter::singlePrecisionDataFormatToDouble(res1);

    gpib->clearDevice();
    //Gpib::clear();

    return result;
}

double Keithley2410::collectTimestamps(){

    char res[] = {0,0,0,0,0,0};
    char res1[] = {0,0,0,0};

//    writeToGPIB( QString(":FORM:ELEM TIME"));
//    writeToGPIB(QString(":TRACe:TSTamp:FORMat ABS"));//DELT
    gpib->write( QString(":FORM:ELEM TIME"));
    gpib->write(QString(":TRACe:TSTamp:FORMat ABS"));//DELT
    setSinglePrecisionDataFormat();
    QString output = QString( ":SYST:TIME?" );
    qDebug() << output.toLocal8Bit().data();

    if(gpib->isNoError())
        gpib->write(output.toLocal8Bit().data());
    gpib->sendReadQueryAndGetResultAsCharArray(res, 6);
//    if( Gpib::isNoError() )
//        Gpib::write( output.toLocal8Bit().data() );
//     Gpib::read( res, 6 );

    res1[3] = res[2];
    res1[2] = res[3];
    res1[1] = res[4];
    res1[0] = res[5];

    double result = NumericalDataFormatConverter::singlePrecisionDataFormatToDouble(res1);

    gpib->clearDevice();
    //Gpib::clear();

    return result;
}

double Keithley2410::readMeanVoltage(int mean){

    double acumValue = 0;

    int i=0;
    bool fi = false;

    while (!fi){

        acumValue = acumValue + readVoltage();
        i++;
        fi = (i>=mean);
    }

    qDebug() << (acumValue/(double)mean);


    return (acumValue/(double)mean);

}

double Keithley2410::readingRequest(/*int parameter*/)
{

    QString output = (":MEAS");
    //writeToGPIB(output);
    gpib->write(output);
}

void Keithley2410::setSinglePrecisionDataFormat()
{
    QString output =  ":FORM:DATA SRE";

    //writeToGPIB(output);
    gpib->write(output);
}

void Keithley2410::setNplc(QString nplc)
{
    /* ...VOLT:NPLC is used as instruction for any kind of measure.
    (Keithley Manual) Note that this is a global command. Thus, if you set the speed
    for voltage measurements to 10 PLC, then current and resistance will also set to
    10 PLC.*/
    QString output = QString(":SENS:VOLT:NPLC ");// + nplc;
    output.append(nplc);
    qDebug() << output.toLocal8Bit().data();

    if( gpib->isNoError() )
        gpib->write(output.toLocal8Bit().data());
}

void Keithley2410::enableFilter(bool status)
{
    QString output;
    if( status )
        output = ":SENS:AVER:STAT ON";
    else
        output = ":SENS:AVER:STAT OFF";

    qDebug() << output.toLocal8Bit().data();

    if( gpib->isNoError() )
        gpib->write( output.toLocal8Bit().data() );
}

void Keithley2410::setFilterType(int filterTypeIndex)
{
    QString output;
    switch ( filterTypeIndex ) {
    case NORMAL_FILTER:
        output = QString(":SENS:AVER:TCON NORM");
        break;
    case REPEAT_FILTER:
        output = QString(":SENS:AVER:TCON REP");
        break;
    case MOVING_FILTER:
        output = QString(":SENS:AVER:TCON MOV");
        break;
    case EXPONENTIAL_FILTER:
        output = QString(":SENS:AVER:TCON EXO");
        break;
    default:
        output = QString(":SENS:AVER:TCON NORM");
        break;
    }
    qDebug() << output.toLocal8Bit().data();

    if( gpib->isNoError() )
        gpib->write( output.toLocal8Bit().data() );
}

void Keithley2410::setFilterCount(int filterCount)
{
    QString output;
    output = QString(":SENS:AVER:COUN %1").arg( filterCount ) ;
    qDebug() << output.toLocal8Bit().data();
    if( gpib->isNoError() )
        gpib->write( output.toLocal8Bit().data() );
}

void Keithley2410::reset()
{
    QString output = "*RST";
    qDebug() << output.toLocal8Bit().data();

    if(gpib->isNoError()){
        gpib->write( output.toLocal8Bit().data() );
    }
}

void Keithley2410::enableOutput(bool status)
{
    QString output;
    if( status )
        output = ":OUTP:STAT ON";
    else
        output = ":OUTP:STAT OFF";

    qDebug() << output.toLocal8Bit().data();

    if( gpib->isNoError() )
        gpib->write( output.toLocal8Bit().data() );
}

void Keithley2410::setDelay(double _delay)
{
    QString output = QString("SOUR:DEL %1").arg(_delay);

    qDebug() << output.toLocal8Bit().data();

    if( gpib->isNoError() )
        gpib->write(output.toLocal8Bit().data());

}

int Keithley2410::operationCompleteQuery()
{
    QString output = QString("*OPC?");
    char measure[100 + 50];
    QString result = "";


    qDebug() << output.toLocal8Bit().data();

    /*if( gpib->isNoError() ) */gpib->write(output.toLocal8Bit().data());
    QThread::msleep(1000);
    /*if( gpib->isNoError() ) */gpib->read( measure,100);


    result = QString(QVariant(measure).toString());
    //gpib->sendReadQueryAndGetResultAsString(100, result);

    return result.toInt();
}

void Keithley2410::waitUntilComplete()
{
    QString output = QString("*WAI");

    if( gpib->isNoError() )
        gpib->write(output.toLocal8Bit().data());

}

void Keithley2410::operationComplete()
{
    QString output = QString("*OPC");

    if( gpib->isNoError() )
        gpib->write(output.toLocal8Bit().data());
}

void Keithley2410::abort()
{
    QString output = QString(":ABORT");

    if( gpib->isNoError() )
        gpib->write(output.toLocal8Bit().data());
}

//int main(int argc, char *argv[])
//{
//    QApplication app(argc, argv);

//    Keithley2410* k = new Keithley2410;

//    k->getGPIBPort()->setAddress(24);
//    k->getGPIBPort()->openConnection();

//    k->reset();
//    k->setFixedVoltageSourceMode();
//    k->setCurrentMeasureCompliance(0.01);
//    k->setCurrentMeasureRange(0.01);
//    k->setVoltageSourceLevel(10);

//    k->enableFilter(false);
////    k->setFilterType(1);
////    k->setFilterCount(100);

//    k->enableOutput(true);
//    k->setInCurrentMeasureMode();
//    k->setFormatCurrentReadingOnly();
//    k->setSinglePrecisionDataFormat();

//    std::cout<<"empezando medida..."<<std::endl;
//    double voltage = k->readCurrent();
//    std::cout<<voltage<<std::endl;

//    k->enableOutput(false);

////    k->setVoltageSourceLevel(10);
////    k->setFilterType(1);
////    k->setFilterCount(10);
////    k->enableOutput(true);
////    k->sendINIT();
////    k->operationComplete();
////    std::cout<<"hola"<<std::endl;
////    std::cout<<k->sendFetchQueryAndReadResult().toStdString()<<std::endl;
////    while (!(k->operationCompleteQuery()==1)){}


////    while (!(k->operationCompleteQuery()==1)){}
////    k->operationComplete();
////    QThread::msleep(1000);
////    k->setFilterType(1);
////    k->enableOutput(true);
////    k->readVoltage();
////    while (!(k->operationCompleteQuery()==1)){}


////    std::cout<<"OPC = "<<k->operationCompleteQuery()<<std::endl;
////    k->setFilterCount(10);
////        std::cout<<"OPC = "<<k->operationCompleteQuery()<<std::endl;
////    k->setVoltageSourceRangeInAuto(1);
////        std::cout<<"OPC = "<<k->operationCompleteQuery()<<std::endl;


////    k->setVoltageSourceLevel(10);
////    k->enableOutput(true);

////   // std::cout<<"OPC = 0"<<k->operationCompleteQuery()<<std::endl;

////    //k->operationCompleteQuery();

////    //std::cout<<"OPC = "<<k->operationCompleteQuery()<<std::endl;

////    k->readCurrent();

////    std::cout<<"OPC = "<<k->operationCompleteQuery()<<std::endl;

////    QThread::sleep(10);

////    std::cout<<"OPC = "<<k->operationCompleteQuery()<<std::endl;


//////    double voltage = k->readVoltage();
//////    std::cout<<"Voltage (V) = "<<voltage<<std::endl;
//////    QThread::sleep(2);
//////    double current = k->readCurrent();
//////    std::cout<<"Current (A) = "<<current<<std::endl;
//////    QThread::sleep(2);

////    k->enableOutput(false);



//    return app.exec();
//}
