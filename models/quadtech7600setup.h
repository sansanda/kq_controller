#ifndef QUADTECH7600SETUP_H
#define QUADTECH7600SETUP_H

#include "./models/instrumentSetup.h"
#include "./debugTools/debug.h"
#include "./gpib/parallelCommunications/gpib/gpibPort.h"

class Quadtech7600Setup: public InstrumentSetup{

    Q_OBJECT

public:

    Quadtech7600Setup(QString* _name,
                      QString* _idn,
                      QString* _reference,
                      QString* _manufacturer,
                      QString* _obs);
    Quadtech7600Setup();
    ~Quadtech7600Setup();

    void initializeParameters();

    QDomElement toQDomElement();
    int setSetup(QDomElement);

    QString toString();

//Setters and getters

    int getGPIBAddr(){return /*qaddr->getAddress();}//*/ gpibAddr;}
    void setGPIBAddr(int _gpibAddr){/*qaddr->setAddress(_gpibAddr);}//*/ gpibAddr = _gpibAddr;}

    QString getQuadtechReference(){return quadtechReference;}
    void setQuadtechReference(QString _reference){quadtechReference = _reference;}

    int getPrimaryParameter()
    {
        QString cs = QString("Cs");

        if(primaryParameter == cs){return 0;}
        else{return 1;}
    }
    QString getPrimaryParameterString(){return primaryParameter;}
    void setPrimaryParameter(int _primaryParameter)
    {
        switch(_primaryParameter){
            case 0:
                primaryParameter = QString("Cs");
                break;
            case 1:
                primaryParameter = QString("Cp");
                break;
        }
    }

    int getSecondaryParameter()
    {
        QString none = QString("None");
        QString rs = QString("Rs");

        if(secondaryParameter == none){return 0;}
        else if(secondaryParameter == rs){return 1;}
        else{return 2;}
    }
    QString getSecondaryParameterString(){return secondaryParameter;}
    void setSecondaryParameter(int _secondaryParameter)
    {
        switch(_secondaryParameter){
            case 0:
                secondaryParameter = QString("None");
                break;
            case 1:
                secondaryParameter = QString("Rs");
                break;
            case 2:
                secondaryParameter = QString("Rp");
                break;
        }
    }

    double getFrequency(){return frequency;}
    void setFrequency(double _frequency){frequency = _frequency;}

    int getRangeHold(){return rangeHold;}
    void setRangeHold(int _rangeHold){rangeHold = _rangeHold;}

    double getRangeLocked(){return rangeLocked;}
    void setRangeLocked(double _rangeLocked){rangeLocked = _rangeLocked;}

    int getDelayTime(){return delayTime;}
    void setDelayTime(int _delayTime){delayTime = _delayTime;}

    double getVoltageAmplitude(){return voltageAmplitude;}
    void setVoltageAmplitude(double _voltageAmplitude){voltageAmplitude = _voltageAmplitude;}

    int getDCVoltageBias(){return voltageBias;}
    void setDCVoltageBias(int _bias){voltageBias = _bias;}

    int getMeasureAccuracy()
    {
        QString fast = QString("Fast");
        QString med = QString("Medium");

        if(measureAccuracy == fast){return 0;}
        else if(measureAccuracy == med){return 1;}
        else{return 2;}
    }
    void setMeasureAccuracy(int _measureAccuracy)
    {
        switch(_measureAccuracy){
            case 0:
                measureAccuracy = QString("Fast");
                break;
            case 1:
                measureAccuracy = QString("Medium");
                break;
            case 2:
                measureAccuracy = QString("Slow");
                break;
        }
    }

    int getAverageMeasures(){return averageMeasures;}
    void setAverageMeasures(int _average){averageMeasures = _average;}

    int getStabilizationTime(){return stabilizationTime;}
    void setStabilizationTime(int _stab){stabilizationTime = _stab;}


public:
    int         gpibAddr;
    GPIBPort*   qaddr;
    QString     quadtechReference;
    QString     primaryParameter;
    QString     secondaryParameter;
    double      frequency;
    int         rangeHold;
    double      rangeLocked;
    int         delayTime;
    double      voltageAmplitude;
    int         voltageBias;
    QString     measureAccuracy;
    int         averageMeasures;
    int         stabilizationTime;


};

#endif // QUADTECH7600SETUP_H
