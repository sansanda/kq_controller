#ifndef MEASURERESULT_H
#define MEASURERESULT_H

#include <QTextStream>
#include <QObject>
#include <QTime>
#include "./models/measure/measureManager.h"
#include "./models/measureSetup.h"
#include "./debugTools/debug.h"

using namespace std;

class MeasureResult: public QObject
{
    Q_OBJECT

public:
    MeasureResult(QString* _name){init(_name);}
    MeasureResult(){init(new QString("measure result default name"));
                    ms = new MeasureSetup();}
    ~MeasureResult(){}

    void init(QString* _name){
        setName(_name);
        initializeMeasureStepsResult();
    }

    void initializeMeasureStepsResult();
    void createHeader(MeasureSetup* _ms);
    void createCompleteMeasure();
    void createCompleteMeasureWithoutSeparators();

    QString* getName(){return name;}
    void setName(QString* _name){name = _name;}

    QString* getFilePath(){return filePath;}
    void setFilePath(QString* _fp){filePath = _fp;}

    QString getMeasureHeader(){return measureHeader;}
    void setMeasureHeader(QString _mh){measureHeader= _mh;}

    QString getCompleteMeasure(){return completeMeasure;}

private:

    QString*    name;
    QString*    filePath;

    MeasureSetup* ms;

public:

    QString     measureHeader;
    QString     completeMeasure;
};

#endif // MEASURERESULT_H
