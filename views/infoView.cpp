#include "infoView.h"

const int w = 1100;
const int h = 980;
const int posX = 0;
const int posY = 0;
const int configutationPanelWidth = 640;
const int configutationPanelHeight = 480;
const int configutationPanelPosX = 640;
const int configutationPanelPosY = 480;


InfoView::InfoView(QString* _name, QString* _message, QString* _launcherAction):View(_name, _message, _launcherAction)
{
    createAcceptButtonBox();
    createInfoLabel();
    configure();
    //connect(buttonBox, SIGNAL(accepted()), this, SLOT(close()));

}
InfoView::~InfoView(){}

void InfoView::setViewController(QDialog* _vc)
{
    vc = _vc;
    linkSignalsToViewController();
}

void InfoView::linkSignalsToViewController()
{
    connect(buttonBox, SIGNAL(accepted()), vc, SLOT(closeInfo()));
}

/**
 * @brief Creates an information label to help the user with the valid values for the instruments setup parameters
 * @param none
 * @return none
 */
void InfoView::createInfoLabel()
{
#if DEBUG == 1
    std::cout<<"Info View: createInfoLabel: creating information text..."<<std::endl;
#endif

    QString infoLabelText = "";
    infoLabelText.append("\n");
    infoLabelText.append("General information about instruments configuration: \n");
    infoLabelText.append("In the instruments configuration view we can change source and measure parameters for Keithley2410 and Quadtech7600 instruments. \n");
    infoLabelText.append("Below it is shown the valid range for the different parameters. \n");
    infoLabelText.append("\n");

    infoLabelText.append("--> KEITHLEY SOURCE \n");
    infoLabelText.append("\n");
    infoLabelText.append("- Start Voltage: \n");
    infoLabelText.append("Value in Volts; Range: 0 to 800 Volts, maximum two decimals (from the second decimal the value will be ignored). \n");
    infoLabelText.append("\n");
    infoLabelText.append("- Stop Voltage: \n");
    infoLabelText.append("Value in Volts; Range: 0 to 800 Volts, maximum two decimals (from the second decimal the value will be ignored). \n ");
    infoLabelText.append("\n");
    infoLabelText.append("- nº Points: \n");
    infoLabelText.append("dimensionless; Range: 1 to 1001; number of measures to be taken. \n");
    infoLabelText.append("\n");
    infoLabelText.append("- Sweep Type: In this version is only available linear sweep. \n");
    infoLabelText.append("\n");
    infoLabelText.append("- Compliance: \n");
    infoLabelText.append("Value in amperes; Range: 1e-06 A to 1.05 A.\n");
    infoLabelText.append("\n");
//    infoLabelText.append("- Sweep Delay: \n");
//    infoLabelText.append("Value in miliseconds; Range: 0 to 1e+06. \n");
//    infoLabelText.append("\n");

    infoLabelText.append("--> KEITHLEY MEASURE \n");
    infoLabelText.append("\n");
    infoLabelText.append("- Readback Voltage: Reading of the applied voltage.\n");
    infoLabelText.append("\n");
    infoLabelText.append("- Measure Current: Reading of the current. \n");
    infoLabelText.append("\n");
    infoLabelText.append("- Measurement Range: Measure range for the current measure. \n");
    infoLabelText.append("\n");
    infoLabelText.append("- Collect Timestamps: Returns a relative timestamps with each test indicating the elapsed time since the first reading. \n");
    infoLabelText.append("\n");
    infoLabelText.append("- Integration: Number of power cicles.\n");
    infoLabelText.append("1 NPLC integrate signal over 16.67 ms and 0.1 NPLCs integrate over 1.67 ms. Integrating over an integer number of cicles improves noise performance by rejecting noise from \n");
    infoLabelText.append("the power line, but each measurement takes longer.\n");
    infoLabelText.append("\n");
    infoLabelText.append("- Filter Type: \n");
    infoLabelText.append("Decrase noise averaging multiple measurements and return this average. Lowers noise but takes longer. With repeat filter a number of measurements and the avergae is returned.\n");
    infoLabelText.append("\n");
    infoLabelText.append("- Filter Count: Number of readings in the filter. Only if filter is set to repeat. Range: 2 to 100.\n");
    infoLabelText.append("\n");

    infoLabelText.append("--> QUADTECH SOURCE\n");
    infoLabelText.append("\n");
    infoLabelText.append("- Primary Parameter: specify the circuit primary element, only available series or parallel capacitance. \n");
    infoLabelText.append("\n");
    infoLabelText.append("- Secondary Parameter: specify the circuit secondary parameter, only available series or parallel resistance or no element.\n");
    infoLabelText.append("\n");
    infoLabelText.append("--> QUADTECH MEASURE\n");
    infoLabelText.append("\n");
    infoLabelText.append("- Frequency: \n");
    infoLabelText.append("Value in Hertz; Range: 10 to 2e+06.\n");
    infoLabelText.append("\n");
    infoLabelText.append("- Measure Delay: \n");
    infoLabelText.append("Value in miliseconds; Range: 0 to 2147483647. \n");
    infoLabelText.append("\n");
    infoLabelText.append("- AC Signal: Only available voltage signal mode. \n");
    infoLabelText.append("\n");
    infoLabelText.append("- Voltage Amplitude: \n");
    infoLabelText.append("Value in Voltage; Range: 0.02 to 5. Amplitude of the AC voltage signal. \n");
    infoLabelText.append("\n");
    infoLabelText.append("- Measure Accuracy: There is a tradeoff of measurement speed vs accuracy. The meter will make a more precise and accurate measurement at a slower rate. \n");
    infoLabelText.append("Fast: Measurement time of 40 ms (or one frequency cycle, whichever is longer), nominal accuracy of 0.5% (25 meas/sec).\n");
    infoLabelText.append("Medium: Measurement time is 125 ms, nominal accuracy of 0.25% (8 meas/sec). \n");
    infoLabelText.append("Slow: Measurement time is 1 sec, nominal accuracy of 0.05% (1 meas/sec).\n");
    infoLabelText.append("NOTE: Measurement times may be longer depending on frequency and other test conditions. One complete cycle of stimulus voltage is required for measurement. \n");
    infoLabelText.append("\n");
    infoLabelText.append("- Measures to Average: \n");
    infoLabelText.append("Dimensionless; Range: 1 to 1000. Displays a value as a result of the average of the number of measurements selected. \n");


    infoLabel = new QLabel(infoLabelText);
    infoLabel->setStyleSheet("QLabel{background-color: white; color: black}");
}

/**
 * @brief Creates a button to confirm the user has been informed.
 * @param none
 * @return none
 */
void InfoView::createAcceptButtonBox()
{
    buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok);
}

/**
 * @brief Configures the window setting up the layout.
 * @param none
 * @return none
 */
void InfoView::configure()
{
#if DEBUG == 1
    std::cout<<"Info View: configure: configuring info view window..."<<std::endl;
#endif

    const QString title = "KQController: How to configure the instruments";

    //Fix the size and the position of the mainwindow
    setWindowTitle(title);
    move(posX,posY);
    setWindowFlags(Qt::Window | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint);

    mainlayout = new QVBoxLayout;
    mainlayout->setMargin(0);
    mainlayout->addWidget(infoLabel);
    mainlayout->addWidget(buttonBox);
    setLayout(mainlayout);
}
