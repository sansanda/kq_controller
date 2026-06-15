#ifndef INSTRUMENT_H
#define INSTRUMENT_H

#include <QObject>

class Instrument: public QObject{

    Q_OBJECT

public:
    Instrument(QString* _name,
               QString* _idn,
               QString* _reference,
               QString* _manufacturer)
    {
        setName(_name);
        setIDN(_idn);
        setReference(_reference);
        setManufacturer(_manufacturer);
    }

    Instrument(){
        setName(new QString("default name"));
        setIDN(new QString("default IDN"));
        setReference(new QString("default reference"));
        setManufacturer(new QString("default manufacturer"));
    }
    ~Instrument(){}

    QString* getName(){return name;}
    void setName(QString* _name){name = _name;}

    QString* getIDN(){return idn;}
    void setIDN(QString* _idn){idn = _idn;}

    QString* getReference(){return reference;}
    void setReference(QString* _reference){reference = _reference;}

    QString* getManufacturer(){return manufacturer;}
    void setManufacturer(QString* _manufacturer){manufacturer = _manufacturer;}

private:

    QString* name;
    QString* idn;
    QString* reference;
    QString* manufacturer;

};

#endif // INSTRUMENT_H
