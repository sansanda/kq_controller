#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "./views/View.h"
#include "./debugTools/debug.h"

#include <QMenuBar>
#include <QMenu>
#include <QLabel>
#include <QStatusBar>
#include <QProgressDialog>
#include <QtWidgets>

class MainWindow : public View
{
    Q_OBJECT

public:
    MainWindow(QString* _name, QString* _message, QString* _launcherAction);
    ~MainWindow();

protected:
    void contextMenuEvent(QContextMenuEvent* event);

private:

    QVBoxLayout* mainLayout;
    QStatusBar* statusBar;

    QMenuBar* menuBar;
    QMenu* fileMenu;
    QMenu* instrumentsMenu;
    QMenu* measureMenu;
    QMenu* helpMenu;

    QLabel *infoLabel;

    //File menu
    //QAction* newSetupAct;
    QAction* openSetupAct;
    QAction* saveSetupAct;
    QAction* saveSetupAsAct;
    QAction* exitAct;

    //Instrument menu
    QAction* configureInstrumentsAct;

    //Measure menu
    QAction* startMeasureAct;

    //Help menu
    QAction* aboutAct;


    QProgressDialog pd;

    void configure();
    void createInfoLabel();

    void createMouseAreas();
    void createActions();
    void createMenu();
    void createStatusBar();
    void linkSignalsToViewController();
    void setViewController(QDialog* _vc);

};

#endif // MAINWINDOW_H
