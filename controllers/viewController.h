#ifndef VIEWCONTROLLER_H
#define VIEWCONTROLLER_H

#include "./controllers/Controller.h"
#include "./views/View.h"
#include "./views/viewFactory.h"
#include "./models/Setup.h"
#include "./models/measureSetup.h"
#include "./debugTools/debug.h"

#include <iostream>
#include <QApplication>
#include <QFileInfo>

class ViewController: public Controller{

    Q_OBJECT

//Attributes
protected:
    QDialog* logicController;

private:
    View*        actualView;
    ViewFactory* vf;

    QString*     filePath;
    QString*     fileName;

//Constructors and destructors
public:
    ViewController(){
        setViewFactory(new ViewFactory());
        actualView = vf->createView(MainWindowV);
        actualView->setViewController(this);
        filePath = new QString(qApp->applicationDirPath());
        fileName = new QString("default file name");
    }
    ~ViewController(){}

    void setLogicController(QDialog* _lc){
        logicController = _lc;
        linkSignalsToLogicController();
    }

    /*virtual*/ void start();

//Methods
    QString *getFilePath();
    void setFilePath(QString *value);

private:

    void setViewFactory(ViewFactory* _vf){vf = _vf;}
    void setActualView(View* _av){
        actualView->close();
        actualView = _av;
        actualView->setViewController(this);
        QThread::msleep(200);
        actualView->show();
    }

    virtual void linkSignalsToLogicController();
    void         newSetup();
    View*        getNextView(MeasureSetup* _ms = 0);

//Signals and Slots
signals:

    //To logic controller
    void openSetupSignal(QString* m);
    void loadDefaultSetupSignal();
    void updateActualSetupSignal(Setup* setup);
    void saveSetupSignal();
    void saveSetupAsSignal(QString* _fp);
    void getActualSetupSignal();
    void startMeasureSignal(QString*);
    void cancelMeasureSignal();
    void performCommunicationTestSignal();

private slots:

    /*  VIEW REQUESTS*/
    //File menu
    void urNewSetup();

    void urOpenSetup();
    void openSetup(QString* _filePath);
    void cancelOpenSetup();

    void urSaveSetupAs();
    void saveSetupAs(QString* _fp);
    void saveSetupAsConfirmation();
    void cancelSaveSetupAs();

    void urSaveSetup();
    void urExitApp();
    void exitApp();
    void cancelExitApp();

    //Measure menu
    void urStartMeasure();
    void startMeasure(QString*);
    void urConfigureMeasureProgress();
    void configureMeasureProgress(MeasureSetup* _mpc);
    void cancelMeasure();

    //Instruments menu
    void urConfigureInstrumentsSetup();
    void configureInstrumentsSetup(MeasureSetup* s);
    void cancelConfigureInstrumentsSetup();

    //Help menu
    void urAbout();
    void aboutOK();

    //Instruments Configuration: Help Menu
    void urInfo();
    void closeInfo();

    /* SETUP SLOTS*/
    void setupOpenedOK();
    void setupOpenedKO();
    void setupUpdatedOK();
    void setupUpdatedKO();
    void setupSavedOK();
    void setupSavedKO();
    void actualSetupIsNew();
    void defaultSetupLoaded();
    void actualSetupAvailable(MeasureSetup* as);

    /* MEASURE SLOTS*/
    void measureKO();
    void measureDoneAndSavedOK();
    void measureSavedKO();
    void measureCancelled();
    void relaunchMeasureProgress();

    /* COMMUNICATION SLOTS*/
    void communicationTestOK();
    void communicationTestKO();

    /* ERROR & FEEDBACK SLOTS*/
    void OkError();
    void OkFeedback();

    //Overwrite File View Slots
    void confirmOverwrite();
    void cancelOverwrite();

};

#endif // VIEWCONTROLLER_H
