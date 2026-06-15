#include "viewFactory.h"
#include <iostream>

ViewFactory::ViewFactory(){}
ViewFactory::~ViewFactory(){}

/**
 * @brief Creates the desired view in depending on the given integer value
 * @param integer value that defines which view will be the next (0 for MainWindowV, 1 for ExitViewV, 2 for SaveViewV,
 *        3 for OpenViewV, 4 for FeedBackViewV, 5 for ErrorViewV, 12 for SaveSetupConfirmationViewV,
 *        13 for selectMeasureResultFilePathV, 14 for measureProgressV, 15 for configureMeasureProgressV,
 *        16 for configureInstrumentsSetupV, 17 for AboutViewV and 19 for InfoViewV).
 * @param QString parameter with the message to show in the new view.
 * @param Setup parameter with the actual setup (only necessary for 16, configureInstrumentsSetupV)
 * @return View parameter with the desired view to show.
 */
View* ViewFactory::createView(int viewType, QString* _message, Setup* _is)
{
#if DEBUG == 1
    std::cout<<"View Factory: createView: creating the demanded window view...."<<std::endl;
#endif

    switch(viewType){
    case MainWindowV:{
        return new MainWindow(new QString("MainWindow"), _message, new QString("DefaultAction"));
        break;
    }
    case OpenViewV:{
        return new OpenView(new QString("OpenView"), _message, new QString("DefaultAction"));
        break;
    }
    case ExitViewV:{
        return new ExitView(new QString("ExitView"), _message, new QString("DefaultAction"));
        break;
    }
    case SaveViewV:{
        return new SaveView(new QString("SaveView"), _message, new QString("DefaultAction"));
        break;
    }
    case SaveSetupConfirmationViewV:{
        return new SaveSetupConfirmationView(new QString("SaveSetupConfirmationView"), _message, new QString("DefaultAction"));
        break;
    }
    case configureInstrumetsSetupV:{
        return new InstrumentsConfigurationView(new QString("InstrumentsConfigurationView"), _message, new QString("DefaultAction"),(MeasureSetup*)_is);
        break;
    }
    case selectMeasureResultFilePathV:{
        return new SelectMeasureResultFilePathView(new QString("Select Measure Result File Path View, "), _message, new QString("DefaultAction"),new QString("DefaultPath"));
        break;
    }
    case measureProgressV:{
        return new MeasureProgressView(new QString("Measure Progress View"), _message, new QString("DefaultAction"));
        break;
    }
    case FeedBackViewV:{
        return new FeedbackView(new QString("FeedBackViewV"),_message,new QString("DefaultAction"));
        break;
    }
    case ErrorViewV:{
        return new ErrorView(new QString("ErrorViewV"),_message,new QString("DefaultAction"));
        break;
    }
    case AboutViewV:{
        return new AboutView(new QString("AboutViewV"),_message,new QString("DefaultAction"));
        break;
    }
    case InfoViewV:{
        return new InfoView(new QString("InfoViewV"), _message,new QString("DefaultAction"));
    }
    case OverwriteViewV:{
        return new OverwriteFileView(new QString("OverwriteViewV"), _message, new QString("DefaultAction"));
    }
    default:{
        return new MainWindow(new QString("MainWindow"),_message,new QString("DefaultAction"));
    }
    }

}
