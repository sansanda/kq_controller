#ifndef OVERWRITEFILEVIEW_H
#define OVERWRITEFILEVIEW_H

#include "./views/View.h"
#include "./debugTools/debug.h"

#include <QGroupBox>
#include <QDialogButtonBox>
#include <QLabel>

class OverwriteFileView: public View
{
    Q_OBJECT

public:
    OverwriteFileView(QString* _name, QString* _message, QString* _launcherAction);
    ~OverwriteFileView();

private:

    QGroupBox        *gridGroupBox;
    QDialogButtonBox *buttonBox;
    QVBoxLayout      *mainLayout;
    QGridLayout      *gridLayout;
    QLabel           *overwriteConfirmatio_label;

    //Menu Actions
    QAction          *overwriteAction;
    QAction          *cancelOverwriteAction;

    void createGridGroupBox();
    void configure();
    void createAcceptCancelButtonBox();
    void linkSignalsToViewController();
    void setViewController(QDialog *_vc);

};

#endif // OVERWRITEFILEVIEW_H
