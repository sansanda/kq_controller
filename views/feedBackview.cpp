#include "feedBackview.h"
#include <QtWidgets>

FeedbackView::FeedbackView(QString* _name, QString* _message, QString* _launcherAction):View(_name,_message,_launcherAction)
{
    createGridGroupBox();
    createAcceptButton();
    createActions();
    configure();
}
FeedbackView::~FeedbackView(){}

/**
 * @brief Initialize the viewController parameter and calls the linkSignalsToViewController function
 * @param QDialog parameter with the view controller parameter.
 * @return none
 */
void FeedbackView::setViewController(QDialog *_vc)
{
    viewController = _vc;
    linkSignalsToViewController();
}

/**
 * @brief Links all the signals with destination to the View Controller
 * @param none
 * @return none
 */
void FeedbackView::linkSignalsToViewController(){connect(button,  SIGNAL(pressed())  , viewController, SLOT(OkFeedback()));}

/**
 * @brief Feedback Handler for different situations.
 * @param none
 * @return none
 */
void FeedbackView::okFeedbackHandler()
{
#if DEBUG == 1
    std::cout<<"Feedback View: okFeedbackHandler: emiting OK button pressed signal to View Controller..."<<std::endl;
#endif
    emit mySignal(getLauncherAction());
}

/**
 * @brief Creates a button to confirm the user is awared of the feedback.
 * @param none
 * @return none
 */
void FeedbackView::createAcceptButton(){button = new QPushButton("OK",this);}

/**
 * @brief not implemented.
 */
void FeedbackView::createActions(){}

/**
 * @brief Creates a grid to organize the different elements in the feedback window.
 * @param none
 * @return none
 */
void FeedbackView::createGridGroupBox()
{
#if DEBUG == 1
    std::cout<<"FeedbackView: createGridGroupBox: creating and organizing feedback view window's elements"<<std::endl;
#endif

    gridGroupBox = new QGroupBox(tr(""));
    gridLayout = new QGridLayout;

    feedback_label = new QLabel(*getMessage());

    gridLayout->addWidget(feedback_label, 0, 1);
//    image_label = new QLabel(this);
//    feedbackImage = new QPixmap ("../sasmit/images/feedbackViewIcon_50x50.png");
//    image_label->setPixmap(*feedbackImage);
//    gridLayout->addWidget(image_label, 0, 0);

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
void FeedbackView::configure()
{
#if DEBUG == 1
    std::cout<<"Feedback View: configure: configuring feedback view window..."<<std::endl;
#endif

    mainLayout = new QVBoxLayout;
    mainLayout->addWidget(gridGroupBox);
    mainLayout->addWidget(button);
    setLayout(mainLayout);

    setWindowTitle(tr("Feedback View"));
}
