#ifndef INSTRUMENTSSETUP_H
#define INSTRUMENTSSETUP_H

#include <QtWidgets>
#include "./views/exitView.h"

#include "./models/Setup.h"
#include "./models/quadtech7600setup.h"
#include "./models/keithley2410Setup.h"
#include "./debugTools/debug.h"

class Keithley2410Setup;

class InstrumentsSetup: public Setup{
    Q_OBJECT

public:
    InstrumentsSetup(QString                *_name,
                     QString                 _reference,
                     Keithley2410Setup      *_keithley2400Setup,
                     Quadtech7600Setup      *_quadTech7600Setup );
    InstrumentsSetup();
    ~InstrumentsSetup();

    void setDUTReference(QString _reference){DUTReference = _reference;}
    void setKeithley2410Setup(Keithley2410Setup* _k2410Setup){k2410Setup=_k2410Setup;}
    void setQuadtech7600Setup(Quadtech7600Setup* _q7600Setup){q7600Setup=_q7600Setup;}

    QString            getDUTReference(){return DUTReference;}
    Keithley2410Setup* getKeithley2410Setup(){return k2410Setup;}
    Quadtech7600Setup* getQuadtech7600Setup(){return q7600Setup;}

    void updateSetup(Setup* _s);
    void updateDUTReference(QString _ref);
    void updateKeythleySetup(Keithley2410Setup* _k2410);
    void updateQuadtechSetup(Quadtech7600Setup* _q7600);

    QDomElement toQDomElement();


private:

    QString            DUTReference;
    Keithley2410Setup  *k2410Setup;
    Quadtech7600Setup  *q7600Setup;

};

#endif // INSTRUMENTSSETUP_H
