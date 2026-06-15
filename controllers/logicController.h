#ifndef LOGICCONTROLLER_H
#define LOGICCONTROLLER_H

#include "./controllers/Controller.h"
#include "./models/measureSetup.h"
#include "./models/setupManager.h"
#include "./models/measure/measureManager.h"
#include "./controllers/fileSystemController.h"
#include "./controllers/instrumentsController.h"
#include "./views/measureProgressView.h"
#include <QApplication>
#include <QtXml>
#include <iostream>

//class SetupManager;

class LogicController: public Controller{
    Q_OBJECT

public:
    LogicController(){
        setSetupManager(new SetupManager());
        setMeasureManager(new MeasureManager());
    }
    ~LogicController(){}

protected:
    QDialog*                viewController;
    QDialog*                fileSystemController;
    QDialog*                instrumentsController;
    SetupManager*           setupManager;
    MeasureManager*         measureManager;

//Methods
public:
    void setViewController(QDialog* _vc){
        viewController = _vc;
        linkSignalsToViewController();
    }

    void setFileSystemController(QDialog* _fsc){
        fileSystemController = _fsc;
        linkSignalsToFileSystemController();
    }

    void setInstrumentsController(QDialog *_ic){
        instrumentsController = _ic;
        measureManager->setKeithley2410(((InstrumentsController*)instrumentsController)->getKeithley2410());
        measureManager->setQuadtech7600(((InstrumentsController*)instrumentsController)->getQuadtech7600());
        linkSignalsToInstrumentsController();
    }

    //virtual void start();

private:

    void setSetupManager(SetupManager*   _setupManager){setupManager = _setupManager;}


    void setMeasureManager(MeasureManager* _measureManager)
    {
        measureManager = _measureManager;
        linkSignalsToMeasureManager();
    }

    virtual void linkSignalsToViewController();
    virtual void linkSignalsToFileSystemController();
    virtual void linkSignalsToInstrumentsController();
    virtual void linkSignalsToMeasureManager();

signals:

    //Signals to the view controller
    void defaultSetupLoadedSignal();
    void setupOpenedOKSignal();
    void setupOpenedKOSignal();
    void setupUpdatedOKSignal();
    void setupUpdatedKOSignal();
    void actualSetupIsNewSignal();
    void setupSavedOKSignal();
    void setupSavedKOSignal();
    void actualSetupAvailableSignal(MeasureSetup* as);
    void communicationTestKOSignal();
    void communicationTestOKSignal();
    void measureDoneAndSavedOKSignal();
    void measureSavedKOSignal();
    void measureKOSignal();
    void measureCanceSignal();

    //Signals to the instruments controller
    void performCommunicationTestSignal(MeasureSetup* as);

    //Signals to the FileSystem controller
    void saveSetupSignal(QString* _filePath, MeasureSetup* _ms);
    void openSetupSignal(QString* _filePath);
    void saveMeasureSignal(MeasureResult* _mr);

public slots:
    void openSetup  (QString* _filePath);
private slots:

    //Measure manager slots
    void measureDone();
    void measureFails();
    void measureCancelled();
    void measureManagerFinished();

    //View controller slots
    void getActualSetup();

    void updateActualSetup(Setup* _s);


    void saveSetupAs(QString* _fp);
    void saveSetup();
    void exitApp();
    void loadDefaultSetup();
    void startMeasure(QString* _filePath);
    void cancelMeasure();
    void performCommunicationTest();

    //File system controller slots
    void setupSavedOK();
    void setupSavedKO();
    void measureSavedOK();
    void measureSavedKO();
    void setupOpenedOK(MeasureSetup*);
    void setupOpenedKO();

    //Instruments controller slots
    void comunicationTestOK();
    void comunicationTestKO();


};

#endif // LOGICCONTROLLER_H
