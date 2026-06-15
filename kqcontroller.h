#ifndef KQCONTROLLER_H
#define KQCONTROLLER_H

#include <QObject>
#include <QMutex>

#include "./controllers/viewController.h"
#include "./controllers/logicController.h"
#include "./controllers/instrumentsController.h"

class KQController : public QMainWindow
{
    Q_OBJECT

private:
    KQController(){}
    ~KQController(){}
    KQController(const KQController &);
    KQController& operator=(const KQController &);


public:

    static KQController* getInstance(){
        static QMutex mutex;
        if(!unica_instancia){
            mutex.lock();
            unica_instancia = new KQController();
            mutex.unlock();
        }
        return unica_instancia;
    }

    static void drop(){
        static QMutex mutex;
        mutex.lock();
        delete unica_instancia;
        unica_instancia = 0;
        mutex.unlock();
    }

    void start();

    QString *getName(){return name;}
    void setName(QString *_name){name = _name;}

private:

    QString* name;
    static KQController *unica_instancia;

    ViewController*        vc;
    LogicController*       lc;
    FileSystemController*  fsc;
    InstrumentsController* ic;

};

#endif // KQCONTROLLER_H
