#include "errorView.h"
#include "./views/errorView.h"


ErrorView::ErrorView(QString* _name, QString* _message, QString* _launcherAction): View(_name, _message, _launcherAction)
{
    setMessage(_message);
    createGridGroupBox();
    createAcceptButton();
    createActions();
    configure();
}
ErrorView::~ErrorView(){}

/**
 * @brief Initialize the viewController parameter and calls the linkSignalsToViewController function
 * @param QDialog parameter with the view controller parameter.
 * @return none
 */
void ErrorView::setViewController(QDialog *_vc){
    viewController = _vc;
    linkSignalsToViewController();
}

/**
 * @brief Links all the signals with destination to the View Controller
 * @param none
 * @return none
 */
void ErrorView::linkSignalsToViewController(){connect(button, SIGNAL(pressed()), viewController, SLOT(OkError()));}

void ErrorView::okErrorHandler(){
#if DEBUG == 1
    std::cout<<"Error View: okErrorHandler: emitting OK button pressed signal to View Controller..."<<std::endl;
#endif
    emit mySignal(getLauncherAction());
}

/**
 * @brief Creates a button to confirm the user has been informed about the failure.
 * @param none
 * @return none
 */
void ErrorView::createAcceptButton()
{
#if DEBUG == 1
    std::cout<<"Error View: createAcceptButton: creating accept button..."<<std::endl;
#endif
    button = new QPushButton("OK", this);
}

/**
 * @brief Create the mouse actions (not implemented)
 */
void ErrorView::createActions(){}

/**
 * @brief Creates a grid to organize the different elements in the error window.
 * @param none
 * @return none
 */
void ErrorView::createGridGroupBox()
{
#if DEBUG == 1
    std::cout<<"Error View: createGridGroupBox: creating and organizing error view window elements..."<<std::endl;
#endif

    gridGroupBox = new QGroupBox(tr(""));
    gridLayout = new QGridLayout;

    error_label = new QLabel(*getMessage());

    gridLayout->addWidget(error_label, 0, 0);
    //image_label = QLabel(this);
    //errorImage = new QPixmap("url")
    //image_label->setPixmap(*errorImage);
    //gridLayout->addWidget(image_label, 0, 0);

    gridLayout->setColumnStretch(1, 10);
    gridLayout->setColumnStretch(2, 10);
    gridLayout->setHorizontalSpacing(10);
    gridLayout->setVerticalSpacing(20);
    gridGroupBox->setLayout(gridLayout);
}

/**
 * @brief Configures the window setting up the layout.
 * @param none
 * @return none
 */
void ErrorView::configure()
{
#if DEBUG == 1
    std::cout<<"Error View: configure: configuring error view window..."<<std::endl;
#endif

    mainLayout = new QVBoxLayout;
    mainLayout->addWidget(gridGroupBox);
    mainLayout->addWidget(button);
    setLayout(mainLayout);

    setWindowTitle(tr("Error"));
}
