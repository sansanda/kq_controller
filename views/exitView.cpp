#include "exitView.h"
#include <QtWidgets>

ExitView::ExitView(QString* _name, QString* _message, QString* _launcherAction):View(_name,_message,_launcherAction)
{
    createMenu();
    createGridGroupBox();
    createAcceptCancelButtonBox();
    createActions();
    configure();
}
ExitView::~ExitView(){}

/**
 * @brief Initialize the viewController parameter and calls the linkSignalsToViewController function.
 * @param QDialog parameter with the view controller parameter.
 * @return none
 */
void ExitView::setViewController(QDialog *_vc)
{
    viewController = _vc;
    linkSignalsToViewController();
}

/**
 * @brief Links all the signals with destination to the View Controller
 * @param none
 * @return none
 */
void ExitView::linkSignalsToViewController()
{
    connect(buttonBox,  SIGNAL(accepted())  , viewController, SLOT(exitApp()));
    connect(buttonBox,  SIGNAL(rejected())  , viewController, SLOT(cancelExitApp()));
}

/**
 * @brief Creates a buttonbox to give the chance to the user of remain or leave the app.
 * @param none
 * @return none
 */
void ExitView::createAcceptCancelButtonBox(){buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);}

void ExitView::createMenu(){}

/**
 * @brief Not implemented
 */
void ExitView::createActions(){}

/**
 * @brief Creates a grid to organize the different elements in the exit window.
 * @param none
 * @return none
 */
void ExitView::createGridGroupBox()
{
#if DEBUG == 1
    std::cout<<"Exit View: createGridGroupBox: creating and organizing exit view window elements..."<<std::endl;
#endif

    gridGroupBox = new QGroupBox(tr(""));
    gridLayout = new QGridLayout;

    exitConfirmatio_label = new QLabel(tr("Do you really want to exit?"));
    gridLayout->addWidget(exitConfirmatio_label, 0, 0);

    gridLayout->setColumnStretch(1, 10);
    gridLayout->setColumnStretch(2, 20);
    gridLayout->setHorizontalSpacing(10);
    gridLayout->setVerticalSpacing(20);
    gridGroupBox->setLayout(gridLayout);
}

/**
 * @brief Configures the window setting up the layout.
 * @param none
 * @return none
 */
void ExitView::configure()
{
#if DEBUG == 1
    std::cout<<"Exit View: configure: configuring error view window's elements"<<std::endl;
#endif

    mainLayout = new QVBoxLayout;
    mainLayout->addWidget(gridGroupBox);
    mainLayout->addWidget(buttonBox);
    setLayout(mainLayout);

    setWindowTitle(tr("Exit View"));
}

