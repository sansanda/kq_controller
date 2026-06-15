#include "kqcontroller.h"

KQController* KQController::unica_instancia = 0;

void KQController::start(){
    vc = new ViewController();
    lc = new LogicController();
    fsc = new FileSystemController();
    ic = new InstrumentsController();

    vc->setLogicController(lc);
    lc->setViewController(vc);
    lc->setFileSystemController(fsc);
    lc->setInstrumentsController(ic);

    fsc->setLogicController(lc);
    ic->setLogicController(lc);

    QString *defaultSetupPath;
    defaultSetupPath = new QString(qApp->applicationDirPath().append("/defaultSetup.xml"));
    lc->openSetup(defaultSetupPath);

    vc->start();
}
