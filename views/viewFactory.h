#ifndef VIEWFACTORY_H
#define VIEWFACTORY_H

#include "./models/Setup.h"
#include "./views/View.h"
#include "./views/mainwindow.h"
#include "./views/errorView.h"
#include "./views/exitView.h"
#include "./views/feedBackview.h"
#include "./views/measureProgressView.h"
#include "./views/openView.h"
#include "./views/saveSetupConfirmationView.h"
#include "./views/saveView.h"
#include "./views/selectMeasureResultFilePathView.h"
#include "./views/aboutView.h"
#include "./views/instrumentsConfigurationView.h"
#include "./views/infoView.h"
#include "./views/overwriteFileView.h"
#include "./debugTools/debug.h"

const int MainWindowV                       =   0;
const int ExitViewV                         =   1;
const int SaveViewV                         =   2;
const int OpenViewV                         =   3;
const int FeedBackViewV                     =   4;
const int ErrorViewV                        =   5;
const int SaveSetupConfirmationViewV        =   12;
const int selectMeasureResultFilePathV      =   13;
const int measureProgressV                  =   14;
const int configureMeasureProgressV         =   15;
const int configureInstrumetsSetupV         =   16;
const int AboutViewV                        =   17;
const int AboutSasmitViewV                  =   18;
const int InfoViewV                         =   19;
const int OverwriteViewV                    =   20;

class ViewFactory: public QObject{

public:

    ViewFactory();
    ~ViewFactory();
    static View* createView(int viewType, QString* _message = new QString("DefaultMessage"), Setup* _is = 0);

};

#endif // VIEWFACTORY_H
