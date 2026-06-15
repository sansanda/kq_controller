#ifndef KEITHLEYMEASURE_H
#define KEITHLEYMEASURE_H

#define INDEX_INTEGRATION_001 0
#define INDEX_INTEGRATION_01  1
#define INDEX_INTEGRATION_1    2
#define INDEX_INTEGRATION_10   3

#include <QString>
#include "./instruments/keithley2410.h"
#include "./debugTools/debug.h"

class KeithleyMeasure
{
public:

    KeithleyMeasure();
    ~KeithleyMeasure();

    void setReadbackVoltage(bool _readbackVoltage){readbackVoltage =  _readbackVoltage;}
    bool getReadbackVoltage(){return readbackVoltage;}

    void setVoltageName(QString _voltageName){voltageName = _voltageName;}
    QString getVoltageName(){return voltageName;}

    void setMeasureCurrent(bool _measureCurrent){measureCurrent = _measureCurrent;}
    bool getMeasureCurrent(){return measureCurrent;}

    void setCurrentName(QString _currentName){currentName = _currentName;}
    QString getCurrentName(){return currentName;}

    void setMeasurementRange(int _measurementRange){
        switch(_measurementRange){
        case INDEX_MR_AUTO:
            measurementRange = AUTO_MEASURE_RANGE_FLAG;
            break;
        case INDEX_MR_1A:
            measurementRange = 1;
            break;
        case INDEX_MR_100MA:
            measurementRange = 0.1;
            break;
        case INDEX_MR_20MA:
            measurementRange = 0.02;
            break;
        case INDEX_MR_10MA:
            measurementRange = 0.01;
            break;
        case INDEX_MR_1MA:
            measurementRange = 0.001;
            break;
        case INDEX_MR_100UA:
            measurementRange = 0.0001;
            break;
        case INDEX_MR_10UA:
            measurementRange = 0.00001;
            break;
        case INDEX_MR_1UA:
            measurementRange = 0.000001;
            break;
        default:
            measurementRange = AUTO_MEASURE_RANGE_FLAG;
            break;
        }
        }
    int getMeasurementRangeIndex(){
        int index;

        if(measurementRange == AUTO_MEASURE_RANGE_FLAG){
            index = INDEX_MR_AUTO;
            return index;
        }else if(measurementRange == 1){
            index = INDEX_MR_1A;
            return index;
        }else if(measurementRange == 0.1){
            index = INDEX_MR_100MA;
            return index;
        }else if(measurementRange == 0.02){
            index = INDEX_MR_20MA;
            return index;
        }else if(measurementRange == 0.01){
            index = INDEX_MR_10MA;
            return index;
        }else if(measurementRange == 0.001){
            index = INDEX_MR_1MA;
            return index;
        }else if(measurementRange == 0.0001){
            index = INDEX_MR_100UA;
            return index;
        }else if(measurementRange == 0.00001){
            index = INDEX_MR_10UA;
            return index;
        }else if(measurementRange == 0.000001){
            index = INDEX_MR_1UA;
            return index;
        }else{
            index = INDEX_MR_AUTO;
            return index;
        }
        }
    double getMeasurementRange(){return measurementRange;}

    void setCollectTimestamps(bool _collectTimestamps){collectTimestamps = _collectTimestamps;}
    bool getCollectTimestamps(){return collectTimestamps;}

    void setIntegration(int _integration){
        switch(_integration){
        case INDEX_INTEGRATION_001:
            integration = 0.01;
            break;
        case INDEX_INTEGRATION_01:
            integration = 0.1;
            break;
        case INDEX_INTEGRATION_1:
            integration = 1;
            break;
        case INDEX_INTEGRATION_10:
            integration = 10;
            break;
        }
        }
    double getIntegrationValue(){return integration;}
    int getIntegration()
    {
        if(integration == 0.01){return INDEX_INTEGRATION_001;}
        else if(integration == 0.1){return INDEX_INTEGRATION_01;}
        else if(integration == 1){return INDEX_INTEGRATION_1;}
        else{return INDEX_INTEGRATION_10;}
    }

    void setFilterType(int _filterType)
    {
        switch (_filterType){
            case 0:
                filterType = QString("No Filter");
                break;
            case 1:
                filterType = QString("Repeat");
                break;
        }
    }
    int  getFilterType()
    {
        QString noF = QString("No Filter");

        if(filterType == noF){return 0;}
        else{return 1;}
     }

    void setFilterCount(int _filterCount){filterCount = _filterCount;}
    int  getFilterCount(){return filterCount;}

    int setSetup(QDomElement _elem);
    QDomElement toQDomElement();
    QString toString();


private:

    void initializeMeasureParameters();

    bool     readbackVoltage;
    QString  voltageName;
    bool     measureCurrent;
    QString  currentName;
    double   measurementRange;
    bool     collectTimestamps;
    double   integration;
    QString  filterType;
    int      filterCount;

};

#endif // KEITHLEYMEASURE_H
