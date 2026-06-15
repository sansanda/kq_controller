#ifndef MEASURESTEPSSETUP_H
#define MEASURESTEPSSETUP_H

#include "./models/Setup.h"
#include <sstream>
//#include <QtXml/QDomDocument>
//#include <QtXml/qdom.h>
//#include <QtXml/QDomElement>
//#include <QtXml/QDomNode>


class MeasureStepsSetup: public Setup{
    Q_OBJECT

public:
    MeasureStepsSetup(QString* _name);
    MeasureStepsSetup();
    ~MeasureStepsSetup(){}

    QDomElement toQDomElement();
    int setSetup(QDomElement);

    void initializeMeasureStepsParameters();
    void updateMeasureStepsParameters(MeasureStepsSetup* mss);

    void updateSetup(Setup* _s);

    long getWarmUpTime_InSecs() const;
    void setWarmUpTime_InSecs(long value);
    long getStepTime_InSecs() const;
    void setStepTime_InSecs(long value);
    long getNSteps() const;
    void setNSteps(long value);

public:

    long    warmUpTime_InSecs;
    long    stepTime_InSecs;
    long    nSteps;

};

#endif // MEASURESTEPSSETUP_H
