#include "aboutView.h"

const int w = 400;
const int h = 300;
const int posX = 400;
const int posY = 200;
const int configutationPanelWidth = 640;
const int configutationPanelHeight = 480;
const int configutationPanelPosX = 640;
const int configutationPanelPosY = 480;


AboutView::AboutView(QString* _name, QString* _message, QString* _launcherAction):View(_name,_message,_launcherAction)
{
    createAcceptButtonBox();
    createInfoLabel();
    configure();
}
AboutView::~AboutView(){}

/**
 * @brief Initialize the viewController parameter and calls the linkSignalsToViewController function
 * @param QDialog parameter with the view controller parameter.
 * @return none
 */
void AboutView::setViewController(QDialog *_vc){
    viewController = _vc;
    linkSignalsToViewController();
}

/**
 * @brief Links all the signals with destination to the View Controller
 * @param none
 * @return none
 */
void AboutView::linkSignalsToViewController(){
    connect(buttonBox,  SIGNAL(accepted())  , viewController, SLOT(aboutOK()));
}

/**
 * @brief Creates an information label of the KQController to show to the user.
 * @param none
 * @return none
 */
void AboutView::createInfoLabel()
{
#if DEBUG == 1
    std::cout<<"About View: createInfoLabel: creating label text..."<<std::endl;
#endif

    QString infoLabelText = "";
    infoLabelText.append("About \n");
    infoLabelText.append("\n");
    infoLabelText.append("This software has been developed by Eric Cereceda and David Sánchez for \n");
    infoLabelText.append("Power Devices Group of IMB-CNM under Xavier Jordà demands.\n");
    infoLabelText.append("\n");
    infoLabelText.append("This software uses Qt Creator 3.2.1 (opensource) as a developing platform.\n");
    infoLabelText.append("Based on Qt 5.3.2 (MSVC 2010, 32 bit)\n");
    infoLabelText.append("\n");
    infoLabelText.append("This program also uses the next libraries for running:\n");
    infoLabelText.append("GPIB Libraries for interfacing ADLINK USB-GPIB and NI GPIB interfaces.\n");
    infoLabelText.append("\n");
    infoLabelText.append("\n");
    infoLabelText.append("IMB-CNM, campus UAB, 08913 Bellaterra, Barcelona, Spain\n");
    infoLabelText.append("27/10/2016\n");


    infoLabel = new QLabel(infoLabelText);
}

/**
 * @brief Creates a button to confirm the user has read the information label.
 * @param none
 * @return none
 */
void AboutView::createAcceptButtonBox()
{
#if DEBUG == 1
    std::cout<<"About View: createAcceptButtonBox: "<<std::endl;
#endif
    buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok);
}

/**
 * @brief Configure the About window. Sets the button box, the info label and stablish the
 *        window size.
 * @param none
 * @return none
 */
void AboutView::configure()
{
#if DEBUG == 1
    std::cout<<"About View: configure: configuring about view window..."<<std::endl;
#endif

    const QString title = "KQController About";

    //Fix the size and the position of the mainwindow
    setWindowTitle(title);
    setMinimumSize(w, h);
    setMaximumSize(w, h);
    move(posX,posY);
    setWindowFlags(Qt::Window | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint);

    mainlayout = new QVBoxLayout;
    mainlayout->setMargin(0);
    mainlayout->addWidget(infoLabel);
    mainlayout->addWidget(buttonBox);
    setLayout(mainlayout);
}
