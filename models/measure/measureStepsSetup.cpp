#include "measureStepsSetup.h"

const int doublePrecision = 6;
const int simplePrecision = 2;
const int triplePrecision = 10;



MeasureStepsSetup::MeasureStepsSetup(QString* _name):Setup(_name){initializeMeasureStepsParameters();}
MeasureStepsSetup::MeasureStepsSetup(){setName(new QString("")); initializeMeasureStepsParameters();}

/**
 * @brief Initializes with default values the measure steps parameters.
 * @param none
 * @return none
 */
void MeasureStepsSetup::initializeMeasureStepsParameters()
{
    setStepTime_InSecs(900);    //15 min by default
    setNSteps(0);               //Zero by default even if it is not consistent with the instruments setup object
}

/**
 * @brief Update the parameters values of the measure steps.
 * @param MeasureStepsSetup parameter with the new parameters values.
 * @return none
 */
void MeasureStepsSetup::updateMeasureStepsParameters(MeasureStepsSetup* _mss)
{
    this->setStepTime_InSecs(_mss->getStepTime_InSecs());
    this->setNSteps(_mss->getNSteps());
}

/**
 * @brief Updates the parametes values for the measure steps in case the setup is changed.
 * @param Setup parameter with the new setup.
 * @return none
 */
void MeasureStepsSetup::updateSetup(Setup* _s)
{
    if (_s->inherits("MeasureStepsSetup"))      {updateMeasureStepsParameters((MeasureStepsSetup*)_s);}
}

/**
 * @brief Returns the value of the number of steps parameter in case it would be demanded.
 * @param none
 * @return long parameter with the number of steps the measure process have to do.
 */
long MeasureStepsSetup::getNSteps() const{return nSteps;}

/**
 * @brief Change the value of the number of steps in the measure process.
 * @param long parameter with the desired number of steps.
 * @return none
 */
void MeasureStepsSetup::setNSteps(long value){nSteps = value;}

/**
 * @brief Gives back the time spent in each step.
 * @param none
 * @return long value with the step time.
 */
long MeasureStepsSetup::getStepTime_InSecs() const{return stepTime_InSecs;}

/**
 * @brief Change the time spend in each step.
 * @param long parameter for the new step time.
 * @return none
 */
void MeasureStepsSetup::setStepTime_InSecs(long value){stepTime_InSecs = value;}

int MeasureStepsSetup::setSetup (QDomElement measureStepsSetupElement)
{
    // Get the first child of the root who is MeasureStepsSetup
    QDomNode nameNode = measureStepsSetupElement.firstChildElement("name").toElement().firstChild();

    QDomNode stepTime_InSecsNode = measureStepsSetupElement.firstChildElement("stepTime_InSecs").toElement().firstChild();
    QDomNode nStepsNode = measureStepsSetupElement.firstChildElement("nSteps").toElement().firstChild();

    if (measureStepsSetupElement.isNull()){std::cout<<"0"<<std::endl;}
    if (nameNode.isNull()){std::cout<<"1"<<std::endl;}
    if (stepTime_InSecsNode.isNull()){std::cout<<"3"<<std::endl;}
    if (nStepsNode.isNull()){std::cout<<"4"<<std::endl;}


    if (
        measureStepsSetupElement.isNull() or
        nameNode.isNull() or
        stepTime_InSecsNode.isNull() or
        nStepsNode.isNull()
        ) return -1;

    this->setName(new QString(nameNode.toText().data()));
    this->setStepTime_InSecs(stepTime_InSecsNode.toText().data().toLong());
    this->setNSteps(nStepsNode.toText().data().toLong());

    return 0;
}

/**
 * @brief Sets the child elements for the future .xml document .
 * @param none
 * @return QDomElement parameter with the child elements for the xml file.
 */
QDomElement MeasureStepsSetup::toQDomElement(){

    QDomDocument doc("MyML");

    QDomElement root = doc.createElement("MeasureStepsSetup");
    doc.appendChild(root);

    QDomElement nameTag = doc.createElement("name");
    root.appendChild(nameTag);

    QDomText nameText = doc.createTextNode(*getName());
    nameTag.appendChild(nameText);

    QDomElement nStepsTag = doc.createElement("nSteps");
    root.appendChild(nStepsTag);

    QDomText nStepsText = doc.createTextNode(QString::number(getNSteps()));
    nStepsTag.appendChild(nStepsText);


    return root;
}


