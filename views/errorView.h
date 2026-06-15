#ifndef ERRORVIEW_H
#define ERRORVIEW_H

#include "./views/View.h"
#include "./debugTools/debug.h"

#include <QGroupBox>
#include <QLabel>
#include <QPushButton>

class ErrorView: public View
{
    Q_OBJECT

public:
    ErrorView(QString* _name, QString* _message, QString* _launcherAction);
    ~ErrorView();

signals:
    void mySignal(QString* m);

public slots:
    void okErrorHandler();

private:

    QPushButton* button;
    QGroupBox* gridGroupBox;
    QVBoxLayout* mainLayout;
    QGridLayout* gridLayout;
    QLabel* error_label;
    QLabel* image_label;
    QPixmap* errorImage;

    //Menu actions
    QAction* okErrorAction;

    void createAcceptButton();
    void createActions();
    void createGridGroupBox();
    void configure();
    void linkSignalsToViewController();
    void setViewController(QDialog* _vc);

};

#endif // ERRORVIEW_H
