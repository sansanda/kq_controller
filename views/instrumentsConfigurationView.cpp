#include "instrumentsConfigurationView.h"

const int w = 1200;
const int h = 800;
const int posX = 0;
const int posY = 0;
const int configutationPanelWidth = 640;
const int configutationPanelHeight = 480;
const int configutationPanelPosX = 640;
const int configutationPanelPosY = 480;

InstrumentsConfigurationView::InstrumentsConfigurationView(QString* _name, QString* _message, QString* _launcherAction, MeasureSetup* _ms):View( _name, _message, _launcherAction)
{
    ms=_ms;
    createLoadDefSetupButtonBox();
    createAcceptCancelButtonBox();

    createMenu();
    createInfoLabel();
    createStatusBar();
    createActions();

    createGridGroupBox();
    createMouseAreas();
    fillFields(ms);
    configure();
}
InstrumentsConfigurationView::~InstrumentsConfigurationView(){}

/**
 * @brief Creates a menu in the window statusbar
 * @param none
 * @return none
 */
void InstrumentsConfigurationView::createMenu()
{
#if DEBUG == 1
    std::cout<<"Instruments Configuration View: createMenu: creating window's menu..."<<std::endl;
#endif

    //Menu bar appearence
    menuBar = new QMenuBar;
    menuBar->setMinimumWidth(w);
    menuBar->setStyleSheet("QMenuBar{ background: white; color: black; }");//Quitado: font: bold;

//    helpMenu = new QMenu(tr("&Help"), this);
//    helpMenu->setStyleSheet("QMenu{ background: white; color: black; border: 1px solid black; }");

//    menuBar->addMenu(helpMenu);
}

/**
 * @brief Creates a label in the selected menu (in this case it will be in the help menu)
 * @param none
 * @return none
 */
void InstrumentsConfigurationView::createInfoLabel()
{
    QLabel* infoLabel = new QLabel(tr("<i>Choose a menu option or right-click to invoke a context menu</i>"));
    infoLabel->setFrameStyle(QFrame::StyledPanel | QFrame::Sunken);
    infoLabel->setAlignment(Qt::AlignCenter);
    infoLabel->setStyleSheet("QLabel{ background-color: white; color: black; }");
}

/**
 * @brief Creates a status bar in the window where we will place the help menu.
 * @param none
 * @return none
 */
void InstrumentsConfigurationView::createStatusBar()
{
#if DEBUG == 1
    std::cout<<"Instruments Configuration View: createStatusBar: creating the window's status bar..."<<std::endl;
#endif

    QString message = tr("A context menu is available by right-clicking");
    statusBar = new QStatusBar;
    statusBar->showMessage(message);
}

/**
 * @brief Creates an action in the help menu, in this case, the info label.
 * @param none
 * @return none
 */
void InstrumentsConfigurationView::createActions()
{
//    info = helpMenu->addAction(tr("&Info"));
//    info->setStatusTip(tr("General info for instruments configuration"));
    info = menuBar->addAction(tr("&Info"));
}

/**
 * @brief Initialize the viewController parameter and calls the linkSignalsToViewController function
 * @param QDialog parameter with the view controller parameter.
 * @return none
 */
void InstrumentsConfigurationView::setViewController(QDialog *_vc)
{
    viewController = _vc;
    linkSignalsToViewController();
}

/**
 * @brief Links all the signals with destination to the View Controller
 * @param none
 * @return none
 */
void InstrumentsConfigurationView::linkSignalsToViewController()
{
    connect(buttonBox,              SIGNAL(accepted()),                         this,           SLOT(updateSetup()));
    connect(buttonBox,              SIGNAL(accepted()),                         viewController, SLOT(closeInfo()));
    connect(this,                   SIGNAL(updateSetupSignal(MeasureSetup*)),   viewController, SLOT(configureInstrumentsSetup(MeasureSetup*)));
    connect(buttonBox,              SIGNAL(rejected()),                         viewController, SLOT(cancelConfigureInstrumentsSetup()));
    connect(buttonBox,              SIGNAL(rejected()),                         viewController, SLOT(closeInfo()));
    connect(defaultSetupButtonBox,  SIGNAL(clicked()),                          viewController, SLOT(urNewSetup()));
    connect(defaultSetupButtonBox,  SIGNAL(clicked()),                          viewController, SLOT(urConfigureInstrumentsSetup()));
    connect(info,                   SIGNAL(triggered()),                        viewController, SLOT(urInfo()));
}

/**
 * @brief Creates a button to confirm or cancel the user's new instruments setup.
 * @param none
 * @return none
 */
void InstrumentsConfigurationView::createAcceptCancelButtonBox()
{
    buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
}

void InstrumentsConfigurationView::createLoadDefSetupButtonBox()
{
    defaultSetupButtonBox = new QPushButton();
    defaultSetupButtonBox->setText("Load Default Setup");
}

/**
 * @brief not implemented
 */
void InstrumentsConfigurationView::createMouseAreas(){}

/**
 * @brief Updates the instruments setup after the user's validation.
 * @param none
 * @return none
 */
void InstrumentsConfigurationView::updateSetup()
{
#if DEBUG == 1
    std::cout<<"Instruments Configuration View: updateSetup: updating setup with the parameter's values introduced by the user..."<<std::endl;
#endif

    QString instrumentsParametersValidationResult = validateInstrumentsParameters();

    if(instrumentsParametersValidationResult.isNull())
    {
        //DUT Reference
        ms->getInstrumentsSetup()->setDUTReference(DUTReferenceLE->text());

        //Keithley Params
        ms->getInstrumentsSetup()->getKeithley2410Setup()->setGPIBAddr(k2410GpibAddrLE->text().toInt());
        ms->getInstrumentsSetup()->getKeithley2410Setup()->setRearTerminalsSel(kSelectRearTerminalsCB->checkState());
        ms->getInstrumentsSetup()->getKeithley2410Setup()->setKeithleyReference(k2410ReferenceLE->text());
        ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleySource()->setStartVoltage(kStartVoltageLE->text().toDouble());
        ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleySource()->setStopVoltage(kStopVoltageLE->text().toDouble());
        ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleySource()->setNPoints(kNPointsLE->text().toInt());
        ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleySource()->setCompliance(kComplianceLE->text().toDouble());
        //ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleySource()->setSweepDelay(kSweepDelayLE->text().toInt());

        ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->setReadbackVoltage(kReadbackVoltageCB->checkState());
        ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->setVoltageName(kVoltageNameLE->text());
        ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->setMeasureCurrent(kMeasureCurrentCB->checkState());
        ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->setCurrentName(kCurrentNameLE->text());
        ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->setMeasurementRange(kMeasurementRangeCB->currentIndex());
        ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->setCollectTimestamps(kCollectTimestampsCB->checkState());
        ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->setIntegration(kIntegrationCB->currentIndex());
        ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->setFilterType(kFilterTypeCB->currentIndex());
        ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->setFilterCount(kFilterCountLE->text().toInt());


        //QuadTech Params
        ms->getInstrumentsSetup()->getQuadtech7600Setup()->setGPIBAddr(q7600GpibAddrLE->text().toInt());
        ms->getInstrumentsSetup()->getQuadtech7600Setup()->setQuadtechReference(q7600ReferenceLE->text());
        ms->getInstrumentsSetup()->getQuadtech7600Setup()->setPrimaryParameter(qPrimaryParamCB->currentIndex());
        ms->getInstrumentsSetup()->getQuadtech7600Setup()->setSecondaryParameter(qSecondaryParamCB->currentIndex());
        ms->getInstrumentsSetup()->getQuadtech7600Setup()->setFrequency(qFrequencyLE->text().toDouble());
//        ms->getInstrumentsSetup()->getQuadtech7600Setup()->setRangeHold(qRangeHoldSCB->currentIndex());
//        ms->getInstrumentsSetup()->getQuadtech7600Setup()->setRangeLocked(qRangeHoldCLE->text().toDouble());
        ms->getInstrumentsSetup()->getQuadtech7600Setup()->setDelayTime(qDelayLE->text().toInt());
        ms->getInstrumentsSetup()->getQuadtech7600Setup()->setVoltageAmplitude(qVoltageAmplitudeLE->text().toDouble());
        ms->getInstrumentsSetup()->getQuadtech7600Setup()->setDCVoltageBias(qDCVoltageBiasCB->currentIndex());
        ms->getInstrumentsSetup()->getQuadtech7600Setup()->setMeasureAccuracy(qMeasureAccuracyCB->currentIndex());
        ms->getInstrumentsSetup()->getQuadtech7600Setup()->setAverageMeasures(qAverageMeasuresLE->text().toInt());
        ms->getInstrumentsSetup()->getQuadtech7600Setup()->setStabilizationTime(qStabilizationTimeLE->text().toInt());

        //then emit signal with the new setup

        emit updateSetupSignal(ms);
    }else{

        QMessageBox msgBox;
        msgBox.setText(instrumentsParametersValidationResult);
        msgBox.exec();
        disconnect(info, SIGNAL(triggered()), viewController, SLOT(urInfo()));
        connect(   info, SIGNAL(triggered()), viewController, SLOT(urInfo()));
    }


}

/**
 * @brief Creates a grid to organize the different elements in the instruments configuration window.
 * @param none
 * @return none
 */
void InstrumentsConfigurationView::createGridGroupBox()
{
#if DEBUG == 1
    std::cout<<"Instruments Configuration View: createGridGroupBox: creating and organizing the window's elements..."<<std::endl;
#endif

    buttonGridGroupBox = new QGroupBox();
    buttonGridLayout = new QGridLayout();

    keithleyGridGroupBox = new QGroupBox(tr("Keithley 2410 Parameters"));
    keithleyGridLayout = new QGridLayout();
    kReferenceGridGroupBox = new QGroupBox();
    kReferenceGridLayout = new QGridLayout();
    kSourceGridGroupBox = new QGroupBox(tr("Source"));
    kSourceGridLayout = new QGridLayout();
    kMeasureGridGroupBox = new QGroupBox(tr("Measure"));
    kMeasureGridLayout = new QGridLayout();
    kRearTerminalsGridGroupBox = new QGroupBox(tr("In/out terminals"));
    kRearTerminalsGridLayout = new QGridLayout();

    quadtechGridGroupBox = new QGroupBox(tr("Quadtech 7600 Parameters"));
    quadtechGridLayout = new QGridLayout();
    qReferenceGridGroupBox = new QGroupBox();
    qReferenceGridLayout = new QGridLayout();
    qSourceGridGroupBox = new QGroupBox(tr("Source"));
    qSourceGridLayout = new QGridLayout();
    qMeasureGridGroupBox = new QGroupBox(tr("Measure"));
    qMeasureGridLayout = new QGridLayout();

    DUTReferenceGridGroupBox = new QGroupBox();
    DUTReferenceGridLayout = new QGridLayout();

    instrumentsGridGroupBox = new QGroupBox();
    instrumentsGridLayout = new QGridLayout();


    //Addr
    k2410GpibAddrLB = new QLabel("Keithley 2410 GPIB Addr");
    k2410GpibAddrLE = new QLineEdit("21");
    k2410GpibAddrLE->setFixedSize(150,20);
    QIntValidator *v = new QIntValidator(gpibAddr_minValue, gpibAddr_MaxValue);
    k2410GpibAddrLE->setValidator(v);

    q7600GpibAddrLB = new QLabel("Quadtech 7600 GPIB Addr");
    q7600GpibAddrLE = new QLineEdit("4");
    q7600GpibAddrLE->setFixedSize(150,20);
    QIntValidator *v2 = new QIntValidator(gpibAddr_minValue, gpibAddr_MaxValue);
    q7600GpibAddrLE->setValidator(v2);

    //References
    k2410ReferenceLB = new QLabel("Keithley 2410 Reference");
    k2410ReferenceLE = new QLineEdit("Keithley 2410 PWR 2410-4");
    k2410ReferenceLE->setFixedSize(150,20);

    q7600ReferenceLB = new QLabel("QuadTech 7600 Reference");
    q7600ReferenceLE = new QLineEdit("Quadtech 7600 2092164");
    q7600ReferenceLE->setFixedSize(150,20);

    DUTReferenceLB = new QLabel("DUT Reference");
    DUTReferenceLE = new QLineEdit("Reference");
    DUTReferenceLE->setFixedSize(150,20);

    //Keithley Param
    kStartVoltageLB = new QLabel("Start Voltage (V)");
    kStartVoltageLE = new QLineEdit("0.0");
    QDoubleValidator* vsv = new QDoubleValidator(k2410_StartValue_Min, k2410_StartValue_Max, doublePrecision);
    kStartVoltageLE->setValidator(vsv);

    kStopVoltageLB = new QLabel("Stop Voltage (V)");
    kStopVoltageLE = new QLineEdit("100");
    QDoubleValidator *vstp = new QDoubleValidator(k2410_StopVoltage_Min, k2410_StopVoltage_Max, doublePrecision);
    kStopVoltageLE->setValidator(vstp);

    kNPointsLB = new QLabel("nº Points");
    kNPointsLE = new QLineEdit("101");
    QIntValidator *points = new QIntValidator(k2410_nPoints_Min, k2410_nPoints_Max);
    kNPointsLE->setValidator(points);

    kSweepTypeLB = new QLabel("Sweep Type");
    kSweepTypeCB = new QComboBox();
    kSweepTypeCB->addItem("Linear");

    kComplianceLB = new QLabel("Compliance (A)");
    kComplianceLE = new QLineEdit("0.000001");
    QDoubleValidator *cmpl = new QDoubleValidator(k2410_Compliance_Min, k2410_Compliance_Max, doublePrecision);
    kComplianceLE->setValidator(cmpl);

//    kSweepDelayLB = new QLabel("Sweep Delay (s)");
//    kSweepDelayLE = new QLineEdit("0");
//    QDoubleValidator *swd = new QDoubleValidator(k2410_SweepDelay_Min, k2410_SweepDelay_Max, doublePrecision);
//    kSweepDelayLE->setValidator(swd);

    kReadbackVoltageLB = new QLabel("Readback Voltage");
    kReadbackVoltageCB = new QCheckBox();
    kReadbackVoltageCB->setChecked(false);

    kVoltageNameLB = new QLabel("Voltage Name");
    kVoltageNameLE = new QLineEdit("");

    kMeasureCurrentLB = new QLabel("Measure Current");
    kMeasureCurrentCB = new QCheckBox();
    kMeasureCurrentCB->setChecked(false);

    kCurrentNameLB = new QLabel("Current Name");
    kCurrentNameLE = new QLineEdit("");

    kMeasurementRangeLB = new QLabel("Measurement Range");
    kMeasurementRangeCB = new QComboBox();
    kMeasurementRangeCB->addItem("Auto");
    kMeasurementRangeCB->addItem("1 uA");
    kMeasurementRangeCB->addItem("10 uA");
    kMeasurementRangeCB->addItem("100 uA");
    kMeasurementRangeCB->addItem("1 mA");
    kMeasurementRangeCB->addItem("10 mA");
    kMeasurementRangeCB->addItem("20 mA");
    kMeasurementRangeCB->addItem("100 mA");
    kMeasurementRangeCB->addItem("1 A");

    kCollectTimestampsLB = new QLabel("Collect Timestamps");
    kCollectTimestampsCB = new QCheckBox();
    kCollectTimestampsCB->setChecked(false);

    kIntegrationLB = new QLabel("Integration (NPLCs)");
    kIntegrationCB = new QComboBox();
    kIntegrationCB->addItem("0.01");
    kIntegrationCB->addItem("0.1");
    kIntegrationCB->addItem("1");
    kIntegrationCB->addItem("10");

    kFilterTypeLB = new QLabel("Filter Type");
    kFilterTypeCB = new QComboBox();
    kFilterTypeCB->addItem("No Filter");
    kFilterTypeCB->addItem("Repeat");

    kFilterCountLB = new QLabel("Filter Count");
    kFilterCountLE = new QLineEdit("2");
    QIntValidator *fc = new QIntValidator(k2410_FilterCount_Min, k2410_FilterCount_Max);
    kFilterCountLE->setValidator(fc);

    kSelectRearTerminalsLB = new QLabel("Rear Terminals");
    kSelectRearTerminalsCB = new QCheckBox();
    kSelectRearTerminalsCB->setChecked(false);

    kReferenceGridLayout->addWidget(k2410GpibAddrLB,    0,0,1,1,Qt::AlignTop);
    kReferenceGridLayout->addWidget(k2410GpibAddrLE,    0,1,1,1,Qt::AlignTop);
    kReferenceGridLayout->addWidget(k2410ReferenceLB,   1,0,1,1,Qt::AlignTop);
    kReferenceGridLayout->addWidget(k2410ReferenceLE,   1,1,1,1,Qt::AlignTop);
    kSourceGridLayout->addWidget(kStartVoltageLB,       0,0,1,1,Qt::AlignTop);
    kSourceGridLayout->addWidget(kStartVoltageLE,       0,1,1,1,Qt::AlignTop);
    kSourceGridLayout->addWidget(kStopVoltageLB,        1,0,1,1,Qt::AlignTop);
    kSourceGridLayout->addWidget(kStopVoltageLE,        1,1,1,1,Qt::AlignTop);
    kSourceGridLayout->addWidget(kNPointsLB,            2,0,1,1,Qt::AlignTop);
    kSourceGridLayout->addWidget(kNPointsLE,            2,1,1,1,Qt::AlignTop);
    kSourceGridLayout->addWidget(kSweepTypeLB,          3,0,1,1,Qt::AlignTop);
    kSourceGridLayout->addWidget(kSweepTypeCB,          3,1,1,1,Qt::AlignTop);
    kSourceGridLayout->addWidget(kComplianceLB,         4,0,1,1,Qt::AlignTop);
    kSourceGridLayout->addWidget(kComplianceLE,         4,1,1,1,Qt::AlignTop);
    //kSourceGridLayout->addWidget(kSweepDelayLB,         5,0,1,1,Qt::AlignTop);
    //kSourceGridLayout->addWidget(kSweepDelayLE,         5,1,1,1,Qt::AlignTop);

    kMeasureGridLayout->addWidget(kReadbackVoltageLB,   1,0,1,1,Qt::AlignTop);
    kMeasureGridLayout->addWidget(kReadbackVoltageCB,   1,1,1,1,Qt::AlignTop);
    kMeasureGridLayout->addWidget(kVoltageNameLB,       0,2,1,1,Qt::AlignTop);
    kMeasureGridLayout->addWidget(kVoltageNameLE,       1,2,1,1,Qt::AlignTop);
    kMeasureGridLayout->addWidget(kMeasureCurrentLB,    3,0,1,1,Qt::AlignTop);
    kMeasureGridLayout->addWidget(kMeasureCurrentCB,    3,1,1,1,Qt::AlignTop);
    kMeasureGridLayout->addWidget(kCurrentNameLB,       2,2,1,1,Qt::AlignTop);
    kMeasureGridLayout->addWidget(kCurrentNameLE,       3,2,1,1,Qt::AlignTop);
    kMeasureGridLayout->addWidget(kMeasurementRangeLB,  4,0,1,1,Qt::AlignTop);
    kMeasureGridLayout->addWidget(kMeasurementRangeCB,  4,1,1,1,Qt::AlignTop);
    kMeasureGridLayout->addWidget(kCollectTimestampsLB, 4,2,1,1,Qt::AlignTop);
    kMeasureGridLayout->addWidget(kCollectTimestampsCB, 4,3,1,1,Qt::AlignTop);
    kMeasureGridLayout->addWidget(kIntegrationLB,       5,0,1,1,Qt::AlignTop);
    kMeasureGridLayout->addWidget(kIntegrationCB,       5,1,1,1,Qt::AlignTop);
    kMeasureGridLayout->addWidget(kFilterTypeLB,        6,0,1,1,Qt::AlignTop);
    kMeasureGridLayout->addWidget(kFilterTypeCB,        6,1,1,1,Qt::AlignTop);
    kMeasureGridLayout->addWidget(kFilterCountLB,       7,0,1,1,Qt::AlignTop);
    kMeasureGridLayout->addWidget(kFilterCountLE,       7,1,1,1,Qt::AlignTop);

    kRearTerminalsGridLayout->addWidget(kSelectRearTerminalsLB, 0,0,1,1, Qt::AlignTop);
    kRearTerminalsGridLayout->addWidget(kSelectRearTerminalsCB, 0,1,1,1, Qt::AlignTop);

    kReferenceGridLayout->setColumnStretch(1, 10);
    kReferenceGridLayout->setColumnStretch(2, 10);
    kReferenceGridLayout->setHorizontalSpacing(5);
    kReferenceGridLayout->setVerticalSpacing(10);
    kReferenceGridGroupBox->setLayout(kReferenceGridLayout);

    kSourceGridLayout->setColumnStretch(1, 10);
    kSourceGridLayout->setColumnStretch(2, 10);
    kSourceGridLayout->setColumnStretch(3, 10);
    kSourceGridLayout->setColumnStretch(4, 5);
    kSourceGridLayout->setHorizontalSpacing(5);
    kSourceGridLayout->setVerticalSpacing(10);
    kSourceGridGroupBox->setLayout(kSourceGridLayout);

    kMeasureGridLayout->setColumnStretch(1, 10);
    kMeasureGridLayout->setColumnStretch(2, 10);
    kMeasureGridLayout->setColumnStretch(3, 10);
    kMeasureGridLayout->setColumnStretch(4, 5);
    kMeasureGridLayout->setHorizontalSpacing(5);
    kMeasureGridLayout->setVerticalSpacing(10);
    kMeasureGridGroupBox->setLayout(kMeasureGridLayout);

    kRearTerminalsGridLayout->setColumnStretch(1, 10);
    kRearTerminalsGridLayout->setHorizontalSpacing(5);
    kRearTerminalsGridLayout->setVerticalSpacing(10);
    kRearTerminalsGridGroupBox->setLayout(kRearTerminalsGridLayout);

    //Quadtech Param
    qPrimaryParamLB = new QLabel("Primary Parameter");
    qPrimaryParamCB = new QComboBox();
    qPrimaryParamCB->addItem("Cs");
    qPrimaryParamCB->addItem("Cp");

    qSecondaryParamLB = new QLabel("Secondary Parameter");
    qSecondaryParamCB = new QComboBox();
    qSecondaryParamCB->addItem("None");
    qSecondaryParamCB->addItem("Rs");
    qSecondaryParamCB->addItem("Rp");

    qFrequencyLB = new QLabel("Frequency (Hz)");
    qFrequencyLE = new QLineEdit("500");
    QDoubleValidator *freq = new QDoubleValidator(q7600_Frequency_Min, q7600_Frequency_Max, 2);
    qFrequencyLE->setValidator(freq);

    qRangeHoldSLB = new QLabel("Range Hold");
    qRangeHoldSCB = new QComboBox();
    qRangeHoldSCB->addItem("Off");
    qRangeHoldSCB->addItem("On");

    qRangeHoldCLE = new QLineEdit();

    qDelayLB = new QLabel("Measure Delay (ms)");
    qDelayLE = new QLineEdit("0");
    QIntValidator *md = new QIntValidator(q7600_DelayTime_Min, q7600_DelayTime_Max);
    qDelayLE->setValidator(md);

    qACSignalLB = new QLabel("AC Signal");
    qACSignalCB = new QComboBox();
//    qACSignalCB->addItem("Current");
    qACSignalCB->addItem("Voltage");

//    qCurrentAmplitudeLB = new QLabel("Current Amplitude");
//    qCurrentAmplitudeLE = new QLineEdit("0.00025");
//    QDoubleValidator *ca = new QDoubleValidator(q7600_CurrentAmplitude_Min, q7600_CurrentAmplitude_Max, doublePrecision);
//    qCurrentAmplitudeLE->setValidator(ca);



    qVoltageAmplitudeLB = new QLabel("Voltage Amplitude (V)");
    qVoltageAmplitudeLE = new QLineEdit("0.5");
    QDoubleValidator *va = new QDoubleValidator(q7600_VoltageAmplitude_Min, q7600_VoltageAmplitude_Max, 3);
    qVoltageAmplitudeLE->setValidator(va);

    qDCVoltageBiasLB = new QLabel("DC Bias Voltage");
    qDCVoltageBiasCB = new QComboBox();
    qDCVoltageBiasCB->addItem("Off");
    qDCVoltageBiasCB->addItem("Internal");
    qDCVoltageBiasCB->addItem("External");

    qMeasureAccuracyLB = new QLabel("Measure Accuracy");
    qMeasureAccuracyCB = new QComboBox();
    qMeasureAccuracyCB->addItem("Fast");
    qMeasureAccuracyCB->addItem("Medium");
    qMeasureAccuracyCB->addItem("Slow");

    qAverageMeasuresLB = new QLabel("Measures to Average");
    qAverageMeasuresLE = new QLineEdit("8");
    QIntValidator *am = new QIntValidator(q7600_AverageMeasure_Min, q7600_AverageMeasure_Max);
    qAverageMeasuresLE->setValidator(am);

    qStabilizationTimeLB = new QLabel("Stabilization Time (s)");
    qStabilizationTimeLE = new QLineEdit("0");
    QIntValidator *st = new QIntValidator(q7600_StabilizationTime_Min, q7600_StabilizationTime_Max);
    qAverageMeasuresLE->setValidator(st);


//    qOpen =           new QPushButton("Open");
//    qShort =          new QPushButton("Short");
//    qQuickOpenShort = new QPushButton("Quick Open/Short");

    qReferenceGridLayout->addWidget(q7600GpibAddrLB,    0,0,1,1,Qt::AlignTop);
    qReferenceGridLayout->addWidget(q7600GpibAddrLE,    0,1,1,1,Qt::AlignTop);
    qReferenceGridLayout->addWidget(q7600ReferenceLB,   1,0,1,1,Qt::AlignTop);
    qReferenceGridLayout->addWidget(q7600ReferenceLE,   1,1,1,1,Qt::AlignTop);
    qSourceGridLayout->addWidget(qPrimaryParamLB,       1,0,1,1,Qt::AlignTop);
    qSourceGridLayout->addWidget(qPrimaryParamCB,       1,1,1,1,Qt::AlignTop);
    qSourceGridLayout->addWidget(qSecondaryParamLB,     2,0,1,1,Qt::AlignTop);
    qSourceGridLayout->addWidget(qSecondaryParamCB,     2,1,1,1,Qt::AlignTop);
    qSourceGridLayout->addWidget(qFrequencyLB,          3,0,1,1,Qt::AlignTop);
    qSourceGridLayout->addWidget(qFrequencyLE,          3,1,1,1,Qt::AlignTop);
//    qMeasureGridLayout->addWidget(qRangeHoldSLB,        4,0,1,1,Qt::AlignTop);
//    qMeasureGridLayout->addWidget(qRangeHoldSCB,        4,1,1,1,Qt::AlignTop);
//    qMeasureGridLayout->addWidget(qRangeHoldCLE,        4,2,1,1,Qt::AlignTop);
    qSourceGridLayout->addWidget(qACSignalLB,           5,0,1,1,Qt::AlignTop);
    qSourceGridLayout->addWidget(qACSignalCB,           5,1,1,1,Qt::AlignTop);
    qSourceGridLayout->addWidget(qVoltageAmplitudeLB,   6,0,1,1,Qt::AlignTop);
    qSourceGridLayout->addWidget(qVoltageAmplitudeLE,   6,1,1,1,Qt::AlignTop);
    qSourceGridLayout->addWidget(qDCVoltageBiasLB,        7,0,1,1,Qt::AlignTop);
    qSourceGridLayout->addWidget(qDCVoltageBiasCB,        7,1,1,1,Qt::AlignTop);

    qMeasureGridLayout->addWidget(qDelayLB,             8,0,1,1,Qt::AlignTop);
    qMeasureGridLayout->addWidget(qDelayLE,             8,1,1,1,Qt::AlignTop);
//    quadtechGridLayout->addWidget(qCurrentAmplitudeLB,  5,1,1,1,Qt::AlignTop);
//    quadtechGridLayout->addWidget(qCurrentAmplitudeLE,  6,1,1,1,Qt::AlignTop);

    qMeasureGridLayout->addWidget(qMeasureAccuracyLB,   9,0,1,1,Qt::AlignTop);
    qMeasureGridLayout->addWidget(qMeasureAccuracyCB,   9,1,1,1,Qt::AlignTop);
    qMeasureGridLayout->addWidget(qAverageMeasuresLB,   10,0,1,1,Qt::AlignTop);
    qMeasureGridLayout->addWidget(qAverageMeasuresLE,   10,1,1,1,Qt::AlignTop);
//    quadtechGridLayout->addWidget(qStabilizationTimeLB, 9,0,1,1,Qt::AlignTop);
//    quadtechGridLayout->addWidget(qStabilizationTimeLE, 9,1,1,1,Qt::AlignTop);
//    quadtechGridLayout->addWidget(qOpen,                10,0,1,1,Qt::AlignTop);
//    quadtechGridLayout->addWidget(qShort,               10,1,1,1,Qt::AlignTop);
//    quadtechGridLayout->addWidget(qQuickOpenShort,      11,1,1,1,Qt::AlignTop);

    qReferenceGridLayout->setColumnStretch(1, 10);
    qReferenceGridLayout->setColumnStretch(2, 10);
    qReferenceGridLayout->setHorizontalSpacing(5);
    qReferenceGridLayout->setVerticalSpacing(5);
    qReferenceGridGroupBox->setLayout(qReferenceGridLayout);

    qSourceGridLayout->setColumnStretch(1, 10);
    qSourceGridLayout->setColumnStretch(2, 10);
    qSourceGridLayout->setHorizontalSpacing(5);
    qSourceGridLayout->setVerticalSpacing(5);
    qSourceGridGroupBox->setLayout(qSourceGridLayout);

    qMeasureGridLayout->setColumnStretch(1, 10);
    qMeasureGridLayout->setColumnStretch(2, 10);
    qMeasureGridLayout->setHorizontalSpacing(5);
    qMeasureGridLayout->setVerticalSpacing(0);
    qMeasureGridGroupBox->setLayout(qMeasureGridLayout);
}

/**
 * @brief Configures the window setting up the layout.
 * @param none
 * @return none
 */
void InstrumentsConfigurationView::configure()
{
#if DEBUG == 1
    std::cout<<"Instruments Configuration View: configure: configuring window's elements..."<<std::endl;
#endif

    setWindowTitle("KQController");
    //setMinimumSize(w,h);
    //setMaximumSize(w,h);
    // frameSize();
    move(posX, posY);
    setWindowFlags(Qt::Window | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint | Qt::WindowCloseButtonHint);

    mainLayout = new QVBoxLayout;

//    keithleyGridLayout->addWidget(k2410GpibAddrLB,0,0,1,1);
//    keithleyGridLayout->addWidget(k2410GpibAddrLE,0,1,1,1);
//    keithleyGridLayout->addWidget(k2410ReferenceLB,1,0,1,1);
//    keithleyGridLayout->addWidget(k2410ReferenceLE,1,1,1,1);
    keithleyGridLayout->addWidget(kReferenceGridGroupBox,       0,0,1,1);
    keithleyGridLayout->addWidget(kSourceGridGroupBox,          1,0,1,1);
    keithleyGridLayout->addWidget(kMeasureGridGroupBox,         2,0,1,1);
    keithleyGridLayout->addWidget(kRearTerminalsGridGroupBox,   3,0,1,1);
    keithleyGridLayout->setVerticalSpacing(1);
    keithleyGridGroupBox->setLayout(keithleyGridLayout);

//    quadtechGridLayout->addWidget(q7600GpibAddrLB,      0,0,1,1);
//    quadtechGridLayout->addWidget(q7600GpibAddrLE,      0,1,1,1);
//    quadtechGridLayout->addWidget(q7600ReferenceLB,     1,0,1,1);
//    quadtechGridLayout->addWidget(q7600ReferenceLE,     1,1,1,1);
    quadtechGridLayout->addWidget(qReferenceGridGroupBox,0,0,1,1);
    quadtechGridLayout->addWidget(qSourceGridGroupBox,   1,0,1,1);
    quadtechGridLayout->addWidget(qMeasureGridGroupBox,  2,0,1,1);
    quadtechGridLayout->setVerticalSpacing(1);
    quadtechGridGroupBox->setLayout(quadtechGridLayout);

    DUTReferenceGridLayout->addWidget(DUTReferenceLB,0,0,1,1);
    DUTReferenceGridLayout->addWidget(DUTReferenceLE,0,1,1,1);
    DUTReferenceGridLayout->setColumnStretch(1, 10);
    DUTReferenceGridLayout->setColumnStretch(2, 10);
    DUTReferenceGridLayout->setHorizontalSpacing(5);
    DUTReferenceGridLayout->setVerticalSpacing(5);
    DUTReferenceGridGroupBox->setLayout(DUTReferenceGridLayout);

    instrumentsGridLayout->addWidget(DUTReferenceGridGroupBox,0,0,1,1);
    instrumentsGridLayout->addWidget(keithleyGridGroupBox,1,0,1,1);
    instrumentsGridLayout->addWidget(quadtechGridGroupBox,1,1,1,1);
    instrumentsGridGroupBox->setLayout(instrumentsGridLayout);

    buttonGridLayout->addWidget(defaultSetupButtonBox,0,0,1,1);
    buttonGridLayout->addWidget(buttonBox            ,0,1,1,1);
    buttonGridLayout->setHorizontalSpacing(30);
    buttonGridGroupBox->setLayout(buttonGridLayout);

    mainLayout->setMargin(0);
    mainLayout->setMenuBar(menuBar);

    mainLayout->addWidget(instrumentsGridGroupBox);
    //mainLayout->addWidget(buttonBox);
    mainLayout->addWidget(buttonGridGroupBox);


    setLayout(mainLayout);
}

/**
 * @brief Fills the parameters fields of the instruments setup with values introduced preiously.
 * @param MeasureSetup parameter with the previous values.
 * @return none
 */
void InstrumentsConfigurationView::fillFields(MeasureSetup *_ms)
{
#if DEBUG == 1
    std::cout<<"Instruments Configuration View: fillFields: filling the parameters with the last setup available..."<<std::endl;
#endif

    DUTReferenceLE->setText(_ms->getInstrumentsSetup()->getDUTReference());

    //Keithley Params
    k2410GpibAddrLE->setText(QString::number(_ms->getInstrumentsSetup()->getKeithley2410Setup()->gpibAddr));
    kSelectRearTerminalsCB->setChecked(_ms->getInstrumentsSetup()->getKeithley2410Setup()->getRearTerminalsSel());
    k2410ReferenceLE->setText(_ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyReference());
    kStartVoltageLE->setText(QString::number(_ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleySource()->getStartVoltage()));
    kStopVoltageLE->setText((QString::number(_ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleySource()->getStopVoltage())));
    kNPointsLE->setText(QString::number(_ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleySource()->getNPoints()));
    kComplianceLE->setText(QString::number(_ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleySource()->getCompliance()));
    //kSweepDelayLE->setText(QString::number(_ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleySource()->getSweepDelay()));
    kReadbackVoltageCB->setChecked(_ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getReadbackVoltage());
    kVoltageNameLE->setText(_ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getVoltageName());
    kMeasureCurrentCB->setChecked(_ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getMeasureCurrent());
    kCurrentNameLE->setText(_ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getCurrentName());
    kMeasurementRangeCB->setCurrentIndex(_ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getMeasurementRangeIndex());
    kCollectTimestampsCB->setChecked(_ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getCollectTimestamps());
    kIntegrationCB->setCurrentIndex(_ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getIntegration());
    kFilterTypeCB->setCurrentIndex(_ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getFilterType());
    kFilterCountLE->setText(QString::number(_ms->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getFilterCount()));


    //QuadTech Params
    q7600GpibAddrLE->setText(QString::number(_ms->getInstrumentsSetup()->getQuadtech7600Setup()->getGPIBAddr()));
    q7600ReferenceLE->setText(_ms->getInstrumentsSetup()->getQuadtech7600Setup()->getQuadtechReference());
    qPrimaryParamCB->setCurrentIndex(_ms->getInstrumentsSetup()->getQuadtech7600Setup()->getPrimaryParameter());
    qSecondaryParamCB->setCurrentIndex(_ms->getInstrumentsSetup()->getQuadtech7600Setup()->getSecondaryParameter());
    qFrequencyLE->setText(QString::number(_ms->getInstrumentsSetup()->getQuadtech7600Setup()->getFrequency()));
    qRangeHoldSCB->setCurrentIndex(_ms->getInstrumentsSetup()->getQuadtech7600Setup()->getRangeHold());
    qRangeHoldCLE->setText(QString::number(_ms->getInstrumentsSetup()->getQuadtech7600Setup()->getRangeLocked()));
    qDelayLE->setText(QString::number(_ms->getInstrumentsSetup()->getQuadtech7600Setup()->getDelayTime()));
    qVoltageAmplitudeLE->setText(QString::number(_ms->getInstrumentsSetup()->getQuadtech7600Setup()->getVoltageAmplitude()));
    qDCVoltageBiasCB->setCurrentIndex(_ms->getInstrumentsSetup()->getQuadtech7600Setup()->getDCVoltageBias());
    qMeasureAccuracyCB->setCurrentIndex(_ms->getInstrumentsSetup()->getQuadtech7600Setup()->getMeasureAccuracy());
    qAverageMeasuresLE->setText(QString::number(_ms->getInstrumentsSetup()->getQuadtech7600Setup()->getAverageMeasures()));
    qStabilizationTimeLE->setText(QString::number(_ms->getInstrumentsSetup()->getQuadtech7600Setup()->getStabilizationTime()));

}

QString InstrumentsConfigurationView::validateInstrumentsParameters()
{
#if DEBUG == 1
    std::cout<<"Instruments Configuration View: validateInstrumentsParameters: validating the introduced parameters are within the boundaries"<<std::endl;
#endif

    double startV  = kStartVoltageLE->text().toDouble();
    double stopV   = kStopVoltageLE->text().toDouble();
    double cmpl    = kComplianceLE->text().toDouble();
    //double delay   = kSweepDelayLE->text().toDouble();
    double freq    = qFrequencyLE->text().toDouble();
    double voltAmp = qVoltageAmplitudeLE->text().toDouble();
    int keithleyGPIBAddr = k2410GpibAddrLE->text().toInt();
    int quadtechGPIBAddr = q7600GpibAddrLE->text().toInt();
    int fcount           = kFilterCountLE->text().toDouble();
    int fenabled         = kFilterTypeCB->currentIndex();

    int rang = kMeasurementRangeCB->currentIndex();
    double cRang = 0;
    switch(rang){
    case INDEX_MR_AUTO:
        cRang = AUTO_MEASURE_RANGE_FLAG;
        break;
    case INDEX_MR_1A:
        cRang = 1;
        break;
    case INDEX_MR_100MA:
        cRang = 0.1;
        break;
    case INDEX_MR_20MA:
        cRang = 0.02;
        break;
    case INDEX_MR_10MA:
        cRang = 0.01;
        break;
    case INDEX_MR_1MA:
        cRang = 0.001;
        break;
    case INDEX_MR_100UA:
        cRang = 0.0001;
        break;
    case INDEX_MR_10UA:
        cRang = 0.00001;
        break;
    case INDEX_MR_1UA:
        cRang = 0.000001;
        break;
    }

    QString r = "";

    if(startV>k2410_StartValue_Max or startV<k2410_StartValue_Min)
    {
        r.append("Not valid value for Start Voltage. \n");
        r.append("Valid values are:\n");
        r.append("Min value: ").append(QString::number(k2410_StartValue_Min)).append("(V)").append("\n");
        r.append("Max value: ").append(QString::number(k2410_StartValue_Max)).append("(V)").append("\n");

        return r;
    }

    if(stopV>k2410_StopVoltage_Max or stopV<k2410_StopVoltage_Min)
    {
        r.append("Not valid value for Stop Voltage. \n");
        r.append("Valid values are:\n");
        r.append("Min value: ").append(QString::number(k2410_StopVoltage_Min)).append("(V)").append("\n");
        r.append("Max value: ").append(QString::number(k2410_StopVoltage_Max)).append("(V)").append("\n");

        return r;
    }

    if(cmpl>k2410_Compliance_Max or cmpl<k2410_Compliance_Min)
    {
        r.append("Not valid value for Compliance. \n");
        r.append("Valid values are:\n");
        r.append("Min value: ").append(QString::number(k2410_Compliance_Min)).append("(A)").append("\n");
        r.append("Max value: ").append(QString::number(k2410_Compliance_Max)).append("(A)").append("\n");

        return r;
    }

//    if(delay>k2410_SweepDelay_Max or delay<k2410_SweepDelay_Min)
//    {
//        r.append("Not valid value for Sweep Delay. \n");
//        r.append("Valid values are: \n");
//        r.append("Min Value: ").append(QString::number(k2410_SweepDelay_Min)).append("(s)").append("\n");
//        r.append("Max Value: ").append(QString::number(k2410_SweepDelay_Max)).append("(s)").append("\n");

//        return r;
//    }

    if(freq>q7600_Frequency_Max or freq<q7600_Frequency_Min)
    {
        r.append("Not valid value for Frequency. \n");
        r.append("Valid values are:\n");
        r.append("Min value: ").append(QString::number(q7600_Frequency_Min)).append("(Hz)").append("\n");
        r.append("Max value: ").append(QString::number(q7600_Frequency_Max)).append("(Hz)").append("\n");

        return r;
    }

    if(voltAmp>q7600_VoltageAmplitude_Max or voltAmp<q7600_VoltageAmplitude_Min)
    {
        r.append("Not valid value for QuadTech Voltage Amplitude. \n");
        r.append("Valid values are:\n");
        r.append("Min value: ").append(QString::number(q7600_VoltageAmplitude_Min)).append("(V)").append("\n");
        r.append("Max value: ").append(QString::number(q7600_VoltageAmplitude_Max)).append("(V)").append("\n");

        return r;
    }

    if(cmpl>cRang)
    {
        r.append("Not a valid combination of Current Measure Range and Current Compliance.\n");
        r.append("Remember, current compliance must be \n");
        r.append("within Current Measure Range boundaries");

        return r;
    }

    if(keithleyGPIBAddr == 0 or quadtechGPIBAddr == 0)
    {
        r.append("Invalid GPIB address assignment.\n");
        r.append("0 value for GPIB address is forbidden.\n");
        r.append("Be sure the introduced address correspond with each instrument.");

        return r;
    }

    if(keithleyGPIBAddr == quadtechGPIBAddr)
    {
        r.append("Invalid GPIB address assignment.\n");
        r.append("The instruments are sharing the same GPIB address.\n");
        r.append("Be sure the introduced address is correct.");

        return r;
    }

    if(quadtechGPIBAddr > 15)
    {
        r.append("Invalid QuadTech 7600 GPIB address assignment.\n");
        r.append("QuadTech valid GPIB address are from 1 up to 15.\n");
        r.append("Please, check your setup and introduce a new valid GPIB address \n");
        r.append("for QuadTech 7600.");

        return r;
    }

    if(fcount == 0 && fenabled == 1)
    {
        r.append("Invalid filter count value.\n");
        r.append("0 is not a valid value. The allowed range is: \n");
        r.append("Min value: ").append(QString::number(k2410_FilterCount_Min)).append("\n");
        r.append("Max value: ").append(QString::number(k2410_FilterCount_Max)).append("\n");
        return r;
    }
    return NULL;

}
