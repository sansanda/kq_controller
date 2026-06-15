#ifndef KEITHLEYSOURCE_H
#define KEITHLEYSOURCE_H

#include "./models/keithley2410Setup.h"
#include "./debugTools/debug.h"

#include <QString>

class KeithleySource{

public:

    KeithleySource();
    ~KeithleySource();

    void setStartVoltage(double _startVoltage){startVoltage = _startVoltage;}
    double getStartVoltage(){return startVoltage;}

    void setStopVoltage(double _stopVoltage){stopVoltage = _stopVoltage;}
    double getStopVoltage(){return stopVoltage;}

    void setNPoints(int _nPoints){nPoints = _nPoints;}
    int getNPoints(){return nPoints;}

    void setCompliance(double _compliance){compliance = _compliance;}
    double getCompliance(){return compliance;}

    void setSweepDelay(double _sweepDelay){sweepDelay = _sweepDelay;}
    double  getSweepDelay(){return sweepDelay;}

    void initializeSourceParameters();

    int setSetup(QDomElement _elem);
    QDomElement toQDomElement();
    QString toString();


private:

    double startVoltage;
    double stopVoltage;
    int    nPoints;
    double compliance;
    double sweepDelay;
};

#endif // KEITHLEYSOURCE_H
