#ifndef MEASUREPROGRESSVIEW_H
#define MEASUREPROGRESSVIEW_H

#include "./views/View.h"
#include "./debugTools/debug.h"

#include <QGroupBox>
#include <QLabel>
#include <QProgressBar>

class MeasureProgressView: public View
{
    Q_OBJECT

public:
    MeasureProgressView(QString* _name, QString* _message, QString* _launcherAction);
    ~MeasureProgressView();

private:

    QPushButton *button;
    QGroupBox *gridGroupBox;
    QVBoxLayout *mainLayout;
    QGridLayout *gridLayout;
    QLabel *measureProgress_label;
    QLabel *image_label;
    QPixmap *measureProgressImage;
    QProgressBar* pb;
    QTimer* timer;

    int counter;

    void createTimerAndStartIt();
    void createAcceptButton();
    void createActions();
    void createGridGroupBox();
    void configure();
    void linkSignalsToViewController();
    void setViewController(QDialog *_vc);

    void closeEvent(QCloseEvent *);

private slots:
    void updateProgressBar();

};

#endif // MEASUREPROGRESSVIEW_H
