#ifndef INFOVIEW_H
#define INFOVIEW_H

#include "./views/View.h"
#include "./debugTools/debug.h"

#include <QLabel>
#include <QtWidgets>
#include <QCloseEvent>

class InfoView: public View
{
    Q_OBJECT

public:
    InfoView(QString* _name, QString* _message, QString* _launcherAction);
    ~InfoView();

private:

    QDialog*            vc;

    QDialogButtonBox*   buttonBox;
    QVBoxLayout*        mainlayout;
    QLabel*             infoLabel;

    void configure();
    void createInfoLabel();
    void createAcceptButtonBox();
    void linkSignalsToViewController();
    void setViewController(QDialog* _vc);

};

#endif // INFOVIEW_H
