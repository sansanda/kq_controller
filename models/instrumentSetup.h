#ifndef INSTRUMENTSETUP_H
#define INSTRUMENTSETUP_H

#include "./models/Setup.h"
#include "./debugTools/debug.h"

class InstrumentSetup: public Setup{

    Q_OBJECT

public:
    InstrumentSetup(QString* _name, QString* _idn,QString* _reference, QString* _manufacturer, QString* _obs);
    InstrumentSetup();
    ~InstrumentSetup();

    QString* getIDN(){return idn;}
    void setIDN(QString* _idn){idn = _idn;}

    QString* getReference(){return reference;}
    void setReference(QString* _reference){reference = _reference;}

    QString* getManufacturer(){return manufacturer;}
    void setManufacturer(QString* _manufacturer){manufacturer = _manufacturer;}

    QString* getObs(){return obs;}
    void setObs(QString* _obs){obs = _obs;}

    QDomElement toQDomElement();

private:

    QString*    idn;
    QString*    reference;
    QString*    manufacturer;
    QString*    obs;

};

#endif // INSTRUMENTSETUP_H
