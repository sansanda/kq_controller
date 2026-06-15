#include "measureProgressView.h"
#include <QtWidgets>

const int w = 300;
const int h = 150;
const int posX = 200;
const int posY = 200;
const int t = 100;

MeasureProgressView::MeasureProgressView(QString* _name, QString* _message, QString* _launcherAction):View(_name,_message,_launcherAction)
{
    createGridGroupBox();
    createTimerAndStartIt();
    createAcceptButton();
    createActions();
    configure();
}

MeasureProgressView::~MeasureProgressView(){}

/**
 * @brief Initialize the viewController parameter and calls the linkSignalsToViewController function
 * @param QDialog parameter with the view controller parameter.
 * @return none
 */
void MeasureProgressView::setViewController(QDialog *_vc)
{
    viewController = _vc;
    linkSignalsToViewController();
}

/**
 * @brief Links all the signals with destination to the View Controller
 * @param none
 * @return none
 */
void MeasureProgressView::linkSignalsToViewController()
{
    //connect(button          , SIGNAL(pressed())           , viewController  , SLOT(cancelMeasure()),            Qt::DirectConnection);
    connect(button          , SIGNAL(pressed())           , viewController  , SLOT(relaunchMeasureProgress()),   Qt::DirectConnection);
    connect(viewController  , SIGNAL(stopTimerSignal())   , this            , SLOT(stopTimer()),                Qt::DirectConnection);
}

/**
 * @brief Creates a timer to move the progressbar
 * @param none
 * @return none
 */
void MeasureProgressView::createTimerAndStartIt()
{
#if DEBUG == 1
    std::cout<<"Measure Progress View: createTimerAndStartIt: creatin progress bar's timer...."<<std::endl;
#endif

    counter = 0;
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(updateProgressBar()));
    timer->start(t);

}

/**
 * @brief Creates a button in case the user wants to stop the measure process.
 * @param none
 * @return none
 */
void MeasureProgressView::createAcceptButton(){button = new QPushButton("Cancel Measure",this);}

/**
 * @brief MeasureProgressView::createActions not implemented
 */
void MeasureProgressView::createActions(){}

/**
 * @brief Creates a grid to organize the different elements in the measure progress window.
 * @param none
 * @return none
 */
void MeasureProgressView::createGridGroupBox()
{
#if DEBUG == 1
    std::cout<<"Measure Progress View: createGridGroupBox: creating the measure progress view window's elements...."<<std::endl;
#endif

    gridGroupBox = new QGroupBox(tr(""));
    gridLayout = new QGridLayout;

    measureProgress_label = new QLabel(*getMessage());
    measureProgress_label->setFixedSize(w-(w*0.20),h-(h*0.90));
    gridLayout->addWidget(measureProgress_label, 0, 0, 1, 1);

//    image_label = new QLabel(this);
//    measureProgressImage = new QPixmap ("../sasmit/images/feedbackViewIcon_50x50.png");
//    image_label->setPixmap(*measureProgressImage);
//    gridLayout->addWidget(image_label, 0, 0);

    pb = new QProgressBar();
    pb->setMinimum(0);
    pb->setMaximum(100);
    pb->setFixedSize(w-(w*0.20),h-(h*0.90));
    pb->setTextVisible(false);

    gridLayout->addWidget(pb, 1, 0,Qt::AlignCenter);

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
void MeasureProgressView::configure()
{
#if DEBUG == 1
    std::cout<<"Measure Progress View: configure: configuring measure progres view window's elements"<<std::endl;
#endif

    mainLayout = new QVBoxLayout;
    mainLayout->addWidget(gridGroupBox);
    mainLayout->addWidget(button);
    setLayout(mainLayout);

    setWindowTitle(tr("Measure Progress"));
    setMinimumSize(w, h);
    setMaximumSize(w, h);
    move(posX,posY);
}

//SLOTS
/**
 * @brief Slot to update the progressbar view
 * @param none
 * @return none
 */
void MeasureProgressView::updateProgressBar()
{
#if DEBUG == 1
    std::cout<<"Measure Progress View: updateProgressBar: updtates progress bar accordingly to the timer"<<std::endl;
#endif
    if(counter <= 100)
    {
        counter++;
        this->pb->setValue(counter);
    }
    else
    {
        counter=0;
    }
}

void MeasureProgressView::closeEvent(QCloseEvent *){

    std::cout<<"***************************************************************************"<<std::endl;
    std::cout<<"***************************************************************************"<<std::endl;
    std::cout<<"***************************************************************************"<<std::endl;
    std::cout<<"***************************************************************************"<<std::endl;
    std::cout<<"***************************************************************************"<<std::endl;
    std::cout<<"***************************************************************************"<<std::endl;
    std::cout<<"***************************************************************************"<<std::endl;
    std::cout<<"***************************************************************************"<<std::endl;
    std::cout<<"***************************************************************************"<<std::endl;
    std::cout<<"***************************************************************************"<<std::endl;
    std::cout<<"***************************************************************************"<<std::endl;

    timer->stop();
    timer = NULL;



}
