#include "kqcontroller.h"
#include <QApplication>

#include "./kqcontroller.h"
#include "iostream"

int main(int argc, char *argv[])
{
//    QApplication a(argc, argv);
//    KQController w;
//    w.show();

//    QApplication app(argc, argv);
//    KQController* kqcontroller;
//    kqcontroller->getInstance()->start();
//    return app.exec();

//    return a.exec();

    try{


        QApplication app(argc, argv);
        KQController* kqcontroller;

        QSharedMemory sharedMemory;

        sharedMemory.lock();
        sharedMemory.setKey("KQCONTROLLER");
        sharedMemory.unlock();

        if (sharedMemory.attach()){
            Sleep(5000);
            app.exit();
        }
        else
        {
            //not KQController instance running
            // create shared memory.
            if (!sharedMemory.create(1)) qDebug("Unable to create single instance.");
            else kqcontroller->getInstance()->start();

            return app.exec();
        }

    }
    catch( const exception& e )
    {
      cerr << "Exception: " << e.what() << endl;
    }

}

