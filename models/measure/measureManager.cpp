#include "measureManager.h"

//QFile* file;

MeasureManager::MeasureManager(QString* _name, QString* _fp, MeasureSetup* _ms)
{
    init(_name, _fp, _ms);
}

MeasureManager::MeasureManager()
{
    init(new QString("setup manager default name"), new QString("default file path"), new MeasureSetup());
}

MeasureManager::~MeasureManager();

const int timeBetweenSteps = 200;

/**
 * @brief Initialize the instruments (Keithley and Quadtech) basic parameters and stablish the file path
 *        where the measure result will be saved
 * @param QString with the file name
 * @param QString with the file path where the measure result will be saved
 * @param MeasureSetup parameter with the actual setup
 */
void MeasureManager::init(QString* _name, QString* _fp, MeasureSetup* _ms)
{
#if DEBUG == 1
    std::cout<<"Measure Manager: init: initializing measure parameters"<<std::endl;
#endif

    stopMeas = false;
    setName(_name);
    setMeasureSetup(_ms);

    measureResult = new MeasureResult();
    measureResult->setFilePath(_fp);

    if(keithley2410) keithley2410 = NULL; keithley2410 = new Keithley2410;
    keithley2410->getGPIBPort()->setAddress(_ms->getInstrumentsSetup()->getKeithley2410Setup()->getGPIBAddr());

    if(quadtech7600) quadtech7600 = NULL; quadtech7600 = new Quadtech7600;
    quadtech7600->getGPIBPort()->setAddress(_ms->getInstrumentsSetup()->getQuadtech7600Setup()->getGPIBAddr());
}

/**
 * @brief Initialize the measure process and emits a signal to the Logic Controller depending on how has finished the measure.
 *        It can emit a Measure Done, Measure Cancelled or Measure Failed Signal.
 * @param none
 * @return none
 */
void MeasureManager::run()
{
#if DEBUG == 1
    std::cout<<"Measure Manager: run: runs the measure and manages the possible errors during the measurement process"<<std::endl;
#endif

    int measureResult = startMeasure();
    if(measureResult == 0){
        emit measureDoneSignal();
    }
    else if(measureResult == 1){

        goToFinalConditions();
        emit measureCancelledSignal();
    }
    else if(measureResult == -1){

        goToFinalConditions();
        emit measureFailsSignal();
    }
}

/**
 * @brief Starts the measure process. First, initialize the instruments, then sets the instruments to the initial conditions and finally
 *        configure the instruments with the parameters intruduced by the user and starts the measure.
 * @param none
 * @return 0 if the measure ends properly
 * @return 1 if the measure is cancelled by the user
 * @return -1 if there is any problem
 */
int MeasureManager::startMeasure()
{
#if DEBUG == 1

    std::cout<<"******************************************************************************************"<<std::endl;
    std::cout<<"******************************************************************************************"<<std::endl;
    std::cout<<"******************************************************************************************"<<std::endl;
    std::cout<<"******************************************************************************************"<<std::endl;
    std::cout<<"Measure Manager: startMeasure: starts the measure process"<<std::endl;
    std::cout<<"******************************************************************************************"<<std::endl;
    std::cout<<"******************************************************************************************"<<std::endl;
    std::cout<<"******************************************************************************************"<<std::endl;
    std::cout<<"******************************************************************************************"<<std::endl;

#endif

    measureResult->setMeasureHeader("");

    initInstruments();
    goToInitialConditions();
    configInstruments();

    //Keithley instructions
    double _start = measureSetup->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleySource()->getStartVoltage();
    double _stop = measureSetup->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleySource()->getStopVoltage();
    int _npoints = measureSetup->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleySource()->getNPoints();
    double step = (_stop - _start)/(_npoints-1);
    bool _readVoltage = measureSetup->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getReadbackVoltage();
    bool _readCurrent = measureSetup->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getMeasureCurrent();
    bool _coltmst = measureSetup->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getCollectTimestamps();

    //QuasTech instructions
    int     _secpar = measureSetup->getInstrumentsSetup()->getQuadtech7600Setup()->getSecondaryParameter();
    int     _del = measureSetup->getInstrumentsSetup()->getQuadtech7600Setup()->getDelayTime();

    double vApl = 0;
    double voltage = 0;
    double current = 0;
    //double wait;

    qint64 timestamps[_npoints+1];
    timestamps[0] = 0;
    QDateTime dt;

    double primaryParameter = 0;
    double secondaryParameter = 0;

    keithley2410->enableOutput(true);

    int status = EXIT_SUCCESS;

    measureResult->createHeader(measureSetup);
    QString header = measureResult->getMeasureHeader();

    QString filename = measureResult->getFilePath()->append("");

    filename.append(".txt");   //For measure header

    file = new QFile(filename);

        //Creacion de cabecera
        if ( file->open(QIODevice::WriteOnly | QIODevice::Text) && status == EXIT_SUCCESS)
        {


            QTextStream stream(file );
            stream<<header<<endl;

            stream<<"Requested "<<measureSetup->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getVoltageName()<<" (V)"<<"\t";
            stream<<"Measured "<<measureSetup->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getVoltageName()<<" (V)\t";
            stream<<measureSetup->getInstrumentsSetup()->getQuadtech7600Setup()->getPrimaryParameterString()<<"(F)"<<"\t";
            stream<<measureSetup->getInstrumentsSetup()->getQuadtech7600Setup()->getSecondaryParameterString()<<"(Ohms)"<<"\t";
            stream<<"Measured "<<measureSetup->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getCurrentName()<<"(A)\t";
            stream<<"Timestamps (ms)"<<endl;


            int    _measuredTimestamps         = 0;
//            double _measuredVoltage            = 0;
//            double _measuredCurrent            = 0;
//            double _measuredPrimaryParameter   = 0;
//            double _measuredSecondaryParameter = 0;

            //Bucle de medida
            int measureStep = 0;

            std::vector<double> voltageSweep = measureSetup->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleySource()->getSweepVoltageList();

            bool first = true;
            for(std::vector<double>::iterator it = voltageSweep.begin(); it != voltageSweep.end(); ++it) {

                if (first)
                {
                    first = false;
                    ++it; //evitamos la primera posicion que contiene un valor no seguro
                }

                //std::cout << "stepVoltage: " << *it << std::endl;

                if(!stopMeas){

                    vApl = *it; //vApl = _start + (step*i);
                    //stream<<QString::number(vApl)<<"\t";

                    keithley2410->setVoltageSourceLevel(vApl);

                    QThread::msleep(_del);

                    if(_coltmst)
                    {
                        qint64 stamp = 0;
                        if(measureStep==0){
                            timestamps[0] = dt.currentDateTime().currentMSecsSinceEpoch();
                            _measuredTimestamps = 0;
                            //stream<<QString::number(0)<<"\t";
                        }else
                        {
                            stamp = dt.currentDateTime().currentMSecsSinceEpoch();
                            timestamps[measureStep] = stamp-timestamps[0];
                            _measuredTimestamps = timestamps[measureStep];
                            //stream<<QString::number(timestamps[measureStep])<<"\t";
                        }

                     }else{_measuredTimestamps = 0;}//stream<<QString::number(0)<<"\t";}

                    if(_readVoltage){voltage = keithley2410->readVoltage();}
                    //stream<<QString::number(voltage)<<"\t";

                    if(_readCurrent){ current = keithley2410->readCurrent(); }
                    //stream<<QString::number(current)<<"\t";

                    quadtech7600->getMeasure();

                    primaryParameter = quadtech7600->getPrimaryParameter();
                    //stream<<QString::number(primaryParameter)<<"\t";

                    if(_secpar != 0){ secondaryParameter = quadtech7600->getSecondaryParameter(); }
                    //stream<<QString::number(secondaryParameter)<<endl;

                    stream<<QString::number(vApl)<<"\t";
                    stream<<QString::number(voltage)<<"\t";
                    stream<<QString::number(primaryParameter)<<"\t";
                    stream<<QString::number(secondaryParameter)<<"\t";
                    stream<<QString::number(current)<<"\t";
                    stream<<QString::number(_measuredTimestamps)<<endl;

                }else{

                goToFinalConditions();
                file->close();
                status = EXIT_FAILURE;
                return status;

                 }//Fin if/else de parada de medida

                measureStep++;

            }//fin bucle medida


//            for(int i=0; i<_npoints; i++){

//                if(!stopMeas){

//                    vApl = _start + (step*i);
//                    //stream<<QString::number(vApl)<<"\t";

//                    keithley2410->setVoltageSourceLevel(vApl);

//                    QThread::msleep(_del);

//                    if(_coltmst)
//                    {
//                        qint64 stamp = 0;
//                        if(i==0){
//                            timestamps[0] = dt.currentDateTime().currentMSecsSinceEpoch();
//                            _measuredTimestamps = 0;
//                            //stream<<QString::number(0)<<"\t";
//                        }else
//                        {
//                            stamp = dt.currentDateTime().currentMSecsSinceEpoch();
//                            timestamps[i] = stamp-timestamps[0];
//                            _measuredTimestamps = timestamps[i];
//                            //stream<<QString::number(timestamps[i])<<"\t";
//                        }

//                     }else{_measuredTimestamps = 0;}//stream<<QString::number(0)<<"\t";}

//                    if(_readVoltage){voltage = keithley2410->readVoltage();}
//                    //stream<<QString::number(voltage)<<"\t";

//                    if(_readCurrent){ current = keithley2410->readCurrent(); }
//                    //stream<<QString::number(current)<<"\t";

//                    quadtech7600->getMeasure();

//                    primaryParameter = quadtech7600->getPrimaryParameter();
//                    //stream<<QString::number(primaryParameter)<<"\t";

//                    if(_secpar != 0){ secondaryParameter = quadtech7600->getSecondaryParameter(); }
//                    //stream<<QString::number(secondaryParameter)<<endl;

//                    stream<<QString::number(vApl)<<"\t";
//                    stream<<QString::number(voltage)<<"\t";
//                    stream<<QString::number(primaryParameter)<<"\t";
//                    stream<<QString::number(secondaryParameter)<<"\t";
//                    stream<<QString::number(current)<<"\t";
//                    stream<<QString::number(_measuredTimestamps)<<endl;

//                }else{

//                goToFinalConditions();
//                file->close();
//                status = EXIT_FAILURE;
//                return status;
//                 }//Fin if/else de parada de medida

//            }//Fin bucle de medida

            //carga
            keithley2410->beeperTone(97.99, 500);
            QThread::msleep(100);
            keithley2410->beeperTone(130.81, 500);
            QThread::msleep(200);
            keithley2410->beeperTone(164.81, 500);
            QThread::msleep(100);
            keithley2410->beeperTone(195.99, 500);
            QThread::msleep(500);
            keithley2410->beeperTone(164.81, 500);
            QThread::msleep(250);
            keithley2410->beeperTone(195.99, 1000);

        std::cout << "Data written to: " << filename.toStdString() << std::endl;
        // Close file:
        file->close();

        }else
         {
            std::cerr << "Couldn't open file: " << filename.toStdString();
            status = EXIT_FAILURE;
         }//Fin if/else de guardado de datos

        goToFinalConditions();

        return status;
}

/**
 * @brief If the measure process is cancelled by the user change the stopMeas parameter boolean value to true
 *        to finish the measure process in the startMeasure function.
 * @param none
 * @return none
 */
void MeasureManager::stopMeasure()
{
#if DEBUG == 1
    std::cout<<"Measure Manager: stopMeasure: stoping measure..."<<std::endl;
#endif
    stopMeas = true;
}

/**
 * @brief Configure the instruments with the desired values introduced by the user.
 * @param none
 * @return none
 */
void MeasureManager::configInstruments()
{
#if DEBUG == 1
    std::cout<<"Measure Manager: configInstruments: configures keithley 2410 and quadtech 7600"<<std::endl;
#endif

    configK2410();
    configQ7600();
}

/**
 * @brief Configure the Q7600 with the desired values introduced by the user.
 * @param none
 * @return none
 */
void MeasureManager::configQ7600()
{
#if DEBUG == 1
    std::cout<<"***********************************************************************************"<<std::endl;
    std::cout<<"***********************************************************************************"<<std::endl;
    std::cout<<"***********************************************************************************"<<std::endl;
    std::cout<<"MeasureManager: configQ7600: initialize and configure QuadTech 7600 parameters"<<std::endl;
    std::cout<<"***********************************************************************************"<<std::endl;
    std::cout<<"***********************************************************************************"<<std::endl;
    std::cout<<"***********************************************************************************"<<std::endl;

#endif

    //QuadTech initialization
    quadtech7600->configTriggerAsExt();
    quadtech7600->setResultFormat();
    quadtech7600->setPrimaryParameter(measureSetup->getInstrumentsSetup()->getQuadtech7600Setup()->getPrimaryParameter());
    quadtech7600->setSecondaryParameter(measureSetup->getInstrumentsSetup()->getQuadtech7600Setup()->getSecondaryParameter());
    quadtech7600->setFrequency(measureSetup->getInstrumentsSetup()->getQuadtech7600Setup()->getFrequency());
    quadtech7600->setACSignal();
    quadtech7600->setACValue(measureSetup->getInstrumentsSetup()->getQuadtech7600Setup()->getVoltageAmplitude());
    quadtech7600->setDCVoltageBias(measureSetup->getInstrumentsSetup()->getQuadtech7600Setup()->getDCVoltageBias());
    quadtech7600->setMeasurementAccuracy(measureSetup->getInstrumentsSetup()->getQuadtech7600Setup()->getMeasureAccuracy());
    quadtech7600->setMeasuresToAverage(measureSetup->getInstrumentsSetup()->getQuadtech7600Setup()->getAverageMeasures());
    quadtech7600->setRange();//Measurement range in auto always

}

/**
 * @brief Configure the K2410 with the desired values introduced by the user.
 * @param none
 * @return none
 */
void MeasureManager::configK2410()
{
#if DEBUG == 1
    std::cout<<"Measure Manager: configK2410: initialize and configure Keithley2410 parameters"<<std::endl;
#endif

    //Keithley initialization
    keithley2410->selectRearTerminals(measureSetup->getInstrumentsSetup()->getKeithley2410Setup()->getRearTerminalsSel());
    keithley2410->setVoltageSourceRangeInAuto(1);
    keithley2410->setDelay(0);
    keithley2410->setFixedVoltageSourceMode();
    //keithley2410->setVoltageMeasureRange(AUTO_MEASURE_RANGE_FLAG);
    keithley2410->setCurrentMeasureCompliance(measureSetup->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleySource()->getCompliance());
    keithley2410->setCurrentMeasureRange(measureSetup->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getMeasurementRange());
    keithley2410->setNplc(QString::number(measureSetup->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getIntegrationValue()));

        //Filtro
    int _type = measureSetup->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getFilterType();
    if(_type == 1){
        keithley2410->enableFilter(true);
        keithley2410->setFilterType(1);
        keithley2410->setFilterCount(measureSetup->getInstrumentsSetup()->getKeithley2410Setup()->getKeithleyMeasure()->getFilterCount());}
    else{keithley2410->enableFilter(false);}
}

/**
 * @brief Initialize the instruments (not implemented).
 */
void MeasureManager::initInstruments()
{
#if DEBUG == 1
    std::cout<<"Measure Manager: initInstruments: initialize instruments"<<std::endl;
#endif

    keithley2410->getGPIBPort()->openConnection();
    keithley2410->reset();

    quadtech7600->getGPIBPort()->openConnection();
    quadtech7600->reset();

}

/**
 * @brief Opens communication with the instruments, stablish the GPIB addres and configures them
 *        in an initial security state.
 * @param none
 * @return none
 */
void MeasureManager::goToInitialConditions()
{
#if DEBUG == 1
    std::cout<<"MeasureManager: goToInitialConditions: configure the instruments in the initial conditions"<<std::endl;
#endif

    keithley2410->enableOutput(false);
}

/**
 * @brief Sets the instruments to a final security state.
 * @param none
 * @return none
 */
void MeasureManager::goToFinalConditions()
{
#if DEBUG == 1
    std::cout<<"Measure Manager: goToFinalConditions: sets the instruments in the final conditions"<<std::endl;
#endif

    keithley2410->reset();
    QThread::msleep(10);
    keithley2410->getGPIBPort()->closeConnection();

//    quadtech7600->stopMeasure();
    quadtech7600->reset();
    quadtech7600->getGPIBPort()->closeConnection();
}
void MeasureManager::setQuadtech7600(Quadtech7600 *value) {quadtech7600 = value;}
void MeasureManager::setKeithley2410(Keithley2410 *value) {keithley2410 = value;}


