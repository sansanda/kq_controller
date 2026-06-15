#ifndef KEITHLEY2410SETUP_H
#define KEITHLEY2410SETUP_H

#include "./models/instrumentSetup.h"
#include "./models/InstrumentsConfiguration/keithleyMeasure.h"
#include "./models/InstrumentsConfiguration/keithleySource.h"
#include "./debugTools/debug.h"
#include "./gpib/parallelCommunications/gpib/gpibPort.h"

class KeithleySource;
class KeithleyMeasure;
class GPIBPort;

class Keithley2410Setup: public InstrumentSetup{

        Q_OBJECT

public:

    Keithley2410Setup(QString* _name,
                      QString* _idn,
                      QString* _reference,
                      QString* _manufacturer,
                      QString* _obs,
                      KeithleyMeasure* _keithleyMeasure,
                      KeithleySource* _keithleySource);
    Keithley2410Setup();
    ~Keithley2410Setup();

    int getGPIBAddr(){return /*kaddr->getAddress();} //*/gpibAddr;}
    void setGPIBAddr(int _gpibAddr){/*kaddr->setAddress(_gpibAddr);} //*/gpibAddr = _gpibAddr;}

    bool getRearTerminalsSel(){return rearTerminals;}
    void setRearTerminalsSel(bool _rear){rearTerminals = _rear;}

    QString getKeithleyReference(){return keithleyReference;}
    void setKeithleyReference(QString _reference){keithleyReference = _reference;}

    KeithleyMeasure* getKeithleyMeasure(){return keithleyMeasure;}
    void setKeithleyMeasure(KeithleyMeasure* _keithleyMeasure){keithleyMeasure = _keithleyMeasure;}

    KeithleySource* getKeithleySource(){return keithleySource;}
    void setKeithleySource(KeithleySource* _keithleySource){keithleySource = _keithleySource;}


    void initializeParameters();

    QDomElement toQDomElement ();
    int setSetup(QDomElement);

    QString toString();

public:

    int              gpibAddr;
    bool             rearTerminals;
    GPIBPort*        kaddr;
    QString          keithleyReference;
    KeithleyMeasure* keithleyMeasure;
    KeithleySource*  keithleySource;

};

#endif // KEITHLEY2410SETUP_H
