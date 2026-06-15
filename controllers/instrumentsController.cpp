#include "instrumentsController.h"

InstrumentsController::InstrumentsController();
InstrumentsController::~InstrumentsController();

/**
 * @brief Connect the signals with destination to the Logic Controller
 * @param none
 * @return none
 */


Quadtech7600 *InstrumentsController::getQuadtech7600() const {return quadtech7600;}
Keithley2410 *InstrumentsController::getKeithley2410() const {return keithley2410;}


void InstrumentsController::linkSignalsToLogicController(){
    connect(this,  SIGNAL(communicationTestKOSignal())  , logicController, SLOT(comunicationTestKO()));
    connect(this,  SIGNAL(communicationTestOKSignal())  , logicController, SLOT(comunicationTestOK()));
}

/**
 * @brief InstrumentsController::start. Not used.
 */
//void InstrumentsController::start(){}

/**
 * @brief Execute a communication test with the instruments. If the test fails, the IC will send a KO signal.
 *        Otherwise, the IC will send an OK signal to the Logic Controller.
 * @param MeasureSetup with the measure setup data. Needed for the instruments address.
 * @return none
 */
void InstrumentsController:: performCommunicationTest(MeasureSetup* ms)
{    


    #if CHECK_INSTRUMENTS_PRESENCE == 1
        #if DEBUG == 1
            std::cout<<"INSTRUMENTS CONTROLLER: señal del Logic Controller recibida, probando conexión con Keithley"<<std::endl;
        #endif
        int statusk = EXIT_SUCCESS;
        int statusq = EXIT_SUCCESS;

        //Keithley communication test
        keithley2410->getGPIBPort()->setAddress(ms->getInstrumentsSetup()->getKeithley2410Setup()->getGPIBAddr());
        statusk = keithley2410->getGPIBPort()->openConnection();

        if (statusk==-1 or statusk==-2)
        {
        #if DEBUG == 1
                std::cout<<"INSTRUMENTS CONTROLLER: La comunicación con el Keithley no ha salido bien :("<<std::endl;
                std::cout<<"INSTRUMENT CONTROLLER: Informamos al Logic Controller de la caida"<<std::endl;
        #endif
            emit communicationTestKOSignal();
            return;
        }
        statusk = keithley2410->checkPresence();

        if (statusk==-1 or statusk==-2)
        {
        #if DEBUG == 1
                std::cout<<"INSTRUMENTS CONTROLLER: La comunicación con el Keithley no ha salido bien :("<<std::endl;
                std::cout<<"INSTRUMENT CONTROLLER: Informamos al Logic Controller de la caida"<<std::endl;
        #endif
            emit communicationTestKOSignal();
            return;
        }
        #if  DEBUG == 1
             std::cout<<"Comunicacion con keithley guay"<<std::endl;
        #endif
            //Quadtech communication test

        quadtech7600->getGPIBPort()->setAddress(ms->getInstrumentsSetup()->getQuadtech7600Setup()->getGPIBAddr());

        statusq = statusk = quadtech7600->getGPIBPort()->openConnection();
        if (statusq==-1 or statusq==-2)
        {
            #if DEBUG == 1
                std::cout<<"INSTRUMENTS CONTROLLER: La comunicación con el Quadtech no ha salido bien :("<<std::endl;
                std::cout<<"INSTRUMENT CONTROLLER: Informamos al Logic Controller de la caida"<<std::endl;
            #endif
                emit communicationTestKOSignal();
                return;
        }

        statusq = quadtech7600->checkPresence();
        if (statusq==-1 or statusq==-2)
        {
            #if DEBUG == 1
                    std::cout<<"INSTRUMENTS CONTROLLER: La comunicación con el Quadtech no ha salido bien :("<<std::endl;
                    std::cout<<"INSTRUMENT CONTROLLER: Informamos al Logic Controller de la caida"<<std::endl;
            #endif
                    emit communicationTestKOSignal();
                    return;
            }
        #if DEBUG == 1
                 std::cout<<"INSTRUMENTS CONTROLLER: La comunicación con los instrumentos ha ido guay :D"<<std::endl;
                 std::cout<<"INSTRUMENT CONTROLLER: Informamos al Logic Controller de la buena noticia ^^"<<std::endl;
        #endif
        emit communicationTestOKSignal();
    #endif
    #if CHECK_INSTRUMENTS_PRESENCE == 0
        emit communicationTestOKSignal();
    #endif
}
