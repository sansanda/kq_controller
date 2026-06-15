#ifndef SETUPFACTORY_H
#define SETUPFACTORY_H

#include "./models/Setup.h"
#include "./models/measureSetup.h"
#include "./models/quadtech7600setup.h"
#include "./models/keithley2410Setup.h"
#include "./debugTools/debug.h"
//#include "./controllers/logicController.h"


const int KEITHLEY2410_SETUP            =   0;
const int MEASURE_SETUP                 =   1;
const int QUADTECH7600_SETUP            =   2;


class SetupFactory: public Setup{

public:

    SetupFactory();
    ~SetupFactory();

    static Setup* createSetup(int);

//signals:
//    void defaultSetupSignal(QString* fp);
};

#endif // SETUPFACTORY_H
