#ifndef SETUP_H
#define SETUP_H

#include <QObject>
#include "iostream"
#include <QtXml>

class Setup: public QObject{

    Q_OBJECT

public:
    Setup(QString* _name){init(_name);}
    Setup() {init(new QString("setup default name"));}
    ~Setup(){}

    void init(QString* _name){
        setName(_name);
        setSaved(false);
        setFilePath(new QString("Ruta"));
    }

    QString* getName(){return name;}
    void setName(QString* _name){name = _name;}

    bool isSaved(){return saved;}
    void setSaved(bool _saved){saved = _saved;}

    QString* getFilePath(){return filePath;}
    void setFilePath(QString* _fp){filePath = _fp;}


private:
    QString*    name;
    QString*    filePath;
    bool        saved;

};

#endif // SETUP_H
