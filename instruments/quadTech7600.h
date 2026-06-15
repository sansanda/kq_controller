#ifndef QUADTECH7600_H
#define QUADTECH7600_H

/********************************************************************************************************************************/
/********************************************************************************************************************************/
/*******************************************QUADTECH 7600 DEFINES ***************************************************************/
/********************************************************************************************************************************/
/********************************************************************************************************************************/
/********************************************************************************************************************************/

#define CONFIGURE "CONF"

#define FREQUENCY "CONF:FREQ %1"

#define PRIMARY_PARAMETER "CONF:PPAR "
    #define SERIE_CAPACITOR "CS"
    #define PARALLEL_CAPACITOR "CP"

#define SECONDARY_PARAMETER "CONF:SPAR "
    #define NO_SEC_PARAMETER "N"
    #define PARALLEL_RESISTANCE "RP"
    #define SERIE_RESISTANCE "RS"

#define AC_TYPE "CONF:ACTY "
    #define VOLTAGE "V"
#define AC_VALUE "CONF:ACV %1"

#define RANGE "CONF:RANG "
    #define AUTO "AUTO"

#define MEASUREMENT_ACCURACY "CONF:MAC "
    #define MA_SLOW "SLO"
    #define MA_MEDIUM "MED"
    #define MA_FAST "FAS"

#define MEASUREMENT_DELAY "CONF:TDEL %1"
#define AVERAGE_MEASURES "CONF:AVER %1"

#define MEASURE "MEAS"


/**
  * Indexes for parameters in combo box
  */

#define INDEX_PPAR_CS 0
#define INDEX_PPAR_CP 1

#define INDEX_SPAR_NONE 0
#define INDEX_SPAR_RS   1
#define INDEX_SPAR_RP   2

#define INDEX_MAC_FAST 0
#define INDEX_MAC_MEDIUM 1
#define INDEX_MAC_SLOW 2

#define INDEX_BIAS_OFF 0
#define INDEX_BIAS_INT 1
#define INDEX_BIAS_EXT 2


/********************************************************************************************************************************/
/********************************************************************************************************************************/
/*******************************************QUADTECH 7600 DEFINES END***********************************************************/
/********************************************************************************************************************************/
/********************************************************************************************************************************/
/********************************************************************************************************************************/

#include "./instruments/GPIBInstrument.h"
#include "./gpib/parallelCommunications/gpib/gpibPort.h"
#include "./gpib/SCPICommandFactory.h"

#include <QDebug>
#include <QThread>

class Quadtech7600: public GPIBInstrument
{
public:
    Quadtech7600(QString* _name,
                 QString* _idn,
                 QString* _reference,
                 QString* _manufacturer,
                 int _gpibAddress):GPIBInstrument(_name, _idn, _reference, _manufacturer, _gpibAddress){}
    Quadtech7600():GPIBInstrument(){}
    ~Quadtech7600(){}

    int checkPresence();

    QString getIDN();

    void setPrimaryParameter(int _pPar);
    void setSecondaryParameter(int _sPar);

    void setFrequency(double _freq);
    void setRange();
    void setMeasurementDelay(int _md);

    void setACSignal();
    void setACValue(double _acv);
    void setDCVoltageBias(int _index);

    void setMeasurementAccuracy(int _ma);
    void setMeasuresToAverage(int _am);

    double getPrimaryParameter();
    double getSecondaryParameter();

    //QVariant getMeasure();
    void getMeasure();
    void stopMeasure();
    QVariant fetch();

    void setDisplayType();
    void setResultFormat();

    void reset();

    void configTrigger();
    void configTriggerAsInt();
    void configTriggerAsExt();

};

#endif // QUADTECH7600_H
