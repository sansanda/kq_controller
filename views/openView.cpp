#include "openView.h"

OpenView::OpenView(QString* _name, QString* _message, QString* _launcherAction):View(_name,_message,_launcherAction)
{
    createGridGroupBox();
    createAcceptCancelButtonBox();
    createFileDialog();
    createActions();
    configure();
}
OpenView::~OpenView(){}

/**
 * @brief Initialize the viewController parameter and calls the linkSignalsToViewController function
 * @param QDialog parameter with the view controller parameter.
 * @return none
 */
void OpenView::setViewController(QDialog *_vc)
{
    viewController = _vc;
    linkSignalsToViewController();
}

/**
 * @brief Links all the signals with destination to the View Controller
 * @param none
 * @return none
 */
void OpenView::linkSignalsToViewController()
{
    connect(buttonBox,     SIGNAL(accepted())           ,this           ,SLOT(openSetupActHandler()));
    connect(buttonBox,     SIGNAL(accepted())           ,viewController, SLOT(urConfigureInstrumentsSetup()));
    connect(this,          SIGNAL(mySignal(QString *))  ,viewController ,SLOT(openSetup(QString *)));

    connect(buttonBox,     SIGNAL(rejected())           ,viewController ,SLOT(cancelOpenSetup()));
    connect(browseButton,  SIGNAL(pressed())            ,this           ,SLOT(browsePressed()));

}

void OpenView::openSetupActHandler()
{
    emit mySignal(new QString(browseFileLineEdit->text()));
}

void OpenView::browsePressed()
{
#if DEBUG == 1
    std::cout<<"Open View: browsePressed: opening a window to search and copy the desired file path..."<<std::endl;
#endif

    QString fN = fileDialog->getOpenFileName(this,
                                             tr("OpenFile"),
                                             //QDir::currentPath(),
                                             browseFileLineEdit->text(),
                                             tr("XML files (*.xml)"));
    browseFileLineEdit->setText(fN);
}

/**
 * @brief Creates a button to confirm or denie the open setup request.
 * @param none
 * @return none
 */
void OpenView::createAcceptCancelButtonBox()
{
    buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
}

/**
 * @brief OpenView::createActions not implemented
 */
void OpenView::createActions(){}

/**
 * @brief Creates a file dialog to enter the file path where is the desired setup.
 * @param none
 * @return none
 */
void OpenView::createFileDialog(){fileDialog = new QFileDialog(this);}

/**
 * @brief Creates a grid to organize the different elements in the open window.
 * @param none
 * @return none
 */
void OpenView::createGridGroupBox()
{
#if DEBUG == 1
    std::cout<<"Open View: createGridGroupBox: creating open view window's elements...."<<std::endl;
#endif

    gridGroupBox = new QGroupBox(tr(""));
    gridLayout = new QGridLayout;

    browseFileLineEdit = new QLineEdit();
    browseFileLineEdit->setText("Ruta");
    browseFileLineEdit->setFixedSize(400,20);
    gridLayout->addWidget(browseFileLineEdit, 0, 0, 1, 1);

    browseButton = new QPushButton("Browse", this);
    browseButton->setGeometry(QRect(QPoint(100, 100),QSize(200, 50)));
    gridLayout->addWidget(browseButton, 0, 1, 1, 1);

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
void OpenView::configure()
{
#if DEBUG == 1
    std::cout<<"Open View: configure: configuring open view window...."<<std::endl;
#endif

    mainLayout = new QVBoxLayout;
    mainLayout->addWidget(gridGroupBox);
    mainLayout->addWidget(buttonBox);
    setLayout(mainLayout);

    setWindowTitle(tr("Open Setup"));
}

void OpenView::setBrowseFolderLineEditText (QString* _fp)
{
    this->browseFileLineEdit->setText(_fp->append(""));
}
