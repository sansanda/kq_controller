#ifndef OPENVIEW_H
#define OPENVIEW_H

#include "./views/View.h"
#include "./debugTools/debug.h"

#include<QGroupBox>
#include<QDialogButtonBox>
#include<QPushButton>
#include<QLineEdit>
#include<QFileDialog>
#include <QtWidgets>

class OpenView: public View
{
    Q_OBJECT

public:
    OpenView(QString* _name, QString* _message, QString* _launcherAction);
    ~OpenView();

signals:
    void mySignal(QString* m);

private slots:

    void browsePressed();
    void openSetupActHandler();

private:

    QGroupBox           *gridGroupBox;
    QDialogButtonBox    *buttonBox;
    QVBoxLayout         *mainLayout;
    QGridLayout         *gridLayout;
    QPushButton         *browseButton;
    QLineEdit           *browseFileLineEdit;
    QFileDialog         *fileDialog;

    void createActions();
    void createGridGroupBox();
    void createFileDialog();
    void configure();
    void createAcceptCancelButtonBox();
    void linkSignalsToViewController();
    void setViewController(QDialog *_vc);

public:
    void setBrowseFolderLineEditText (QString* fp);

};

#endif // OPENVIEW_H
