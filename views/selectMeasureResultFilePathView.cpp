#include "selectMeasureResultFilePathView.h"
#include <QtWidgets>

SelectMeasureResultFilePathView::SelectMeasureResultFilePathView(QString* _name, QString* _message, QString* _launcherAction, QString* _fp):View(_name,_message,_launcherAction)
{
    createGridGroupBox();
    createAcceptCancelButtonBox();
    createFileDialog();
    createActions();
    fillFields();
    configure();
}

SelectMeasureResultFilePathView::~SelectMeasureResultFilePathView(){}

/**
 * @brief Initialize the viewController parameter and calls the linkSignalsToViewController function
 * @param QDialog parameter with the view controller parameter.
 * @return none
 */
void SelectMeasureResultFilePathView::setViewController(QDialog *_vc)
{
    viewController = _vc;
    linkSignalsToViewController();
}

/**
 * @brief Links all the signals with destination to the View Controller
 * @param none
 * @return none
 */

void SelectMeasureResultFilePathView::linkSignalsToViewController()
{
//    connect(buttonBox,      SIGNAL(accepted()),                      this,           SLOT(updateSetup()));
    connect(buttonBox,      SIGNAL(accepted()),                      this,           SLOT(selectMeasureResultFilePathActHandler()));
    connect(this,           SIGNAL(startMeasureSignal(QString*)),    viewController, SLOT(startMeasure(QString*)));
    connect(buttonBox,      SIGNAL(rejected()),                      viewController, SLOT(cancelSaveSetupAs()));
    connect(browseButton,   SIGNAL(pressed()),                       this,           SLOT(browsePressed()));
}

/**
 * @brief SelectMeasureResultFilePathView::selectMeasureResultFilePathActHandler
 */
void SelectMeasureResultFilePathView::selectMeasureResultFilePathActHandler()
{
#if DEBUG == 1
    std::cout<<"Select Measure Result File Path View: selectMeasureResultFilePathActHandler: emiting signal to View Controller once the start measure action is pressed..."<<std::endl;
#endif
    emit startMeasureSignal(new QString(browseFolderLineEdit->text()+"/"+fileNameLineEdit->text()));
}

/**
 * @brief Creates an action in case the browse button is pressed to find the desired folder to save the measure result
 *        in case the user does not know the file path .
 * @param none
 * @return none
 */
void SelectMeasureResultFilePathView::browsePressed()
{
#if DEBUG == 1
    std::cout<<"SelectMeasureResultFilePathView: browsePressed: opens a window to find and get the desired file path"<<std::endl;
#endif
    QString directory = fileDialog->getExistingDirectory(this, "Save file", browseFolderLineEdit->text());
    browseFolderLineEdit->setText(directory);
}

/**
 * @brief Creates a button to confirm or denie the save request.
 * @param none
 * @return none
 */
void SelectMeasureResultFilePathView::createAcceptCancelButtonBox()
{
    buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
}

/**
 * @brief SelectMeasureResultFilePathView::createActions not implemented
 */
void SelectMeasureResultFilePathView::createActions(){}

/**
 * @brief Creates a file dialog to introduce the desired file path.
 * @param none
 * @return none
 */
void SelectMeasureResultFilePathView::createFileDialog()
{
#if DEBUG == 1
    std::cout<<"Select Measure Result File Path View: createFileDialog: creating the window to search the file path...."<<std::endl;
#endif
    fileDialog = new QFileDialog(this);
    fileDialog->setFileMode(QFileDialog::Directory);
    fileDialog->setOption(QFileDialog::ShowDirsOnly);
}

/**
 * @brief Creates a grid to organize the different elements in the save result window.
 * @param none
 * @return none
 */
void SelectMeasureResultFilePathView::createGridGroupBox()
{
#if DEBUG == 1
    std::cout<<"Select Measure Result File Path View: createGridGroupBox: creating the window's elements..."<<std::endl;
#endif

    gridGroupBox = new QGroupBox(tr(""));
    gridLayout = new QGridLayout;

    browseFolderLineEdit = new QLineEdit();
    browseFolderLineEdit->setText("Ruta");
    browseFolderLineEdit->setFixedSize(400,20);
    gridLayout->addWidget(browseFolderLineEdit, 0, 0, 1, 1);

    browseButton = new QPushButton("Browse", this);
    browseButton->setGeometry(QRect(QPoint(100, 100),QSize(200, 50)));
    fileNameLineEdit = new QLineEdit();
    fileNameLineEdit->setText("");
    fileNameLineEdit->setFixedSize(400,20);
    gridLayout->addWidget(fileNameLineEdit, 1, 0, 1, 1);

    fileNameLabel = new QLabel("FileName", this);
    fileNameLabel->setFixedSize(200,50);
    gridLayout->addWidget(fileNameLabel, 1, 1, 1, 1);

    gridLayout->addWidget(browseButton, 0, 1, 1, 1);

    gridLayout->setColumnStretch(1, 10);
    gridLayout->setColumnStretch(2, 20);
    gridLayout->setHorizontalSpacing(10);
    gridLayout->setVerticalSpacing(20);
    gridGroupBox->setLayout(gridLayout);
}

//void SelectMeasureResultFilePathView::updateSetup()
//{
//    ms->setFilePath(new QString(browseFolderLineEdit->text()));
//}

void SelectMeasureResultFilePathView::fillFields()
{
}

void SelectMeasureResultFilePathView::setBrowseFolderLineEditText (QString* _fp)
{
    this->browseFolderLineEdit->setText(_fp->append(""));
}


/**
 * @brief Configures the window setting up the layout.
 * @param none
 * @return none
 */
void SelectMeasureResultFilePathView::configure()
{
#if DEBUG == 1
    std::cout<<"Select Measure Result File Path View: configure: configuring window...."<<std::endl;
#endif

    mainLayout = new QVBoxLayout;
    mainLayout->addWidget(gridGroupBox);
    mainLayout->addWidget(buttonBox);
    setLayout(mainLayout);

    setWindowTitle(tr("Select Measure Result File Path View"));
}
