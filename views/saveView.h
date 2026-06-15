#ifndef SAVEVIEW_H
#define SAVEVIEW_H

#include "./views/View.h"
#include "./debugTools/debug.h"
#include "./models/measureSetup.h"

#include<QGroupBox>
#include<QDialogButtonBox>
#include<QLineEdit>
#include<QFileDialog>
#include<QLabel>

class SaveView: public View
{
    Q_OBJECT

public:
    SaveView(QString* _name, QString* _message, QString* _launcherAction);
    ~SaveView();

signals:
    void saveSetupAsSignal(QString* m);

private slots:

    void browsePressed();
    void saveSetupAsActHandler();

private:

    MeasureSetup        *s;

    QGroupBox           *gridGroupBox;
    QDialogButtonBox    *buttonBox;
    QVBoxLayout         *mainLayout;
    QGridLayout         *gridLayout;
    QPushButton         *browseButton;
    QLineEdit           *browseFolderLineEdit;
    QLineEdit           *fileNameLineEdit;
    QFileDialog         *fileDialog;
    QLabel              *fileNameLabel;
    QLabel              *folderLabel;

    void createActions();
    void createGridGroupBox();
    void createFileDialog();
    void configure();
    void createAcceptCancelButtonBox();
    void linkSignalsToViewController();
    void setViewController(QDialog *_vc);

public:
    void setBrowseFolderLineEditText (QString* fp);
    //QString* getFileName();

};

#endif // SAVEVIEW_H
