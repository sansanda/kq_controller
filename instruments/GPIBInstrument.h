#ifndef GPIBINSTRUMENT_H
#define GPIBINSTRUMENT_H

#include "./instruments/Instrument.h"
//#include "./gpib/scpi.h"
#include "./gpib/parallelCommunications/gpib/gpibPort.h"
#include "./gpib/SCPICommandFactory.h"

#include <QDebug>
#include <QVariant>

class GPIBInstrument: public Instrument/*, public Scpi*/{

public:

    GPIBInstrument(QString* _name,
                   QString* _idn,
                   QString* _reference,
                   QString* _manufacturer,
                   int      _gpibAddress):Instrument(_name,_idn,_reference,_manufacturer)
    {
        gpib = new GPIBPort(_gpibAddress);
        scpicf = new SCPICommandFactory();
    }
    GPIBInstrument():Instrument()
    {
        gpib = new GPIBPort(1);
        scpicf = new SCPICommandFactory();
    }
    ~GPIBInstrument(){}

    //void            writeToGPIB(QString _message){write(_message);}
    GPIBPort*       getGPIBPort() {return gpib;}


protected:

    GPIBPort*           gpib;
    SCPICommandFactory* scpicf;

};

#endif // GPIBINSTRUMENT_H
