#include "saveSetupConfirmationView.h"
#include <QtWidgets>

SaveSetupConfirmationView::SaveSetupConfirmationView(QString* _name, QString* _message, QString* _launcherAction):View(_name,_message,_launcherAction)
{
    createMenu();
    createGridGroupBox();
    createAcceptCancelButtonBox();
    createActions();
    configure();
}
SaveSetupConfirmationView::~SaveSetupConfirmationView(){}

/**
 * @brief Initialize the viewController parameter and calls the linkSignalsToViewController function
 * @param QDialog parameter with the view controller parameter.
 * @return none
 */
void SaveSetupConfirmationView::setViewController(QDialog *_vc)
{
    viewController = _vc;
    linkSignalsToViewController();
}

/**
 * @brief Links all the signals with destination to the View Controller
 * @param none
 * @return none
 */
void SaveSetupConfirmationView::linkSignalsToViewController()
{
    connect(buttonBox,  SIGNAL(accepted()),   viewController, SLOT(saveSetupAsConfirmation()));
    connect(buttonBox,  SIGNAL(rejected()),   viewController, SLOT(cancelSaveSetupAs()));
}

/**
 * @brief Creates a button to confirm or denie the save setup request.
 * @param none
 * @return none
 */
void SaveSetupConfirmationView::createAcceptCancelButtonBox()
{
    buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
}

/**
 * @brief SaveSetupConfirmationView::createMenu not implemented
 */
void SaveSetupConfirmationView::createMenu(){}

/**
 * @brief SaveSetupConfirmationView::createActions not implemented
 */
void SaveSetupConfirmationView::createActions(){}

/**
 * @brief Creates a grid to organize the different elements in the save setup confirmation window.
 * @param none
 * @return none
 */
void SaveSetupConfirmationView::createGridGroupBox()
{
#if DEBUG == 1
    std::cout<<"Save Setup Confirmation View: CreateGridGroupBox: creating the save setup confirmation view window's elements..."<<std::endl;
#endif

    gridGroupBox = new QGroupBox(tr(""));
    gridLayout = new QGridLayout;

    exitConfirmatio_label = new QLabel(tr("Do you want to save the actual setup?"));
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
void SaveSetupConfirmationView::configure()
{
#if DEBUG == 1
    std::cout<<"Save Setup Confirmation View: configure: configurin window..."<<std::endl;
#endif

    mainLayout = new QVBoxLayout;
    mainLayout->addWidget(gridGroupBox);
    mainLayout->addWidget(buttonBox);
    setLayout(mainLayout);

    setWindowTitle(tr("Save Setup Confirmation View"));
}

