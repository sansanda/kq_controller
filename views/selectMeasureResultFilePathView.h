#ifndef SELECTMEASURERESULTFILEPATHVIEW_H
#define SELECTMEASURERESULTFILEPATHVIEW_H

#include "./views/View.h"
#include "./debugTools/debug.h"

#include<QGroupBox>
#include<QDialogButtonBox>
#include<QLineEdit>
#include<QFileDialog>
#include<QLabel>

class SelectMeasureResultFilePathView: public View
{
    Q_OBJECT

public:
    SelectMeasureResultFilePathView(QString* _name, QString* _message, QString* _launcherAction, QString* _fp);
    ~SelectMeasureResultFilePathView();

signals:
    void startMeasureSignal(QString* m);

private slots:
    void browsePressed();
    void selectMeasureResultFilePathActHandler();

private:

    QGroupBox           *gridGroupBox;
    QDialogButtonBox    *buttonBox;
    QVBoxLayout         *mainLayout;
    QGridLayout         *gridLayout;
    QPushButton         *browseButton;
    QLineEdit           *browseFolderLineEdit;
    QLineEdit           *fileNameLineEdit;
    QFileDialog         *fileDialog;
    QLabel              *fileNameLabel;

    void createActions();
    void createGridGroupBox();
    void createFileDialog();
    void configure();
    void createAcceptCancelButtonBox();
    void linkSignalsToViewController();
    void setViewController(QDialog *_vc);
//    void updateSetup();
    void fillFields();

public:
    void setBrowseFolderLineEditText (QString* fp);

};

#endif // SELECTMEASURERESULTFILEPATHVIEW_H
