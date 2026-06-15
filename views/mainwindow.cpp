#include "mainwindow.h"

const int w = 975;
const int h = 700;
const int posX = 0;
const int posY = 0;
const int configurationPanelWidth = 640;
const int configurationPanelHeight = 480;
const int configurationPanelPosX = 640;
const int configurationPanelPosY = 480;


MainWindow::MainWindow(QString* _name, QString* _message, QString* _launcherAction) : View(_name, _message, _launcherAction)
{
    createMenu();
    createInfoLabel();
    createMouseAreas();
    createStatusBar();
    createActions();
    configure();
}
MainWindow::~MainWindow(){}

void MainWindow::contextMenuEvent(QContextMenuEvent* event)
{
    QMenu menu(this);
    //menu.addAction(newSetupAct);
    menu.exec(event->globalPos());
}

/**
 * @brief Initialize the viewController parameter and calls the linkSignalsToViewController function
 * @param QDialog parameter with the view controller parameter.
 * @return none
 */
void MainWindow::setViewController(QDialog *_vc)
{
    viewController = _vc;
    linkSignalsToViewController();
}

/**
 * @brief Links all the signals with destination to the View Controller
 * @param none
 * @return none
 */
void MainWindow::linkSignalsToViewController()
{
      connect(exitAct,                      SIGNAL(triggered()), viewController, SLOT(urExitApp()));
//      connect(newSetupAct,                  SIGNAL(triggered()), viewController, SLOT(urNewSetup()));
//      connect(newSetupAct,                  SIGNAL(triggered()), viewController, SLOT(urConfigureInstrumentsSetup()));
      connect(openSetupAct,                 SIGNAL(triggered()), viewController, SLOT(urOpenSetup()));

      connect(saveSetupAct,                 SIGNAL(triggered()), viewController, SLOT(urSaveSetup()));
      connect(saveSetupAsAct,               SIGNAL(triggered()), viewController, SLOT(urSaveSetupAs()));

      connect(configureInstrumentsAct,      SIGNAL(triggered()), viewController, SLOT(urConfigureInstrumentsSetup()));

      connect(startMeasureAct,              SIGNAL(triggered()), viewController, SLOT(urStartMeasure()));

      connect(aboutAct,                     SIGNAL(triggered()), viewController, SLOT(urAbout()));

}

/**
 * @brief Create different actions for the menus in the windows's status bar
 * @param none
 * @return none
 */
void MainWindow::createActions()
{
#if DEBUG == 1
    std::cout<<"Main Window: createActions: creating the status bar actions..."<<std::endl;
#endif

    //Actions for File menu
//    newSetupAct = fileMenu->addAction(tr("&New Setup"));
//    newSetupAct->setShortcuts(QKeySequence::New);
//    newSetupAct->setStatusTip(tr("Create a new measurement setup"));

    openSetupAct = fileMenu->addAction(tr("&Open Setup"));
    openSetupAct->setShortcuts(QKeySequence::Open);
    openSetupAct->setStatusTip(tr("Open an existing measurement setup"));

    saveSetupAct = fileMenu->addAction(tr("&Save Setup"));
    saveSetupAct->setShortcuts(QKeySequence::Save);
    saveSetupAct->setStatusTip(tr("Saving actual measurement setup to disk"));

    saveSetupAsAct = fileMenu->addAction(tr("&Save Setup As"));
    saveSetupAsAct->setShortcuts(QKeySequence::SaveAs);
    saveSetupAsAct->setStatusTip(tr("Save As... the measurement setup to disk"));

    fileMenu->addSeparator();

    exitAct = fileMenu->addAction(tr("&Exit"));
    exitAct->setShortcuts(QKeySequence::Quit);
    exitAct->setStatusTip(tr("Close application"));

    configureInstrumentsAct = instrumentsMenu->addAction(tr("&Instruments Setup"));
    configureInstrumentsAct->setStatusTip(tr("Configure instruments"));

    startMeasureAct = measureMenu->addAction(tr("&Start Measure"));
    startMeasureAct->setStatusTip(tr("Start the measure"));

    //aboutAct = helpMenu->addAction(tr("&About"));
    aboutAct = menuBar->addAction(tr("&About"));
    aboutAct->setStatusTip(tr("About KQController application"));
}

/**
 * @brief Creates different menus inthe window's status bar.
 * @param none
 * @return none
 */
void MainWindow::createMenu()
{
#if DEBUG == 1
    std::cout<<"Main Window: createMenu: creating the status bar's menus..."<<std::endl;
#endif

    //Menu bar appearence
    menuBar = new QMenuBar;
    menuBar->setMinimumWidth(w);
    menuBar->setStyleSheet("QMenuBar{ background: white; color: black; }");//quitado: font: bold;

    //Creating menus
    fileMenu = new QMenu(tr("&File"), this);
    fileMenu->setStyleSheet("QMenu{ background: white; color: black; border: 1px solid black; }");

    instrumentsMenu = new QMenu(tr("&Instruments"), this);
    instrumentsMenu->setStyleSheet("QMenu{ background: white; color: black; border: 1px solid black; }");

    measureMenu = new QMenu(tr("&Measure"), this);
    measureMenu->setStyleSheet("QMenu{ background: white; color: black; border: 1px solid black; }");

//    helpMenu = new QMenu(tr("&Help"), this);
//    helpMenu->setStyleSheet("QMenu{ background: white; color: black; border: 1px solid black; }");

    menuBar->addMenu(fileMenu);
    menuBar->addMenu(instrumentsMenu);
    menuBar->addMenu(measureMenu);
//    menuBar->addMenu(helpMenu);
}

/**
 * @brief MainWindow::createMouseAreas not implemented
 */
void MainWindow::createMouseAreas(){}

/**
 * @brief Creates a status bar in the window.
 * @param none
 * @return none
 */
void MainWindow::createStatusBar()
{
#if DEBUG == 1
    std::cout<<"Main Window: createStatusBar: creating main window's status bar..."<<std::endl;
#endif

    QString message = tr("A context menu is available by right-clicking");
    statusBar = new QStatusBar;
    statusBar->showMessage(message);
}

/**
 * @brief Creates an information label for the user.
 * @param none
 * @return none
 */
void MainWindow::createInfoLabel()
{
    QString infoLabelText = "";
    infoLabelText.append("TO START WITH KQController:\n");
    infoLabelText.append("\n");
    infoLabelText.append("Open and Short calibration must be done before in QuadTech 7600 manually.\n");
    infoLabelText.append("\n");
    infoLabelText.append("First of all configure your instruments properly. You have to go to:\n");
    infoLabelText.append("Instruments -> Instruments Setup\n");
    infoLabelText.append("\n");
    infoLabelText.append("Once you have configurated your instruments, you are ready to start your measure ");
    infoLabelText.append("with the desired configuration. Go to:\n");
    infoLabelText.append("Measure -> Start Measure \n");
    infoLabelText.append("\n");
    infoLabelText.append("Then you can select the file path where you want to save your measure result and start it.\n");
    infoLabelText.append("\n");
    infoLabelText.append("Good measure!\n");
    infoLabelText.append("\n");
    infoLabelText.append("\n");

    QString warningText = "";
    warningText.append("WARNING!\n\n\n");
    infoLabelText.append("\n");
    warningText.append("Please, be very careful with GPIB connections.\n");
    warningText.append("Don't cut the connections suddenly or the system will fail and the program will not\n");
    warningText.append("be able to cancel the measure.\n");
    warningText.append("If the connection is broken for any reason, close the program and check the connections.");

    infoLabelText.append(warningText);

    //infoLabel = new QLabel(tr("<i>Choose a menu option or right-click to invoke a context menu</i>"));
    infoLabel = new QLabel(infoLabelText);
    infoLabel->setFrameStyle(QFrame::StyledPanel | QFrame::Sunken);
    infoLabel->setAlignment(Qt::AlignCenter);
    infoLabel->setStyleSheet("QLabel{ background-color: white; color: black; font: bold;  }");
}

/**
 * @brief Configures the window setting up the layout.
 * @param none
 * @return none
 */
void MainWindow::configure()
{
#if DEBUG == 1
    std::cout<<"Main Window: configure: configuring main window..."<<std::endl;
#endif

    const QString title = "KQController";

    //Fix size and position of mainwindow
    setWindowTitle(title);
    setMinimumSize(w, h);
    setMaximumSize(w, h);
    move(posX, posY);
    setWindowFlags(Qt::Window | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint | Qt::WindowCloseButtonHint);

    //Set the background image of the mainwindow
//    setStyleSheet("background-image: url();"
//                    "background-repeat: not-repeat;"
//                    "background-attachment: fixed;"
//                    "background-position: bottom;");

    mainLayout = new QVBoxLayout;
    mainLayout->setMargin(0);
    mainLayout->addWidget(infoLabel);
    mainLayout->setMenuBar(menuBar);
    setLayout(mainLayout);
}

