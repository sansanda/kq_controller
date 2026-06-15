#ifndef FEEDBACKVIEW_H
#define FEEDBACKVIEW_H

#include "views/View.h"
#include "./debugTools/debug.h"

#include <QGroupBox>
#include <QLabel>

class FeedbackView: public View
{
    Q_OBJECT

public:
    FeedbackView(QString* _name, QString* _message, QString* _launcherAction);
    ~FeedbackView();

signals:
    void mySignal(QString* m);

public slots:
    void okFeedbackHandler();

private:

    QPushButton *button;
    QGroupBox *gridGroupBox;
    QVBoxLayout *mainLayout;
    QGridLayout *gridLayout;
    QLabel *feedback_label;
    QLabel *image_label;
    QPixmap *feedbackImage;

    //Menu Actions
    QAction *okFeedbackAction;

    void createAcceptButton();
    void createActions();
    void createGridGroupBox();
    void configure();
    void linkSignalsToViewController();
    void setViewController(QDialog *_vc);

};

#endif // FEEDBACKVIEW_H
