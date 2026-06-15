#ifndef MEASUREMANAGER_H
#define MEASUREMANAGER_H

#include <QObject>
#include <QDebug>
#include <QThread>
#include <QDateTime>

#include "./models/setupFactory.h"
#include "models/measure/measureResult.h"
#include "./instruments/keithley2410.h"
#include "./instruments/quadTech7600.h"
#include "./maths/customDecimalPoint.h"
#include "./debugTools/debug.h"

class MeasureResult;

class MeasureManager: public QThread
{
    Q_OBJECT

public:
    MeasureManager(QString* _name, QString* _fp, MeasureSetup* _ms);
    MeasureManager();

    ~MeasureManager(){}

    void init(QString* _name, QString* _fp, MeasureSetup* _ms);

    QString* getName(){return name;}
    void setName(QString* _name){name = _name;}

    MeasureResult* getMeasureResult(){return measureResult;}
    void setMeasureResult(MeasureResult* _mr){measureResult = _mr;}

    MeasureSetup* getMeasureSetup(){return measureSetup;}
    void setMeasureSetup(MeasureSetup* _ms){measureSetup = _ms;}

    void run();

    int startMeasure();
    void stopMeasure();

    void setKeithley2410(Keithley2410 *value);
    void setQuadtech7600(Quadtech7600 *value);

    //void quit();
    void MMFinished();


signals:

    void measureDoneSignal();
    void measureFailsSignal();
    void measureCancelledSignal();

    void quitSignal();

private:

    void initInstruments();
    void configInstruments();
    void configK2410();
    void configQ7600();
    void goToInitialConditions();
    void goToFinalConditions();


private:

    QString*        name;

    MeasureResult*  measureResult;
    MeasureSetup*   measureSetup;

    Keithley2410*   keithley2410;
    Quadtech7600*   quadtech7600;

    bool            stopMeas;

    QTextStream*    result;

    QFile*          file;
};

#endif // MEASUREMANAGER_H
