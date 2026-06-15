#include "saveView.h"
#include <QtWidgets>

SaveView::SaveView(QString* _name, QString* _message, QString* _launcherAction):View(_name,_message,_launcherAction)
{
    s = new MeasureSetup;
    createGridGroupBox();
    createAcceptCancelButtonBox();
    createFileDialog();
    createActions();
    configure();
}
SaveView::~SaveView(){}

/**
 * @brief Initialize the viewController parameter and calls the linkSignalsToViewController function
 * @param QDialog parameter with the view controller parameter.
 * @return none
 */
void SaveView::setViewController(QDialog *_vc)
{
    viewController = _vc;
    linkSignalsToViewController();
}

/**
 * @brief Links all the signals with destination to the View Controller
 * @param none
 * @return none
 */
void SaveView::linkSignalsToViewController()
{
    connect(buttonBox,      SIGNAL(accepted()),                      this,           SLOT(saveSetupAsActHandler()));
    connect(this,           SIGNAL(saveSetupAsSignal(QString*)),     viewController, SLOT(saveSetupAs(QString*)));
    connect(buttonBox,      SIGNAL(rejected()),                      viewController, SLOT(cancelSaveSetupAs()));
    connect(browseButton,   SIGNAL(pressed()),                       this,           SLOT(browsePressed()));
}

void SaveView::saveSetupAsActHandler()
{
#if DEBUG == 1
    std::cout<< "de Save View (SaveSetupAsActHandler) para View Controller (saveSetupAs)" <<std::endl;
#endif

    emit saveSetupAsSignal(new QString(browseFolderLineEdit->text()+"/"+fileNameLineEdit->text()));
}

/**
 * @brief Creates an action in case the browse button is pressed to find the desired folder to save the setup
 *        in case the user does not know the file path .
 * @param none
 * @return none
 */
void SaveView::browsePressed()
{
#if DEBUG == 1
    std::cout<<"Save View: browsePressed: opens a window to find and get the desired file path"<<std::endl;
#endif
    QString directory = fileDialog->getExistingDirectory(this, "Save file", browseFolderLineEdit->text());
    browseFolderLineEdit->setText(directory);
}

/**
 * @brief Creates a button to confirm or denie the save request.
 * @param none
 * @return none
 */
void SaveView::createAcceptCancelButtonBox()
{
    buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
}

/**
 * @brief SaveView::createActions not implemented
 */
void SaveView::createActions(){}

/**
 * @brief Creates a file dialog to introduce the desired file path.
 * @param none
 * @return none
 */
void SaveView::createFileDialog()
{
#if DEBUG == 1
    std::cout<<"Save View: createFileDialog: creating the window to search the file path..."<<std::endl;
#endif

    fileDialog = new QFileDialog(this);
    fileDialog->setFileMode(QFileDialog::Directory);
    fileDialog->setOption(QFileDialog::ShowDirsOnly);
}

/**
 * @brief Creates a grid to organize the different elements in the save window.
 * @param none
 * @return none
 */
void SaveView::createGridGroupBox()
{
#if DEBUG == 1
    std::cout<<"Save View: createGridGroupBox: creating save view window's elements..."<<std::endl;
#endif

    gridGroupBox = new QGroupBox(tr(""));
    gridLayout = new QGridLayout;

    folderLabel = new QLabel("Folder", this);
    folderLabel->setFixedSize(50,20);
    gridLayout->addWidget(folderLabel, 0, 0, 1, 1);

    browseFolderLineEdit = new QLineEdit();
    browseFolderLineEdit->setText(s->getFilePath()->append(""));
    browseFolderLineEdit->setFixedSize(400,20);
    gridLayout->addWidget(browseFolderLineEdit, 0, 1, 1, 1);

    browseButton = new QPushButton("Browse", this);
    browseButton->setGeometry(QRect(QPoint(100, 100),QSize(200, 50)));
    gridLayout->addWidget(browseButton, 0, 2, 1, 1);

    fileNameLabel = new QLabel("FileName", this);
    fileNameLabel->setFixedSize(50,20);
    gridLayout->addWidget(fileNameLabel, 1, 0, 1, 1);

    fileNameLineEdit = new QLineEdit();
    fileNameLineEdit->setText("");
    fileNameLineEdit->setFixedSize(400,20);
    gridLayout->addWidget(fileNameLineEdit, 1, 1, 1, 1);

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
void SaveView::configure()
{
#if DEBUG == 1
    std::cout<<"Save View: configure: configuring save view window's elements...."<<std::endl;
#endif

    mainLayout = new QVBoxLayout;
    mainLayout->addWidget(gridGroupBox);
    mainLayout->addWidget(buttonBox);
    setLayout(mainLayout);

    setWindowTitle(tr("Save"));
}

void SaveView::setBrowseFolderLineEditText (QString* _fp)
{
    this->browseFolderLineEdit->setText(_fp->append(""));
}

//QString* SaveView::getFileName()
//{
//    QString* fn = new QString( browseFolderLineEdit->text().append(fileNameLineEdit->text()));
//    return fn;
//}
