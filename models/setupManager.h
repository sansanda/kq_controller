#ifndef SETUPMANAGER_H
#define SETUPMANAGER_H

#include <QObject>
#include "./models/setupFactory.h"
#include "./debugTools/debug.h"
//#include "./controllers/fileSystemController.h"

class SetupManager: public QObject
{
    Q_OBJECT

public:
    SetupManager(QString* _name){init(_name);}
    SetupManager(){init(new QString("setup manager default name"));}
    ~SetupManager(){}

    void init(QString* _name){
        setName(_name);
        setSetupFactory(new SetupFactory());
        loadDefaultSetup();
    }

    QString* getName(){return name;}
    void setName(QString* _name){name = _name;}

    MeasureSetup* getActualSetup(){return actualSetup;}
    void setActualSetup(MeasureSetup* _as){actualSetup = _as;}

    SetupFactory* getSetupFactory(){return sf;}
    void setSetupFactory(SetupFactory* _sf){sf = _sf;}

    void updateActualSetup(Setup* _s);
    void loadDefaultSetup();

private:

    QString                 *name;
    MeasureSetup            *actualSetup;
    SetupFactory            *sf;
    //FileSystemController    *fsc;

signals:

    void openDefaultSetupSignal(QString* _fp);

};

#endif // SETUPMANAGER_H
