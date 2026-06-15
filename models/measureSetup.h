#ifndef MEASURESETUP_H
#define MEASURESETUP_H

#include <QtWidgets>
#include "./models/Setup.h"
#include "./models/instrumentsSetup.h"
#include "./models/measure/measureStepsSetup.h"
#include "./debugTools/debug.h"

class InstrumentsSetup;

class MeasureSetup: public Setup{
    Q_OBJECT

public:
    MeasureSetup(QString* _name,
                  InstrumentsSetup* _is);
    MeasureSetup();
    ~MeasureSetup();

    void setInstrumentsSetup(InstrumentsSetup* _iSetup){is = _iSetup;}
    InstrumentsSetup* getInstrumentsSetup(){return is;}

    void updateSetup            (Setup* _s);
    void updateInstrumentsSetup (InstrumentsSetup* _iSetup);

    QDomElement toQDomElement();

private:

    InstrumentsSetup*   is;
    //MeasureStepsSetup*  mss;

};

#endif // MEASURESETUP_H
