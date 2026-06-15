#include "measureResult.h"

MeasureResult::MeasureResult(QString* _name);
MeasureResult::MeasureResult();
MeasureResult::~MeasureResult();

/**
 * @brief Initialize the headers for the document where the measure results will be saved.
 * @param none
 * @return none
 */
void MeasureResult::initializeMeasureStepsResult()
{
#if DEBUG == 1
    std::cout<<"Measure Result: initializeMeasureStepsResult"<<std::endl;
#endif

    filePath = new QString("");

    measureHeader       = "";
    completeMeasure     = "";
}

/**
 * @brief Defines the headers of the document where we will save the measure results.
 * @param none
 * @return none
 */
void MeasureResult::createHeader(MeasureSetup* _ms)
{
#if DEBUG == 1
    std::cout<<"Measure Result: createHeader: creates a header for the document where the measure result will be saved"<<std::endl;
#endif

    QDateTime fecha = QDateTime::currentDateTime();
    QTextStream stream(&measureHeader);
    QString asteriscSeparator = "***************************************************";

    stream<<asteriscSeparator<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<"**********************HEADER DATA******************"<<endl;
    stream<<asteriscSeparator<<endl;

    stream<<"DATE:  "<<fecha.toString()<<endl;
    stream<<asteriscSeparator<<endl;

    stream<<asteriscSeparator<<endl;
    stream<<"DUT Reference:     "<<_ms->getInstrumentsSetup()->getDUTReference()<<endl;
    stream<<asteriscSeparator<<endl;

    stream<<_ms->getInstrumentsSetup()->getKeithley2410Setup()->toString()<<endl;
    stream<<_ms->getInstrumentsSetup()->getQuadtech7600Setup()->toString()<<endl;

    stream<<asteriscSeparator<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<"**********************MEASURED DATA******************"<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<asteriscSeparator<<endl;
    stream<<asteriscSeparator<<endl;

}

/**
 * @brief Prepares the measure results to write them in a .xml or in a .txt document.
 * @param none
 * @return none
 */
void MeasureResult::createCompleteMeasure()
{
#if DEBUG == 1
    std::cout<<"MeasureResult: createCompleteMeasure: creates a file withe a complete measure"<<std::endl;
#endif

    QTextStream stream(&completeMeasure);

    QString asteriscSeparator = "***************************************************";
    QString blankLine = "";

    stream<<asteriscSeparator<<endl;
    stream<<"***********MEASURE HEADER***************"<<endl;
    stream<<asteriscSeparator<<endl;

    createHeader(ms);
    stream<<blankLine<<endl;
    stream<<measureHeader<<endl;
    stream<<blankLine<<endl;

    stream<<asteriscSeparator<<endl;
    stream<<"***********MEASURE DATA***************"<<endl;
    stream<<asteriscSeparator<<endl;

        //Here we have to add the measure data
}

/**
 * @brief Prepares the measure results to write them in a .xml or in a .txt document without separators.
 * @param none
 * @return none
 */
void MeasureResult::createCompleteMeasureWithoutSeparators(){

    QTextStream stream(&completeMeasure);

    stream<<"***********MEASURE HEADER***************"<<endl;

    createHeader(ms);
    stream<<measureHeader<<endl;

    stream<<"***********MEASURE DATA***************"<<endl;

    //Here we have to add the measure data

}

