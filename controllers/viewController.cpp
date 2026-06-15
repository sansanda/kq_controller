#include "viewController.h"

View* iv;

ViewController::ViewController();
ViewController::~ViewController();

/**
 * @brief Connect signals with destination to the Logic Controller
 * @param none
 * @return none
 */
void ViewController::linkSignalsToLogicController(){
    connect(this, SIGNAL(openSetupSignal(QString *)),            logicController, SLOT(openSetup(QString *)));
    connect(this, SIGNAL(loadDefaultSetupSignal()),              logicController, SLOT(loadDefaultSetup()));
    connect(this, SIGNAL(updateActualSetupSignal(Setup*)),       logicController, SLOT(updateActualSetup(Setup*)));
    connect(this, SIGNAL(saveSetupSignal()),                     logicController, SLOT(saveSetup()));
    connect(this, SIGNAL(saveSetupAsSignal(QString*)),           logicController, SLOT(saveSetupAs(QString*)));
    connect(this, SIGNAL(getActualSetupSignal()),                logicController, SLOT(getActualSetup()));
    connect(this, SIGNAL(startMeasureSignal(QString*)),          logicController, SLOT(startMeasure(QString*)));
    connect(this, SIGNAL(cancelMeasureSignal()),                 logicController, SLOT(cancelMeasure()));
    connect(this, SIGNAL(performCommunicationTestSignal()),      logicController, SLOT(performCommunicationTest()));
}

/**
 * @brief Starts the controller for receiving user request
 * @param none
 * @return none
 */

QString *ViewController::getFilePath()
{
    return filePath;
}

void ViewController::setFilePath(QString *value)
{
    filePath = value;
}

void ViewController::start()
{
#if DEBUG == 1
    std::cout<<"View Controller: start: emitting signal to Logic Controller to perform a communication test"<<std::endl;
#endif
    actualView->show();
    emit performCommunicationTestSignal();
}

/**
 * @brief Gets the next view that has to be shown to the user
 * @param MeasureSetup with the actual setup
 * @return View object with the next view to show
 */
View* ViewController::getNextView(MeasureSetup* _ms)
{
#if DEBUG == 1
    std::cout<<"View Controller: getNextView: creates a view based on Measure Setup's requests"<<std::endl;
#endif

    QString urExitSetup                     = "urExitApp";
    QString urOpenSetup                     = "urOpenSetup";
    QString urConfigureMeasureProgress      = "urConfigureMeasureProgress";
    QString urConfigureInstrumentsSetup     = "urConfigureInstrumentsSetup";
    QString urStartMeasure                  = "urStartMeasure";


    if(actualView->getLauncherAction() == urExitSetup)                          return vf->createView(ExitViewV);
    /*else if (actualView->getLauncherAction() == urOpenSetup)
    {
        OpenView *oV = (OpenView*)vf->createView(OpenViewV);
        oV->setBrowseFolderLineEditText(new QString("filePath"));
        return oV;
    }*/
    else if (actualView->getLauncherAction() == urConfigureMeasureProgress)     return vf->createView(configureMeasureProgressV,    new QString("default message"),_ms);
    else if (actualView->getLauncherAction() == urConfigureInstrumentsSetup)    return vf->createView(configureInstrumetsSetupV,    new QString("default message"),_ms);
    else if (actualView->getLauncherAction() == urStartMeasure)
    {
         SelectMeasureResultFilePathView *sMRFV = (SelectMeasureResultFilePathView*)vf->createView(selectMeasureResultFilePathV, new QString("default message"));
         sMRFV->setBrowseFolderLineEditText(filePath);
         return sMRFV;
    }
    else return vf->createView(MainWindowV);
}

/**
 * @brief Sends a signal to the Logic Controller to load the default setup parameters.
 * @param none
 * @return none
 */
void ViewController::newSetup()
{
#if DEBUG == 1
    std::cout<<"View Controller: newSetup: emitting signal to Logic controller to load the default setup"<<std::endl;
#endif
    emit loadDefaultSetupSignal();
}

/**
 * @brief Slot executed due to an user New Setup Request (from the Main View).
 *        Creates SaveSetupConfigurationViewV to get the user next action.
 * @param none
 * @return none
 */
void ViewController::urNewSetup()
{
#if DEBUG == 1
    std::cout<<"View Controller: urNewSetup: emitting signal to Logic Controller to load the default setup"<<std::endl;
#endif
    emit loadDefaultSetupSignal();
}

/**
 * @brief Slot executed when an open setup is request by an user (from the Main View).
 *        Creates SaveSetupConfirmationViewV to get the user next action.
 * @param none
 * @return none
 */
void ViewController::urOpenSetup()
{
#if DEBUG == 1
    std::cout<<"View Controller: urOpenSetup: sets the selection path view to open a setup"<<std::endl;
#endif
    OpenView *oV = (OpenView*)vf->createView(OpenViewV);
    oV->setBrowseFolderLineEditText(filePath);

    setActualView(oV);
    actualView->setLauncherAction(new QString("urOpenSetup"));
}

/**
 * @brief Sends a signal to the Logic Controller to open the setup given by the QString parameter.
 * @param QString with the setup file path
 * @return none
 */
void ViewController::openSetup(QString *_filePath)
{
#if DEBUG == 1
    std::cout<<"View Controller: openSetup: emitting signal to Logic Controller requesting the opening of a setup"<<std::endl;
#endif
    emit openSetupSignal(_filePath);
}

/**
 * @brief Slot executed when the user cancels a request to open a setup (from the Open Setup View).
 *        Creates the MainWindowV
 * @param none
 * @return none
 */
void ViewController::cancelOpenSetup()
{
#if DEBUG == 1
    std::cout<<"View Controller: cancelOpenSetup: if the open setup process is cancelled the main window is shown again"<<std::endl;
#endif
    setActualView(vf->createView(MainWindowV));
}

/**
 * @brief Slot executed when an user requests a Save Setup As action (from the Main View).
 *        Creates a SaveViewV to save the actual setup data.
 * @param none
 * @return none
 */
void ViewController::urSaveSetupAs()
{
#if DEBUG == 1
    std::cout<<"View Controller: urSaveSetupAs: creates a new view to save the setup as..."<<std::endl;
#endif

    SaveView *sV = (SaveView*)vf->createView(SaveViewV);
    sV->setBrowseFolderLineEditText(filePath);
    setActualView(sV);
    actualView->setLauncherAction(new QString("urSaveSetupAs"));
}

/**
 * @brief Slot executed when an user confirms the Save Setup As action (from the Save Setup Confirmation View).
 *        Creates SaveViewV for saving the actual setup data.
 * @param none
 * @return none
 */
void ViewController::saveSetupAsConfirmation()
{
#if DEBUG == 1
    std::cout<<"View Controller: saveSetupAsConfirmation: if the save setup as is confirmed the save view is created"<<std::endl;
#endif

    QString* la = actualView->getLauncherAction();

    SaveView* sV = (SaveView*)vf->createView(SaveViewV);
    sV->setBrowseFolderLineEditText(filePath);
    setActualView(sV);

    actualView->setLauncherAction(la);
}

/**
 * @brief Sends a signal to the Logic Controller to Save As the actual setup in the path given by the QString parameter.
 * @param QString with the file path where the setup will be saved.
 * @return none
 */
void ViewController::saveSetupAs(QString *_fp)
{
#if DEBUG == 1
    std::cout<< "de ViewController (SaveSetupAs) para Logic Controller (saveSetupAs). Todo bien" <<std::endl;
#endif

    QFileInfo check_file(_fp->append(".xml"));

    QString* la = actualView->getLauncherAction();

    QStringList l = _fp->split("/");
    l.removeLast();
    QString* newFP = new QString(l.join("/"));
    filePath = newFP;
    fileName = _fp;

    if(check_file.exists() && check_file.isFile())
    {
        setActualView(vf->createView(OverwriteViewV));
        actualView->setLauncherAction(la);
    }else
    {
        emit saveSetupAsSignal(_fp);
    }
}

void ViewController::cancelOverwrite()
{
    QString* la = actualView->getLauncherAction() ;

    QString saveSetupAs  = "urSaveSetupAs";
    QString saveSetup    = "urSaveSetup";
    QString exitView     = "urExitApp";
    QString startMeasure = "startMeasure";

    std::cout<<"**************************************************"<<std::endl;
    std::cout<<la->toStdString()<<std::endl;
    std::cout<<"**************************************************"<<std::endl;

    if(la == saveSetupAs) urSaveSetupAs();
    else if(la == saveSetup) urSaveSetup();
    else if(la == exitView)
    {
        saveSetupAsConfirmation();
//        urSaveSetupAs();
//        actualView->setLauncherAction(la);
    }
    else if(la == startMeasure)
    {
        actualView->setLauncherAction(new QString("urStartMeasure"));
        setActualView(getNextView());
        actualView->setLauncherAction(la);
    }
    else
    {
        setActualView(getNextView());
        actualView->setLauncherAction(la);
    }
}

void ViewController::confirmOverwrite()
{
    QString* la = actualView->getLauncherAction() ;

    QString saveSetupAs  = "urSaveSetupAs";
    QString saveSetup    = "urSaveSetup";
    QString exitView     = "urExitApp";
    QString startMeasure = "startMeasure";

    if(la == saveSetupAs)    emit saveSetupAsSignal(fileName);
    else if(la == saveSetup) emit saveSetupAsSignal(fileName);
    else if(la == exitView)  emit saveSetupAsSignal(fileName);
    else if(la == startMeasure)
    {
        setActualView(vf->createView(measureProgressV, new QString("Measuring...")));
//        actualView->setLauncherAction(la);
        actualView->setLauncherAction(new QString("DefaultAction"));
        emit startMeasureSignal(fileName);
    }
    else
    {
        setActualView(getNextView());
        actualView->setLauncherAction(la);
    }
}

/**
 * @brief Slot executed when an user cancels the Save Setup As request (from Save Setup As View).
 *        Creates the next view.
 * @param none
 * @return none
 */
void ViewController::cancelSaveSetupAs()
{
#if DEBUG == 1
    std::cout<<"View Controller: cancelSaveSetup: if save setup action is cancelled the next view is created (Main Window as default view)"<<std::endl;
#endif
    QString urNewSetup = "urNewSetup";
    if(actualView->getLauncherAction() == urNewSetup) newSetup();
    else setActualView(getNextView());
}

/**
 * @brief Slot executed when an user requests a Save Setup action (from the Main View).
 *        Creates a SaveViewV to save the actual setup data.
 * @param none
 * @return none
 */
void ViewController::urSaveSetup()
{
#if DEBUG == 1
    std::cout<<"View Controller: urSaveSetup: emitting signal to Logic Controller requesting to save the setup"<<std::endl;
#endif
    actualView->setLauncherAction(new QString("urSaveSetup"));
    emit saveSetupSignal();
}

/**
 * @brief Slot executed when an user request the app exit (from the MAin View)
 *        Creates a SaveSetupConfirmationViewV asking the user about saving the setup before leave.
 * @param none
 * @return none
 */
void ViewController::urExitApp()
{
#if DEBUG == 1
    std::cout<<"View Controller: urExitApp: shows the exit view to leave the app"<<std::endl;
#endif
    setActualView(vf->createView(SaveSetupConfirmationViewV));
    actualView->setLauncherAction(new QString("urExitApp"));
}

/**
 * @brief Close the App
 * @param none
 * @return none
 */
void ViewController::exitApp()
{
#if DEBUG == 1
    std::cout<<"View Controller: exitApp: close the app"<<std::endl;
#endif
    qApp->quit();
}

/**
 * @brief Slot executed when the user cancels the Exit request (from the Exit View)
 *        Creates the Main Window.
 * @param none
 * @return none
 */
void ViewController::cancelExitApp()
{
#if DEBUG == 1
    std::cout<<"View Controller: cancelExitApp: cancels the app closed and returns to the main window"<<std::endl;
#endif
    setActualView(vf->createView(MainWindowV));
}

/**
 * @brief Slot executed when an user request to start a measure (from the Main View).
 *        Emits a signal to perform a communication test.
 * @param none
 * @return none
 */
void ViewController::urStartMeasure()
{
#if DEBUG == 1
    std::cout<<"VIEW CONTROLLER: Has seleccionado comenzar medida. Pasando señal al Logic Controller"<<std::endl;
#endif
    actualView->setLauncherAction(new QString("urStartMeasure"));
    emit performCommunicationTestSignal();
}

/**
 * @brief Slot executed when an user request to configure a measure steps request (from the Main View).
 *        The View Controller will send a signal to the Logic Controller requesting the actual measure setup.
 * @param none
 * @return none
 */
void ViewController::urConfigureMeasureProgress()
{
#if DEBUG == 1
    std::cout<<"View Controller: urConfigureMeasureProgress: emitting signal to Logic Controller requesting the actual setup"<<std::endl;
#endif
    actualView->setLauncherAction(new QString("urConfigurationMeasureProgress"));
    emit getActualSetupSignal();
}

/**
 * @brief Slot executed when the Configure Measures Steps is validated.
 *        The View Controller will send a signal to the Logic Controller with the new Measure Setup
 *        to update the actual setup data.
 * @param MeasureSetup parameter with the new configuration.
 * @return none
 */
void ViewController::configureMeasureProgress(MeasureSetup* _ms)
{
#if DEBUG == 1
    std::cout<<"View Controller: configureMeasureProgress: emitting signal to Logic Controller with the new Measure Setup to update the actual setup"<<std::endl;
#endif
    emit updateActualSetupSignal(_ms);
}

/**
 * @brief Sends a signal to the Logic Controller to start the measure with the saved parameters in the actual setup.
 *        Also shows the Measure Progress View to the user.
 * @param QString with the file path where the Logic Controller will save the measure result.
 * @return none
 */
void ViewController::startMeasure(QString *fp)
{

    QString* la = actualView->getLauncherAction();

    QString filepath = *fp;
    if(filepath.endsWith(".txt")){ filepath.remove(filepath.length()-4, 4); }
    filepath.append(".txt");

    QFileInfo check_file(filepath);

    QStringList l = fp->split("/");
    l.removeLast();
    filePath = new QString(l.join("/"));

    fileName = fp;//new QString(filepath);

    if(check_file.exists() && check_file.isFile())
    {
        setActualView(vf->createView(OverwriteViewV));
//        actualView->setLauncherAction(la);
        actualView->setLauncherAction(new QString("startMeasure"));
    }else
    {
        setActualView(vf->createView(measureProgressV, new QString("Measuring...")));
        actualView->setLauncherAction(la);
        emit startMeasureSignal(fp);
    }

#if DEBUG == 1
    std::cout<<"View Controller: startMeasure: creates the measure progress view and emits a signal to Logic Controller to start the measure"<<std::endl;
#endif

}

/**
 * @brief Slot executed when an user request to Configure the Instruments (from the Main View).
 *        The VC will send a signal to the Logic Controller requesting the actual setup.
 * @param none
 * @return none
 */
void ViewController::urConfigureInstrumentsSetup()
{
#if DEBUG == 1
    std::cout<<"View Controller: urConfigureInstrumentsSetup: emitting signal to Logic Controller to get the actual Setup"<<std::endl;
#endif

    actualView->setLauncherAction(new QString("urConfigureInstrumentsSetup"));
    emit getActualSetupSignal();
}

/**
 * @brief Slot executed when the user confirms the instruments configuration (from Configure Instruments View)
 *        The VC will send a signal to the Logic Controller to update the actual measure setup.
 * @param MeasureSetup parameter with the new measure setup.
 * @return none
 */
void ViewController::configureInstrumentsSetup(MeasureSetup *s)
{
#if DEBUG == 1
    std::cout<<"View Controller: configureInstrumentsSetup`: emitting signal to Logic Controller to update the actual setup (new setup included)"<<std::endl;
#endif
    emit updateActualSetupSignal(s);
}

/**
 * @brief Slot executed when the user cancels the configure instruments request (from the Configure Instruments View).
 *        Creates the Main Window.
 * @param none
 * @return none
 */
void ViewController::cancelConfigureInstrumentsSetup()
{
#if DEBUG == 1
    std::cout<<"View Controller: cancelConfigureInstrumentsSetup: if the instruments configuration is cancelled returns to the main window"<<std::endl;
#endif
    setActualView(vf->createView(MainWindowV));
}

/**
 * @brief Slot executed when an user request info (From the Main View - Help Menu).
 *        Creates the About View.
 * @param none
 * @return none
 */
void ViewController::urAbout()
{
#if DEBUG == 1
    std::cout<<"View Controller: urAbout: Shows the about window to the user"<<std::endl;
#endif
    setActualView(vf->createView(AboutViewV));
    actualView->setLauncherAction(new QString("urAbout"));
}

/**
 * @brief Slot executed when the user press the OK button in the About View.
 *        Creates the Main View.
 * @param none
 * @return none
 */
void ViewController::aboutOK()
{
#if DEBUG == 1
    std::cout<<"View Controller: aboutOk: when the OK button in the about view is pressed returns to main widow"<<std::endl;
#endif
    setActualView(getNextView());
}


/******************************************
 * *******Logic controller slots***********
 * ****************************************/

/**
 * @brief Slot executed if the VC recieves a signal from the Logic Controller confirming the setup test correct update.
 *        The VC will show the Feedback View to the user.
 * @param none
 * @return none
 */
void ViewController::setupUpdatedOK()
{
#if DEBUG == 1
    std::cout<<"View Controller: setupUpdatedOK: when the OK button is pressed in InstrumentsConfigurationView a feedback message is shown if setup has been saved successfully"<<std::endl;
#endif
    setActualView(vf->createView(FeedBackViewV, new QString("Setup Updated successfully")));
}

/**
 * @brief Slot executed if the VC recieves a signal from the Logic Controller reporting a failure updating the setup.
 *        The VC will show the Error View to the user.
 * @param none
 * @return none
 */
void ViewController::setupUpdatedKO()
{
#if DEBUG == 1
    std::cout<<"View Controller: setupUpdatedKO: if instruments setup saved action has failed an error message is shown"<<std::endl;
#endif
    setActualView(vf->createView(ErrorViewV, new QString("¡ERROR! Setup update failed")));
}

/**
 * @brief Slot executed if the VC recieves a signal from the Logic Controller reporting a correct setup opening.
 *        The VC will show the Feedback View to the user.
 * @param none
 * @return none
 */
void ViewController::setupOpenedOK()
{
#if DEBUG == 1
    std::cout<<"View Controller: setupOpenedOK: if the setup opening  has been done correctly the feedback view is shown"<<std::endl;
#endif
    setActualView(vf->createView(FeedBackViewV, new QString("Setup opened successfully")));
}

/**
 * @brief Slot executed if the VC recieves a signal from the Logic Controller reporting a failure opening the setup.
 *        The VC will show an Error View to the user.
 */
void ViewController::setupOpenedKO()
{
#if DEBUG == 1
    std::cout<<"View Controller: setupOpenedKO: the error view is shown if an error occurs opening the setup"<<std::endl;
#endif
    setActualView(vf->createView(ErrorViewV, new QString("¡Error! fail opening setup")));
}

/**
 * @brief Slot executed if the VC recieves a signal from the Logic Controller reporting the setup correct saving.
 *        The VC will show the Feedback View to the user.
 * @param none
 * @return none
 */
void ViewController::setupSavedOK()
{
#if DEBUG == 1
    std::cout<<"Guardado OK. Muestra ventada de guardado correcto! :D :) "<<std::endl;
#endif
    QString* la = actualView->getLauncherAction();
    setActualView(vf->createView(FeedBackViewV, new QString("Setup Saved Successfully")));

    actualView->setLauncherAction(la);
    }

/**
 * @brief Slot executed if the VC recieves a signal from the Logic Controller reporting a failure saving the setup.
 *        The VC will show an Error View to the user.
 * @param none
 * @return none
 */
void ViewController::setupSavedKO()
{
#if DEBUG == 1
    std::cout<<"View Controller: setupSavedKO: if there is a failure saving the setup an error message is shown"<<std::endl;
#endif
    QString* la = actualView->getLauncherAction();
    setActualView(vf->createView(ErrorViewV, new QString("¡Error! setup saved failed")));
    actualView->setLauncherAction(la);
}

/**
 * @brief Slot executed if the VC recieves a signal from the Logic Controller pointing that the setup to be saved is new.
 *        The VC will create a Save As View requesting the user the file path for the new measure setup.
 * @param none
 * @return none
 */
void ViewController::actualSetupIsNew()
{
#if DEBUG == 1
    std::cout<<"View Controller: actualSetupIsNew: if the actual setup is new and there is a saving request the save as view is created"<<std::endl;
#endif

    QString* la = actualView->getLauncherAction();
    SaveView *sV = (SaveView*)vf->createView(SaveViewV);
    sV->setBrowseFolderLineEditText(filePath);
    setActualView(sV);
    actualView->setLauncherAction(la);
}

/**
 * @brief Slot executed if the VC recieves a signal from the Logic Controller reporting the default setup correct load.
 *         The VC will show the Feedback View to the user.
 * @param none
 * @return none
 */
void ViewController::defaultSetupLoaded()
{
#if DEBUG == 1
    std::cout<<"View Controller: defaultSetupLoaded: shows a feedback message if default setup has been loaded successfully"<<std::endl;
#endif
    setActualView(vf->createView(FeedBackViewV, new QString("Default Setup Loaded")));
}

/**
 * @briefSlot executed if the VC recieves a signal from the Logic Controller reporting that the actual setup data is available.
 * @param MeasureSetup parameter with the actual setup data.
 * @return none
 */
void ViewController::actualSetupAvailable(MeasureSetup *as)
{
#if DEBUG == 1
    std::cout<<"View Controller: actualSetupIsAvailable: set new view (main view as default"<<std::endl;
#endif
    setActualView(getNextView(as));}

/**
 * @brief Slot executed if the VC recieves a signal from the Logic Controller reporting the measure process has been done successfully
 *        and it has been saved. The VC will show the Feedback View to the user.
 * @param none
 * @return none
 */
void ViewController::measureDoneAndSavedOK()
{
#if DEBUG == 1
    std::cout<<"ViewController: measureDoneAndSaveOK: shos a feedback message"<<std::endl;
#endif
    setActualView(vf->createView(FeedBackViewV, new QString("Measure done and saved successfully")));
}

/**
 * @brief Slot executed if the VC recieves a signal from the Logic Controller reporting a failure in the measure process.
 *        The VC will show the Error View to the user.
 * @param none
 * @return none
 */
void ViewController::measureKO()
{
#if DEBUG == 1
    std::cout<<"View Controller: measureKO: shows an error message if the measure falls down"<<std::endl;
#endif
    setActualView(vf->createView(ErrorViewV, new QString("Error processing measure!")));
}

/**
 * @brief Slot executed if the VC recieves a signal from the Logic Controller reporting the cancellation of the measure process.
 *        The VC will show the Feedback View to the user.
 * @param none
 * @return none
 */
void ViewController::measureCancelled()
{
#if DEBUG == 1
    std::cout<<"View Controller: measureCancelled: feedback message if measure is cancelled by user"<<std::endl;
#endif
    setActualView(vf->createView(FeedBackViewV, new QString("Measure cancelled by user")));
}

/**
 * @brief Slot executed if the VC recieves a signal from the Logic Controller reporting the failure in the measure saving process.
 *        The VC will show the Error View to the user.
 * @param none
 * @return none
 */
void ViewController::measureSavedKO()
{
#if DEBUG == 1
    std::cout<<"View Controller: measureSaveKO: if measure saved fails an error message is shown"<<std::endl;
#endif
    setActualView(vf->createView(ErrorViewV, new QString("Error saving the measure")));
}

/**
 * @brief Sends a signal to the Logic Controller requesting the cancelation of the actual measure process
 * @param none
 * @return none
 */
void ViewController::cancelMeasure()
{
#if DEBUG == 1
    std::cout<<"View Controller: cancelMeasure: emitting signal to Logic Controller requesting the measure cancellation"<<std::endl;
#endif
    emit cancelMeasureSignal();
}

/********************************************Communication Slots****************************************************/

/**
 * @brief Slot executed if the VC recieves a signal from the Logic Controller reporting that the communication test has been passed.
 *        The VC will show the Feedback View to the user.
 * @param none
 * @return none
 */
void ViewController::communicationTestOK(){
#if DEBUG == 1
    std::cout<<"VIEW CONTROLLER: Recibido Logic Controller! ¡Chachi piruli! :D"<<std::endl;
#endif
    //QString* la = actualView->getLauncherAction();
    //setActualView(vf->createView(FeedBackViewV, new QString("All instruments found")));
    //actualView->setLauncherAction(la);
    setActualView(getNextView());
    }

/**
 * @brief Slot executed if the VC recieves a signal from the Logic Controller reporting a failure in the communication test.
 *        The VC will show the Error View to the user.
 * @param none
 * @return none
 */
void ViewController::communicationTestKO()
{
#if DEBUG == 1
    std::cout<<"VIEW CONTROLLER: communicationTestKO: ¡NOOOOOOOOOO! ¡ERROOOOOR! ¡ERROOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOR!"<<std::endl;
#endif

    QString* mess = new QString("\n");
    mess->append("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!ERROR¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡\n");
    mess->append("Instrument not found or \n");
    mess->append("Bad instrument configuration or \n");
    mess->append("GPIB Bus not found or \n");
    mess->append("Bad GPIB Bus configuration.\n");
    mess->append("\n");
    mess->append("\n");
    mess->append("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!IMPORTANT¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡¡\n");
    mess->append("If the problem involves the GPIB Bus, try to solve it and restart the application.");
    mess->append("\n");
    mess->append("\n");
    mess->append("Good luck! ;)");
    mess->append("\n");
    mess->append("\n");

    setActualView(vf->createView(ErrorViewV, mess));
}
/**************************************************
 * ********End logic controller slots**************
 * ************************************************/

/**
 * @brief Slot executed if the VC recieves the OK signal from the Error View.
 * @param none
 * @return none
 */
void ViewController::OkError()
{
#if DEBUG == 1
    std::cout<<"View Controller: OkError: if OK button is pressed in error view return to main window"<<std::endl;
#endif

    QString urNewSetup = "urNewSetup";
    if(actualView->getLauncherAction() == urNewSetup) newSetup();
    else setActualView(getNextView());
}

/**
 * @brief Slot executed if the user press the OK button in the Feedback View.
 * @param none
 * @return none
 */
void ViewController::OkFeedback()
{
#if DEBUG == 1
    std::cout<<"View Controller: OkFeedback: if OK button is pressed in feedback view return to main window"<<std::endl;
#endif
    QString urNewSetup = "urNewSetup";
    if(actualView->getLauncherAction() == urNewSetup) newSetup();
    else setActualView(getNextView());
}

/* ****************Instrument Configuration View SLOT************************ */

/**
 * @brief Slot executed if the user request info about the Instruments Configuration.
 *        The VC will show the help to configure the instruments parameters.
 * @param none
 * @return none
 */
void ViewController::urInfo()
{
#if DEBUG == 1
    std::cout<<"View Controller: urInfo: shows info view of instruments configuration view"<<std::endl;
#endif

    if(iv != NULL){}
        else
    {
        iv = vf->createView(InfoViewV);
        iv->setViewController(this);
        QThread::msleep(200);
        iv->show();
    }
}

void ViewController::closeInfo()
{
    if(iv == NULL){}
    else
    {
        iv->close();
        iv = NULL;
    }
}

void ViewController::relaunchMeasureProgress()
{
    QString* la = actualView->getLauncherAction();
    setActualView(vf->createView(measureProgressV, new QString("Measure canceled, stopping instruments...")));
    actualView->setLauncherAction(la);

    cancelMeasure();
}
