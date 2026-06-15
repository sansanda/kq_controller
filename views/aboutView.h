#ifndef ABOUTVIEW_H
#define ABOUTVIEW_H

#include "./views/View.h"
#include "./debugTools/debug.h"

#include <QLabel>
#include <QtWidgets>

class AboutView: public View
{
    Q_OBJECT

public:
    AboutView(QString* _name, QString* _message, QString* _launcherAction);
    ~AboutView();

private:

    QDialogButtonBox    *buttonBox;
    QVBoxLayout         *mainlayout;
    QLabel              *infoLabel;

    void configure();
    void createInfoLabel();
    void createAcceptButtonBox();
    void linkSignalsToViewController();
    void setViewController(QDialog *_vc);

};

#endif // ABOUTVIEW_H
