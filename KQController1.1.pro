#-------------------------------------------------
#
# Project created by QtCreator 2016-06-30T08:42:24
#
#-------------------------------------------------

QT       += core gui
QT       += xml
#QT       += testlib
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets


# GPIB driver selection
# Uncomment proper driver selection
# Comment both for test mode only
#CONFIG += adlink_usb
CONFIG += ni_pci
CONFIG += console


TARGET = KQController
TEMPLATE = app


SOURCES += main.cpp\
        kqcontroller.cpp \
    views/mainwindow.cpp \
    controllers/viewController.cpp \
    views/viewFactory.cpp \
    models/measureSetup.cpp \
    views/errorView.cpp \
    views/exitView.cpp \
    views/feedBackview.cpp \
    views/measureProgressView.cpp \
    views/openView.cpp \
    views/saveSetupConfirmationView.cpp \
    views/saveView.cpp \
    views/selectMeasureResultFilePathView.cpp \
    views/aboutView.cpp \
    views/instrumentsConfigurationView.cpp \
    controllers/logicController.cpp \
    models/setupManager.cpp \
    models/setupFactory.cpp \
    models/measure/measureStepsSetup.cpp \
    models/instrumentsSetup.cpp \
    models/instrumentSetup.cpp \
    models/keithley2410Setup.cpp \
    models/quadtech7600setup.cpp \
    models/InstrumentsConfiguration/keithleyMeasure.cpp \
    models/InstrumentsConfiguration/keithleySource.cpp \
    gpib/scpi.cpp \
    gpib/gpib.cpp \
    instruments/keithley2410.cpp \
    models/measure/measureManager.cpp \
    models/measure/measureResult.cpp \
    controllers/instrumentsController.cpp \
    models/measure/myDoubleValidator.cpp \
    instruments/quadTech7600.cpp \
    views/infoView.cpp \
    controllers/fileSystemController.cpp \
    gpib/parallelCommunications/gpib/gpibPort.cpp \
    gpib/SCPICommandFactory.cpp \
    views/overwriteFileView.cpp

HEADERS  += kqcontroller.h \
    controllers/viewController.h \
    controllers/Controller.h \
    controllers/logicController.h \
    views/viewFactory.h \
    views/View.h \
    views/mainwindow.h \
    views/errorView.h \
    views/exitView.h \
    views/feedBackview.h \
    views/measureProgressView.h \
    views/openView.h \
    views/saveSetupConfirmationView.h \
    views/saveView.h \
    views/selectMeasureResultFilePathView.h \
    views/aboutView.h \
    views/instrumentsConfigurationView.h \
    models/Setup.h \
    models/measureSetup.h \
    models/ValidInstrumentsParameters.h \
    models/mathematics.h \
    models/setupManager.h \
    models/setupFactory.h \
    models/instrumentsSetup.h \
    models/instrumentSetup.h \
    models/keithley2410Setup.h \
    models/quadtech7600setup.h \
    models/InstrumentsConfiguration/keithleyMeasure.h \
    models/InstrumentsConfiguration/keithleySource.h \
    models/measure/measureManager.h \
    models/measure/measureResult.h \
    models/measure/measureStepsSetup.h \
    instruments/Instrument.h \
    instruments/GPIBInstrument.h \
    instruments/keithley2410.h \
    gpib/scpi.h \
    gpib/gpib_user.h \
    gpib/Adgpib.h \
    gpib/gpib.h \
    gpib/ni488.h \
    controllers/instrumentsController.h \
    models/measure/myDoubleValidator.h \
    instruments/quadTech7600.h \
    views/infoView.h \
    controllers/fileSystemController.h \
    maths/converters/numericalDataFormatConverter.h \
    maths/dataFormat/floatingPointTools.h \
    maths/customDecimalPoint.h \
    debugTools/debug.h \
    gpib/parallelCommunications/gpib/gpibPort.h \
    gpib/parallelCommunications/parallelport.h \
    gpib/parallelCommunications/communicationPort.h \
    gpib/SCPICommandFactory.h \
    views/overwriteFileView.h




OTHER_FILES += $$PWD/gpib/gpib-32.obj

adlink_usb{
    # Driver's library setting
    CONFIG += ADLINK_USB_GPIB
    # Driver's includes
    DEFINES += AD_GPIB
}

ni_pci{
    # Driver's library setting
    CONFIG += NI_PCI_GPIB
    # Driver's includes
    DEFINES += NI_PCI_GPIB
}

win32:ADLINK_USB_GPIB {
    LIBS += $$quote(C:/ADLINK/ADL-GPIB/Lib/gpib-32.dll)
    LIBS += $$quote(C:/ADLINK/ADL-GPIB/Lib/gpib-32.lib)
}

win32:NI_PCI_GPIB {
    LIBS += $$PWD/gpib/gpib-32.obj
}
