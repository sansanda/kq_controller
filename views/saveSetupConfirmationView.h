#ifndef SAVESETUPCONFIRMATIONVIEW_H
#define SAVESETUPCONFIRMATIONVIEW_H

#include "./views/View.h"
#include "./debugTools/debug.h"

#include <QFileDialog>
#include <QGroupBox>
#include <QDialogButtonBox>
#include <QLabel>

class SaveSetupConfirmationView: public View
{
    Q_OBJECT

public:
    SaveSetupConfirmationView(QString* _name, QString* _message, QString* _launcherAction);
    ~SaveSetupConfirmationView();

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

#endif // SAVESETUPCONFIRMATIONVIEW_H
