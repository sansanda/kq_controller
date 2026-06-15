#ifndef INSTRUMENTSCONFIGURATIONVIEW_H
#define INSTRUMENTSCONFIGURATIONVIEW_H

#include <QMenuBar>
#include <QMenu>
#include <QLabel>
#include <QStatusBar>
#include <QProgressDialog>
#include <QtWidgets>
#include <QValidator>
#include <QApplication>

#include "./views/View.h"
#include "./models/measureSetup.h"
#include "./models/ValidInstrumentsParameters.h"
#include "./models/mathematics.h"
#include "./models/measure/myDoubleValidator.h"
#include "./debugTools/debug.h"
#include "./views/infoView.h"

class InstrumentsConfigurationView: public View
{
    Q_OBJECT

public:
    InstrumentsConfigurationView(QString* _name, QString* _message, QString* _launcherAction, MeasureSetup* _ms = 0);
    ~InstrumentsConfigurationView();

signals:

    void updateSetupSignal(MeasureSetup* _ms);

private slots:
    void updateSetup();

protected:

private:

    QDialogButtonBox*   buttonBox;
    QPushButton*        defaultSetupButtonBox;
    QVBoxLayout*        mainLayout;

    QGroupBox*          buttonGridGroupBox;
    QGridLayout*        buttonGridLayout;

    QGroupBox*          DUTReferenceGridGroupBox;
    QGridLayout*        DUTReferenceGridLayout;

    QGroupBox*          keithleyGridGroupBox;
    QGridLayout*        keithleyGridLayout;
    QGroupBox*          kReferenceGridGroupBox;
    QGridLayout*        kReferenceGridLayout;
    QGroupBox*          kSourceGridGroupBox;
    QGridLayout*        kSourceGridLayout;
    QGroupBox*          kMeasureGridGroupBox;
    QGridLayout*        kMeasureGridLayout;
    QGroupBox*          kRearTerminalsGridGroupBox;
    QGridLayout*        kRearTerminalsGridLayout;

    QGroupBox*          instrumentsGridGroupBox;
    QGridLayout*        instrumentsGridLayout;

    QGroupBox*          quadtechGridGroupBox;
    QGridLayout*        quadtechGridLayout;
    QGroupBox*          qReferenceGridGroupBox;
    QGridLayout*        qReferenceGridLayout;
    QGroupBox*          qSourceGridGroupBox;
    QGridLayout*        qSourceGridLayout;
    QGroupBox*          qMeasureGridGroupBox;
    QGridLayout*        qMeasureGridLayout;

    //Addr
    QLabel*             k2410GpibAddrLB;
    QLineEdit*          k2410GpibAddrLE;
    QLabel*             q7600GpibAddrLB;
    QLineEdit*          q7600GpibAddrLE;

    //References
    QLabel*             k2410ReferenceLB;
    QLineEdit*          k2410ReferenceLE;
    QLabel*             q7600ReferenceLB;
    QLineEdit*          q7600ReferenceLE;
    QLabel*             DUTReferenceLB;
    QLineEdit*          DUTReferenceLE;

    //k2410 Params
    QLabel*             kStartVoltageLB;
    QLineEdit*          kStartVoltageLE;
    QLabel*             kStopVoltageLB;
    QLineEdit*          kStopVoltageLE;
    QLabel*             kNPointsLB;
    QLineEdit*          kNPointsLE;
    QLabel*             kSweepTypeLB;
    QComboBox*          kSweepTypeCB;
    QLabel*             kComplianceLB;
    QLineEdit*          kComplianceLE;
//    QLabel*             kSweepDelayLB;
//    QLineEdit*          kSweepDelayLE;
    QLabel*             kReadbackVoltageLB;
    QCheckBox*          kReadbackVoltageCB;
    QLabel*             kVoltageNameLB;
    QLineEdit*          kVoltageNameLE;
    QLabel*             kMeasureCurrentLB;
    QCheckBox*          kMeasureCurrentCB;
    QLabel*             kCurrentNameLB;
    QLineEdit*          kCurrentNameLE;
    QLabel*             kMeasurementRangeLB;
    QComboBox*          kMeasurementRangeCB;
    QLabel*             kCollectTimestampsLB;
    QCheckBox*          kCollectTimestampsCB;
    QLabel*             kIntegrationLB;
    QComboBox*          kIntegrationCB;
    QLabel*             kFilterTypeLB;
    QComboBox*          kFilterTypeCB;
    QLabel*             kFilterCountLB;
    QLineEdit*          kFilterCountLE;
    QCheckBox*          kSelectRearTerminalsCB;
    QLabel*             kSelectRearTerminalsLB;

    //Q7600 Params
    QLabel*             qPrimaryParamLB;
    QComboBox*          qPrimaryParamCB;
    QLabel*             qSecondaryParamLB;
    QComboBox*          qSecondaryParamCB;
    QLabel*             qFrequencyLB;
    QLineEdit*          qFrequencyLE;
    QLabel*             qRangeHoldSLB;
    QComboBox*          qRangeHoldSCB;
    QLabel*             qRangeHoldCLB;
    QLineEdit*          qRangeHoldCLE;
    QLabel*             qDelayLB;
    QLineEdit*          qDelayLE;
    QLabel*             qACSignalLB;
    QComboBox*          qACSignalCB;
//    QLabel*             qCurrentAmplitudeLB;
//    QLineEdit*          qCurrentAmplitudeLE;
    QLabel*             qVoltageAmplitudeLB;
    QLineEdit*          qVoltageAmplitudeLE;
    QLabel*             qMeasureAccuracyLB;
    QComboBox*          qMeasureAccuracyCB;
    QLabel*             qDCVoltageBiasLB;
    QComboBox*          qDCVoltageBiasCB;
    QLabel*             qAverageMeasuresLB;
    QLineEdit*          qAverageMeasuresLE;
    QLabel*             qStabilizationTimeLB;
    QLineEdit*          qStabilizationTimeLE;
//    QPushButton*        qOpen;
//    QPushButton*        qShort;
//    QPushButton*        qQuickOpenShort;

    QStatusBar*         statusBar;

    QMenuBar*           menuBar;
    //QMenu*              helpMenu;
    QAction*            info;



    MeasureSetup*       ms;



    void configure();

    void createMenu();
    void createStatusBar();
    void createActions();
    void createInfoLabel();

    void createMouseAreas();
    void linkSignalsToViewController();
    void setViewController(QDialog *_vc);
    void createAcceptCancelButtonBox();
    void createTabs();
    void addTabs();
    void createGridGroupBox();
    void fillFields(MeasureSetup* _ms);

    QString validateInstrumentsParameters();

    void createLoadDefSetupButtonBox();

};

#endif // INSTRUMENTSCONFIGURATIONVIEW_H
