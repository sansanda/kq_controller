#ifndef VIEW_H
#define VIEW_H

#include <QObject>

#include <QDialog>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QGridLayout>
#include <iostream>

class View : public QDialog
{
    Q_OBJECT

public:
protected:
    QDialog* viewController;

private:

    QString* name;
    QString* message;
    QString* launcherAction;

//Constructor and destructors
public:
    View(QString* _name, QString* _message, QString* _launcherAction)
    {
        setName(_name);
        setMessage(_message);
        setLauncherAction(_launcherAction);
        setViewController(this);
    }
    ~View(){}

//Methods
public:
    QString* getName(){return name;}
    QString* getMessage(){return message;}
    QString* getLauncherAction(){return launcherAction;}

    void setName(QString* _name){name = _name;}
    void setMessage(QString* _message){message = _message;}
    void setLauncherAction(QString* _launcherAction){launcherAction = _launcherAction;}

    virtual void setViewController(QDialog* ){}

protected:

    virtual void linkSignalsToViewController(){}

};

#endif // VIEW_H
