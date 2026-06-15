#include "fileSystemController.h"

FileSystemController::FileSystemController();
FileSystemController::~FileSystemController();

/**
 * @brief Connect all the signals with destination to Logic Controller
 * @param none
 * @return none
 */
void FileSystemController::linkSignalsToLogicController(){
    connect(this,SIGNAL(setupSavedOKSignal()),                  logicController, SLOT(setupSavedOK()));
    connect(this,SIGNAL(setupSavedKOSignal()),                  logicController, SLOT(setupSavedKO()));
    connect(this,SIGNAL(setupOpenedOKSignal(MeasureSetup*)),    logicController, SLOT(setupOpenedOK(MeasureSetup*)));
    connect(this,SIGNAL(setupOpenedKOSignal()),                 logicController, SLOT(setupOpenedKO()));
    connect(this,SIGNAL(measureSavedOKSignal()),                logicController, SLOT(measureSavedOK()));
    connect(this,SIGNAL(measureSavedKOSignal()),                logicController, SLOT(measureSavedKO()));
}

//void FileSystemController::start(){}

/**
 * @brief Opens the setup indicated by the _filePath parameter.
 *        If the FSC opens successfully the setup it will send a signal to the Logic Controller with the opened setup.
 *        If ther is any problem opening the setup, the FSC will send a signal to the Logic Controller reporting the issue.
 * @param QString with the file path where the setup is located.
 * @return none
 */
void FileSystemController::openSetup(QString* _filePath)
{
#if DEBUG == 1
    std::cout<<"File System Controller: Open Setup: Emiting signal to Logic Controller to open a setup"<<std::endl;
#endif
    MeasureSetup* openedSetup = getSetup(_filePath);
    if(openedSetup == NULL){ emit setupOpenedKOSignal(); }
    else{ emit setupOpenedOKSignal(openedSetup); }
}

/**
 * @brief Saves the setup indicated by the MeasureSetup parameter in the file path given by the QString parameter.
 *        If the FSC saves successfully the setup it will send an OK signal to the Logic Controller.
 *        If there is any problem saving the setup, the FSC will send a KO signal to the Logic Controller.
 * @param QString with the file path where the setup will be saved.
 * @param MeasureSetup with the setup that has to be saved.
 * @return none
 */
void FileSystemController::saveSetup(QString *_filePath, MeasureSetup *_ms)
{
#if DEBUG == 1
    std::cout<<"File System Controller: Save Setup: Recibida señal del Logic Controller. Recuperamos MS y file path y enviamos señal para Logic Controller confirmando el guardado (setupSavedOK) o informando de catastrofe (setupSavedKO)"<<std::endl;
#endif
    if(saveSetupToXmlFile(_filePath, _ms) == 0){ emit setupSavedOKSignal(); }
    else{ emit setupSavedKOSignal(); }

}

/**
 * @brief Save the measure indicated by the MeasureResult parameter.
 *        If the FSC saves successfully the measure result it will send an OK signal to the Logic Controller.
 *        If there is any problem saving the measure result, the FSC will send a KO signal to the Logic Controller.
 * @param MeasureResult with the measure that has to be saved.
 * @return none
 */
void FileSystemController::saveMeasure(MeasureResult *_mr){
#if DEBUG == 1
    std::cout<<"File System Controller: Save Measure: emiting a signal to Logic Controller reporting the how has ended the save measure process"<<std::endl;
#endif
    int result = saveMeasureToTXTFile(_mr);
    if(result == 0){
        emit measureSavedOKSignal();
    }else{ emit measureSavedKOSignal(); }

}

/**
 * @brief Saves the setup (indicated by the MeasureSetup parameter) in XML format in the file path given by the QString parameter.
 * @param QString with the file path where the setup will be saved.
 * @param MeasureSetup with the setup that has to be saved
 * @return -1 if there is a problem saving the setup
 * @return 0 if the process has success
 */
int FileSystemController::saveSetupToXmlFile(QString* _filePath, MeasureSetup *_ms)
{
#if DEBUG == 1
    std::cout<<"File System Controller: SaveSetuptoXmlFile: Saving actual setup in .xml format..."<<std::endl;
#endif

    QString fp = _filePath->toCaseFolded();

    if(fp.endsWith(".xml")){ fp.remove(fp.length()-4, 4); }
    fp.append(".xml");

    QFile outFile(fp);
    if( !outFile.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        qDebug("Failed to open file for writing.");
        return -1;
    }

    QTextStream stream(&outFile);
    QDomDocument doc ("MeasureSetupFile");

    _ms->setFilePath(new QString(fp));
    _ms->setSaved(true);

    doc.appendChild(_ms->toQDomElement());
    stream << doc.toString();
    outFile.close();

    return 0;
}

/**
 * @brief Reads the file that contains the desired setup (in XML format) located in the file path given by the QString parameter.
 *        Once the file is read, the function turns it into a MeasureSetup object.
 * @param QString with the file path where the desired setup is located
 * @return NULL if there is any problem loading the setup
 * @return a MeasureSetup object if there is no problem
 */
MeasureSetup* FileSystemController::getSetup(QString *_filePath)
{
#if DEBUG == 1
    std::cout<<"File System Controller: Get Setup: Obtaining and uploading the actual setup..."<<std::endl;
#endif

    MeasureSetup* s = new MeasureSetup();

    //QDomDocument represents a XML document
    QDomDocument doc;
    //Load xml file as raw data
    QFile f(_filePath->toCaseFolded());
    if(!f.open(QIODevice::ReadOnly)){
        std::cout<<"Error while loading the file"<<std::endl;
        return NULL;
    }

    //Set data into de QDomDocument before processing
    QString* error = new QString("");
    int eline = 0;
    int ecol = 0;
    if(doc.setContent(&f, error, &eline, &ecol) == false){
        std::cout<<"Error parsing the xml file"<<std::endl;
        std::cout<<error->toStdString()<<std::endl;
        std::cout<<QString::number(eline).toStdString()<<std::endl;
        std::cout<<QString::number(ecol).toStdString()<<std::endl;
        return NULL;
    }

    f.close();

    //Extract the root markup
    QDomElement root = doc.documentElement();

    //Get root atributes
    bool    isSaved =  root.attribute("isSaved", "").toInt();
    QString filePath = root.attribute("filePath", "");    

    s->setFilePath(new QString(filePath));
    s->setSaved(isSaved);

    //Get the first child of the root who is InstrumentsSetup and MeasureStepsSetup
    QDomElement instrumentsSetupElement = root.firstChildElement("InstrumentsSetup").toElement();

    QDomNode dutNode = instrumentsSetupElement.firstChildElement("DUTReference").toElement().firstChild();

    if(dutNode.isNull()) {return NULL;}

    s->getInstrumentsSetup()->setDUTReference(QString(dutNode.toText().data()));

    if(s->getInstrumentsSetup()->getQuadtech7600Setup()->setSetup(instrumentsSetupElement) == -1){return NULL;}
    if(s->getInstrumentsSetup()->getKeithley2410Setup()->setSetup(instrumentsSetupElement) == -1){return NULL;}

    return s;

}

/**
 * @brief Save the measure result given by the MeasureResult parameter in txt format
 * @param MeasureResult to be saved in txt format
 * @return 1 if there is any problem saving the measure result
 * @return 0 if the operation ends properly
 */

int FileSystemController::saveMeasureToTXTFile(MeasureResult* m){
    int status = EXIT_SUCCESS;


//    // Open file with write/update permissions:

//    QString filename = m->getFilePath()->append("");
//    QString filename2 = QString(filename);

//    filename.append("_MetaData.txt");   //For measure header
//    filename2.append("_Data.txt");      //For measure data

//    QFile file(filename);
//    QFile file2(filename2);

//    if ( file.open(QIODevice::WriteOnly | QIODevice::Text) && status == EXIT_SUCCESS)
//    {

//        QTextStream stream(&file );
//        stream<<m->getMeasureHeader();

//        std::cout << "Data written to: " << filename.toStdString() << std::endl;
//        // Close file:
//        file.close();
//    }else
//    {
//        std::cerr << "Couldn't open file: " << filename.toStdString();
//        status = EXIT_FAILURE;
//    }

//    if ( file2.open(QIODevice::WriteOnly | QIODevice::Text) && status == EXIT_SUCCESS)
//    {

//        QTextStream stream(&file2 );
//        stream<<m->getCompleteMeasure();

//        std::cout << "Data written to: " << filename2.toStdString() << std::endl;
//        // Close file:
//        file2.close();
//    }else
//    {
//        std::cerr << "Couldn't open file: " << filename2.toStdString();
//        status = EXIT_FAILURE;
//    }

    return status;
}
