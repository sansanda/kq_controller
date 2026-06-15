#ifndef EXITVIEW_H
#define EXITVIEW_H

#include "./views/View.h"
#include "./debugTools/debug.h"

#include <QGroupBox>
#include <QDialogButtonBox>
#include <QLabel>


class ExitView: public View
{
    Q_OBJECT

public:
    ExitView(QString* _name, QString* _message, QString* _launcherAction);
    ~ExitView();

private:

    QGroupBox *gridGroupBox;
    QDialogButtonBox *buttonBox;
    QVBoxLayout *mainLayout;
    QGridLayout *gridLayout;
    QLabel *exitConfirmatio_label;

    //Menu Actions
    QAction *exitAction;
    QAction *cancelExitAction;

    void createMenu();
    void createActions();
    void createGridGroupBox();
    void configure();
    void createAcceptCancelButtonBox();
    void linkSignalsToViewController();
    void setViewController(QDialog *_vc);

};

#endif // EXITVIEW_H
