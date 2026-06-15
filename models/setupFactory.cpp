#include "setupFactory.h"

SetupFactory::SetupFactory(){}
SetupFactory::~SetupFactory(){}

/**
 * @brief Creates a specific setup variable. This new variable can be keithley setup, measure setup
 *        or quadtech setup type.
 * @param integer parameter that defines the new variable class (0 for Keithley2410Setup,
 *        1 for MeasureSetup or 2 for Quadtech7600Setup)
 * @return Setup parameter with the new variable class (it can change depending on the selected class)
 */
Setup* SetupFactory::createSetup(int setupType)
{

    Setup* s;

    switch(setupType){
        case KEITHLEY2410_SETUP:
        {
            #if DEBUG == 1
                std::cout<<"SETUP FACTORY: Creating a KEITHLEY2410 Setup....."<<std::endl;
            #endif
            s = new Keithley2410Setup();
            break;
        }
        case MEASURE_SETUP:
        {
            #if DEBUG == 1
                std::cout<<"SETUP FACTORY: Creating a Measure Setup....."<<std::endl;
            #endif

//            LogicController* lc = new LogicController();
//            connect(this, SIGNAL(defaultSetupSignal(QString*)), lc, SLOT(openSetup(QString*));
//            QString* filepath = new QString("./defaultSetup.xml");

            s = new MeasureSetup();
            break;
        }
        case QUADTECH7600_SETUP:
        {
        #if DEBUG == 1
            std::cout<<"SETUP FACTORY: Creating a QUADTECH7600 Setup....."<<std::endl;
        #endif
            s = new Quadtech7600Setup();
            break;
        }
        default:
        {
            #if DEBUG == 1
                std::cout<<"SETUP FACTORY: Creating a default Setup (Measure Setup)....."<<std::endl;
            #endif
            s = new MeasureSetup();
        }
    }


    return s;
}
