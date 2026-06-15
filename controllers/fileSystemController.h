#ifndef FILESYSTEMCONTROLLER_H
#define FILESYSTEMCONTROLLER_H

#include "./controllers/Controller.h"
#include "./models/measureSetup.h"
#include "./models/measure/measureResult.h"
#include "./controllers/logicController.h"
#include <QFile>
#include <iostream>
#include <QApplication>

class FileSystemController: public Controller
{
    Q_OBJECT

public:
    FileSystemController(){}
    ~FileSystemController(){}

protected:

    QDialog*    logicController;

//Methods
public:

    void setLogicController(QDialog* _lc){
        logicController = _lc;
        linkSignalsToLogicController();
    }
    //virtual void start();

private:

    virtual void linkSignalsToLogicController();

//Signals and Slots

signals:

    //To logic controller
    void setupSavedOKSignal();
    void setupSavedKOSignal();
    void measureSavedOKSignal();
    void measureSavedKOSignal();
    void setupOpenedOKSignal(MeasureSetup*);
    void setupOpenedKOSignal();

private slots:

    //Logic controller slots
    void openSetup(QString* filePath);
    void saveSetup(QString* _filePath, MeasureSetup* _ms);
    void saveMeasure(MeasureResult* _mr);

    int saveSetupToXmlFile(QString* _filePath, MeasureSetup* _ms);
    MeasureSetup* getSetup(QString* _filePath);
    int saveMeasureToTXTFile(MeasureResult* m);

};

#endif // FILESYSTEMCONTROLLER_H
