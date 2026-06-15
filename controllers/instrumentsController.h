#ifndef INSTRUMENTSCONTROLLER_H
#define INSTRUMENTSCONTROLLER_H

#include "./controllers/Controller.h"
#include "./models/measureSetup.h"
#include "./instruments/keithley2410.h"
#include "./instruments/quadTech7600.h"
#include "./debugTools/debug.h"

#include <QApplication>
#include <iostream>

class InstrumentsController: public Controller{

    Q_OBJECT

protected:

    QDialog*        logicController;

private:

    Keithley2410*   keithley2410;
    Quadtech7600*   quadtech7600;

public:

    InstrumentsController(){init();}
    ~InstrumentsController(){}

public:

    void setLogicController(QDialog* _lc){
        logicController = _lc;
        linkSignalsToLogicController();
    }


    Keithley2410 *getKeithley2410() const;
    Quadtech7600 *getQuadtech7600() const;

private:

    void init()
    {
        quadtech7600 = new Quadtech7600();
        keithley2410 = new Keithley2410();
    }

    virtual void linkSignalsToLogicController();

signals:

    //To logic controller
    void communicationTestOKSignal();
    void communicationTestKOSignal();

private slots:

    void performCommunicationTest(MeasureSetup* ms);

};

#endif // INSTRUMENTSCONTROLLER_H
