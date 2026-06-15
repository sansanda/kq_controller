#include "logicController.h"
#include <iostream>

LogicController::LogicController();
LogicController::~LogicController();

/**
 * @brief Connect all the signals with destination to View Controller
 * @param none
 * @return none
 */
void LogicController::linkSignalsToViewController(){
    connect(this,SIGNAL(defaultSetupLoadedSignal()),               viewController, SLOT(defaultSetupLoaded()));
    connect(this,SIGNAL(setupUpdatedOKSignal()),                   viewController, SLOT(setupUpdatedOK()));
    connect(this,SIGNAL(setupUpdatedKOSignal()),                   viewController, SLOT(setupUpdatedKO()));
    connect(this,SIGNAL(setupOpenedOKSignal()),                    viewController, SLOT(setupOpenedOK()));
    connect(this,SIGNAL(setupOpenedKOSignal()),                    viewController, SLOT(setupOpenedKO()));
    connect(this,SIGNAL(actualSetupIsNewSignal()),                 viewController, SLOT(actualSetupIsNew()));
    connect(this,SIGNAL(setupSavedOKSignal()),                     viewController, SLOT(setupSavedOK()));
    connect(this,SIGNAL(setupSavedKOSignal()),                     viewController, SLOT(setupSavedKO()));
    connect(this,SIGNAL(actualSetupAvailableSignal(MeasureSetup*)),viewController, SLOT(actualSetupAvailable(MeasureSetup*)));
    connect(this,SIGNAL(communicationTestOKSignal()),              viewController, SLOT(communicationTestOK()));
    connect(this,SIGNAL(communicationTestKOSignal()),              viewController, SLOT(communicationTestKO()));
    connect(this,SIGNAL(measureDoneAndSavedOKSignal()),            viewController, SLOT(measureDoneAndSavedOK()));
    connect(this,SIGNAL(measureKOSignal()),                        viewController, SLOT(measureKO()));
    connect(this,SIGNAL(measureSavedKOSignal()),                   viewController, SLOT(measureSavedKO()));
    connect(this,SIGNAL(measureCanceSignal()),                     viewController, SLOT(measureCancelled()));
}

/**
 * @brief Link signals with the Measure Manager as a source
 * @param none
 * @return none
 */
void LogicController::linkSignalsToMeasureManager(){

    QObject::connect(measureManager, SIGNAL(measureDoneSignal()),       this, SLOT(measureDone()),      Qt::DirectConnection /*Qt::QueuedConnection*/);
    QObject::connect(measureManager, SIGNAL(measureFailsSignal()),      this, SLOT(measureFails()),     Qt::DirectConnection /*Qt::QueuedConnection*/);
    QObject::connect(measureManager, SIGNAL(measureCancelledSignal()),  this, SLOT(measureCancelled()), Qt::DirectConnection /*Qt::QueuedConnection*/);
}

/**
 * @brief Link signals with destination to Instruments Controller
 * @param none
 * @return none
 */
void LogicController::linkSignalsToInstrumentsController(){
    connect(this, SIGNAL(performCommunicationTestSignal(MeasureSetup*)), instrumentsController, SLOT(performCommunicationTest(MeasureSetup*)));
}

/**
 * @brief Link signals with destination to File System Controller
 * @param none
 * @return none
 */
void LogicController::linkSignalsToFileSystemController(){

    connect(this, SIGNAL(saveSetupSignal(QString*,MeasureSetup*)),  fileSystemController, SLOT(saveSetup(QString*, MeasureSetup*)));
    connect(this, SIGNAL(openSetupSignal(QString*)),                fileSystemController, SLOT(openSetup(QString*)));
    connect(this, SIGNAL(saveMeasureSignal(MeasureResult*)),        fileSystemController, SLOT(saveMeasure(MeasureResult*)));
}

//void LogicController::start(){}

/*************************************View Controller Slots***********************************************/

/**
 * @brief Slot execcuted if the LC recieves a signal from the View Controller requesting the actual setup.
 *        The LC will send a setup available signal to the View Controller with the actual setup.
 * @param none
 * @return none
 */
void LogicController:: getActualSetup()
{
#if DEBUG == 1
    std::cout<<"Logic Controller: getActualSetup: emiting signal to View Controller informing the actual setup is available"<<std::endl;
#endif
    emit actualSetupAvailableSignal(setupManager->getActualSetup());
}

/**
 * @brief Slot executed if the LC recieves a signal from the View Controller requesting the update of the actual setup.
 *        After updating the actual setup, the LC will send a setup updated OK signal to the View Controller.
 * @param Setup with the new setup data to be replaced in the actual setup. The setup data could be a Measure Steps Setup or Instruments Setup.
 * @return none
 */
void LogicController::updateActualSetup(Setup *_s)
{
#if DEBUG == 1
    std::cout<<"Logic Controller: updateActualSetup: emiting signal to View Controller confirming the correct updating of actual setup"<<std::endl;
#endif
    setupManager->updateActualSetup(_s);
    emit setupUpdatedOKSignal();
}

/**
 * @brief Slot executed if the LC recieves a signal from the View Controller requesting the opening of a Measure Setup located
 *        in the param _filePath. The LC will send a request to the File System Controller for opening the Measure Setup.
 * @param QString with the file path where it should be the Measure Setup to be opened.
 * @return none
 */
void LogicController::openSetup(QString *_filePath)
{
#if DEBUG == 1
    std::cout<<"Logic Controller: openSetup: emiting signal to File System Controller requesting the opening of a setup (file path included)"<<std::endl;
#endif
    emit openSetupSignal(_filePath);
}

/**
 * @brief Slot executed if the LC recieves a signal from the View Controller requesting the saving as action of the actual setup.
 *        The LC will send the request to the File System Controller for saving as the actual Measure Setup.
 * @param QString with the file path where it should be saved the actual setup.
 * @return none
 */
void LogicController::saveSetupAs(QString *_fp)
{
#if DEBUG == 1
    std::cout<< "de Logic Controller (saveSetupAs) para File System Controller (saveSetup)" <<std::endl;
#endif
    emit saveSetupSignal(_fp, setupManager->getActualSetup());
}

/**
 * @brief Slot executed if the LC recieves a signal from the View Controller requesting the saving action of the actual setup.
 *        If the actual setup is already saved, the LC will resend the request to the File System Controller for saving the actual Measure Setup.
 *        If the actual setup is new, the LC will send a signal to the View Controller to communicate the situation.
 * @param none
 * @return none
 */
void LogicController::saveSetup()
{
#if DEBUG == 1
    std::cout<<"Logic Controller: saveSetup: emits a signal to File System Controller if actual setup is already saved or a signal to Logic Controller if actual setup is new"<<std::endl;
#endif
    if(setupManager->getActualSetup()->isSaved()){
        emit saveSetupSignal(setupManager->getActualSetup()->getFilePath(), setupManager->getActualSetup());
    }else{
        emit actualSetupIsNewSignal();
    }
}

/**
 * @brief Slot executed if the LC recieves a signal from the View Controller requesting the application exit. Not implemented yet.
 * @param none
 * @return none
 */
void LogicController::exitApp(){}

/**
 * @brief Slot executed if the View Controller requests the load of the default setup.
 * @param none
 * @return none
 */
void LogicController:: loadDefaultSetup()
{
#if DEBUG == 1
    std::cout<<"Logic Controller: loadDefaultSetup: emits a signal to View Controller when default setup has been loaded"<<std::endl;
#endif
    //setupManager->loadDefaultSetup();
    QString *defaultSetupPath;
    defaultSetupPath = new QString(qApp->applicationDirPath().append("/defaultSetup.xml"));
    std::cout<<defaultSetupPath->toStdString()<<std::endl;
    emit openSetupSignal(defaultSetupPath);
    emit defaultSetupLoadedSignal();
}

/**
 * @brief Slot executed if the View Controller requests the start of a measure process. Then, the Measure Manager will start the process.
 * @param QString with the file path where the measure result is saved.
 * @return none
 */
void LogicController:: startMeasure(QString* _filePath)
{
#if DEBUG == 1
    std::cout<<"Logic Controller: startMeasure: calls Measure Manager to start measuring process"<<std::endl;
#endif
    measureManager->init(new QString(""),_filePath,setupManager->getActualSetup());
    measureManager->start();
}

/**
 * @brief Slot executed if the View Controller requests the cancellation of a measure process in progress.
 *        The Measure Manager will stop the process.
 * @param none
 * @return none
 */
void LogicController:: cancelMeasure()
{
#if DEBUG == 1
    std::cout<<"Logic Controller: cancelMeasure: calls Measure Manager to stop measuring in case the user cancels the measure"<<std::endl;
#endif

    measureManager->stopMeasure();
}

/**
 * @brief Slot executed if the View Controller requests a communication test performance. The LC will send a
 *        signal to the Instruments Controller requesting the test.
 * @param none
 * @return none
 */
void LogicController::performCommunicationTest(){
#if DEBUG == 1
    std::cout<<"LOGIC CONTROLLER: recibida señal del View Controller. Comunicamos a Instruments Controller"<<std::endl;
#endif
    emit performCommunicationTestSignal(setupManager->getActualSetup());
}

/*****************************************End Slots******************************************************/

/********************************************************************************************************/

/******************************File system controller slots**********************************************/

/**
 * @brief Slot executed if the File System Controller reports about a correct saving of the setup.
 * @param none
 * @return none
 */
void LogicController::setupSavedOK()
{
#if DEBUG == 1
    std::cout<<"Logic Controller (setupSavedOK): Recibida señal de guardado correcto. Señal para View Controller (setupSavedOK)"<<std::endl;
#endif
    emit setupSavedOKSignal();}

/**
 * @brief Slot executed if the File System Controller reports about a failure saving the setup.
 * @param none
 * @return none
 */
void LogicController::setupSavedKO()
{
#if DEBUG == 1
    std::cout<<"Logic Controller (setupSavedKO): Recibida señal de guardado incorrecto. Señal para View Controller (setupSavedKO)"<<std::endl;
#endif
    emit setupSavedKOSignal();}

/**
 * @brief Slot executed if the File System Controller indicates that the setup has been correctly opened.
 *        The LC will update the actual setup and it will send a confirmation signal to the View Controller.
 * @param MeasureSetup variable with the information about the opened setup to update the actual setup.
 * @return none
 */
void LogicController::setupOpenedOK(MeasureSetup* _openedSetup)
{
#if DEBUG == 1
    std::cout<<"Logic Controller: setupOpenedOK: calls Setup Manager to open a setup and emits a signal to View Controller if it has been done successfully"<<std::endl;
#endif
    setupManager->setActualSetup(_openedSetup);
    emit setupOpenedOKSignal();
}

/**
 * @brief Slot executed if the File System Controller reports a failure opening the new setup.
 * @param none
 * @return none
 */
void LogicController::setupOpenedKO()
{
#if DEBUG == 1
    std::cout<<"Logic Controller: setupOpenedKO: emits a signal to View Controller if setup has not been opened"<<std::endl;
#endif
    emit setupOpenedKOSignal();
}

/**
 * @brief Slot executed if the File System Controller reports a success saving the measure.
 * @parame none
 * @return none
 */
void LogicController::measureSavedOK()
{
#if DEBUG == 1
    std::cout<<"Logic Controller: measureSavedOK: emits a signal to View Controller if the measure has been done and saved correctly"<<std::endl;
#endif
    emit measureDoneAndSavedOKSignal();
}

/**
 * @brief Slot executed if the File System Controller reports a failure saving the measure.
 * @param none
 * @return none
 */
void LogicController::measureSavedKO()
{
#if DEBUG == 1
    std::cout<<"Logic Controller: measureSavedKO: emits a signal to View Controller if the measure process has not been completed"<<std::endl;
#endif
    emit measureSavedKOSignal();
}

/*****************************************End slots******************************************************/

/********************************************************************************************************/

/************************************Instruments Controller Slots****************************************/

/**
 * @brief Slot executed if the Instruments Controller indicates that the communication test has been passed.
 * @param none
 * @return none
 */
void LogicController:: comunicationTestOK()
{
#if DEBUG == 1
    std::cout<<"LOGIC CONTROLLER: recibida la buena noticia Instruments Controller! :) Informamos al View Controller"<<std::endl;
#endif
    emit communicationTestOKSignal();
}

/**
 * @brief Slot executed if the Instruments Controller indicates that the communication test has been failed.
 * @param none
 * @return none
 */
void LogicController:: comunicationTestKO()
{
#if DEBUG == 1
    std::cout<<"LOGIC CONTROLLER: Recibida la mala noticia Instruments Controller D: Informando al View Controller :'("<<std::endl;
#endif
    emit communicationTestKOSignal();
}
/*****************************************End slots******************************************************/

/********************************************************************************************************/

/*************************************Measure Manager Slots**********************************************/

/**
 * @brief Slot executed if the Logic Controller recieves a measureDone Signal from the Measure Manager.
 *        After that, the LC will request to the MM the measure result and will send a signal to the
 *        File System Manager for saving the measure result.
 * @param none
 * @return none
 */
void LogicController::measureDone()
{
#if DEBUG == 1
    std::cout<<"Logic Controller: measureDone: emits a signal to File System Controller requesting the measure saving (includes the measure result)"<<std::endl;
#endif
    emit saveMeasureSignal(measureManager->getMeasureResult());
}

/**
 * @brief Slot executed if the LC recieves a measureFails Signal from the Measure Manager. After that,
 *        the LC will send a measure KO signal to the View Controller.
 * @param none
 * @return none
 */
void LogicController::measureFails()
{
#if DEBUG == 1
    std::cout<<"Logic Controller: measureFails: emitting signal to View Controller in case the measure process fails"<<std::endl;
#endif
    emit measureKOSignal();
}

/**
 * @brief Slot executed if the LC recieves a measure cancelled Signal from the Measure Manager (MM).
 *        After that, the LC will send a measure cancelled confirmation signal to the View Controller.
 * @param none
 * @return none
 */
void LogicController::measureCancelled()
{
#if DEBUG == 1
    std::cout<<"Logic Controller: measureCancelled: emitting signal to View Controller in case the measure is cancelled"<<std::endl;
#endif
    emit measureCanceSignal();
}

void LogicController::measureManagerFinished() {
    std::cout << "Finished" << std::endl;
    std::cout << "Finished" << std::endl;
    std::cout << "Finished" << std::endl;
    std::cout << "Finished" << std::endl;
    std::cout << "Finished" << std::endl;
    std::cout << "Finished" << std::endl;
    std::cout << "Finished" << std::endl;
    std::cout << "Finished" << std::endl;

}

/*****************************************End slots******************************************************/



