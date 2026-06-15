#ifndef KEITHLEYSOURCE_H
#define KEITHLEYSOURCE_H

#include "./models/keithley2410Setup.h"
#include "./debugTools/debug.h"

#include <QString>
#include <QList>

class KeithleySource{

public:

    KeithleySource();
    ~KeithleySource();

    void setStartVoltage(double _startVoltage)
    {
        startVoltage = _startVoltage;
        actualizeSweepVoltageStep();
    }
    double getStartVoltage(){return startVoltage;}

    void setStopVoltage(double _stopVoltage)
    {
        stopVoltage = _stopVoltage;
        actualizeSweepVoltageStep();
    }
    double getStopVoltage(){return stopVoltage;}

    void setNPoints(int _nPoints)
    {
        nPoints = _nPoints;
        actualizeSweepVoltageStep();
    }
    int getNPoints(){return nPoints;}

    void setCompliance(double _compliance){compliance = _compliance;}
    double getCompliance(){return compliance;}

    void setSweepDelay(double _sweepDelay){sweepDelay = _sweepDelay;}
    double  getSweepDelay(){return sweepDelay;}

    int getSweepType() const {return sweepType;}
    void setSweepType(int value){sweepType = value;}

    double getVoltageStep() const {return voltageStep;}
    //void setVoltageStep(double value) {voltageStep = value;}
    void actualizeSweepVoltageStep()
    {
        voltageStep = (stopVoltage-startVoltage)/(nPoints-1);
        //actualizeSweepVoltageList();
    }


    std::vector<double> getSweepVoltageList() const {return sweepVoltageList;}
    QList<double> getVoltageList() const {return voltageList;}

    void setSweepVoltageList(const std::vector<double> &value){sweepVoltageList = value;}
    void setVoltageList(const QList<double> &value){voltageList = value;}

    void actualizeSweepVoltageList();
    void setSweepVoltageList(const QString value);
    QString getSweepVoltageListAsString() const;
    QString getVoltageListAsString() const;

    void initializeSourceParameters();

    int setSetup(QDomElement _elem);
    QDomElement toQDomElement();
    QString toString();


private:

    double startVoltage;
    double stopVoltage;
    double voltageStep;

    int    nPoints;
    double compliance;

    double sweepDelay;
    int sweepType;

    std::vector<double> sweepVoltageList;
    QList<double> voltageList;

};

#endif // KEITHLEYSOURCE_H
