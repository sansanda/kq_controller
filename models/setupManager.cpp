#include "setupManager.h"


SetupManager::SetupManager(QString* _name);
SetupManager::SetupManager();
SetupManager::~SetupManager();

/**
 * @brief Updates the actual setup.
 * @param Setup parameter with the new setup.
 * @Lreturn none
 */
void SetupManager:: updateActualSetup(Setup* _s)
{
#if DEBUG == 1
    std::cout<<"Setup Manager: updateActualSetup: updating setup..."<<std::endl;
#endif

    getActualSetup()->updateSetup(_s);
}

/**
 * @brief updates the actual setup with the default parameters.
 * @param none
 * @return none
 */
void SetupManager::loadDefaultSetup()
{
#if DEBUG == 1
    std::cout<<"Setup Manager: loadDefaultSetup: loading default setup..."<<std::endl;
#endif
        //MeasureSetup* ms = (MeasureSetup*)sf->createSetup(MEASURE_SETUP);


    setActualSetup((MeasureSetup*)sf->createSetup(MEASURE_SETUP));
//    QString* filepath = new QString("./defaultSetup.xml");
//    connect(this,   SIGNAL(openDefaultSetupSignal()),   fsc,    SLOT(openSetup(QString*)));
//    emit openDefaultSetupSignal(filepath);
      //fsc->openSetup(new QString("./defaultSetup.xml"));

    //actualSetup = new MeasureSetup();
}

