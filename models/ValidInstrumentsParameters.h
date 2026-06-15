#ifndef VALIDINSTRUMENTSPARAMETERS_H
#define VALIDINSTRUMENTSPARAMETERS_H

#include <QtGlobal>
#include "limits.h"
#include <QDoubleValidator>
#include "float.h"


const int gpibAddr_MaxValue = 30;
const int gpibAddr_minValue = 1;

//Keithley
const double k2410_StartValue_Max = 800;
const double k2410_StartValue_Min = -800;

const double k2410_StopVoltage_Max = 800;
const double k2410_StopVoltage_Min = -800;

const int k2410_nPoints_Max = 1001;
const int k2410_nPoints_Min = 1;

const double k2410_Compliance_Max = 1.05;
const double k2410_Compliance_Min = 0.000001;

const double k2410_SweepDelay_Max = 9999.999;
const double k2410_SweepDelay_Min = 0;

const int k2410_FilterCount_Max = 100;
const int k2410_FilterCount_Min = 1;

//Quadtech
const double q7600_Frequency_Max = 2000000;
const double q7600_Frequency_Min = 10;

const int q7600_DelayTime_Max = 2147483647/*4294967296*/;
const int q7600_DelayTime_Min = 0;

const double q7600_VoltageAmplitude_Max = 5;
const double q7600_VoltageAmplitude_Min = 0.02;

const double q7600_CurrentAmplitude_Max = 0.1;
const double q7600_CurrentAmplitude_Min = 0.00025;

const int q7600_AverageMeasure_Max = 1000;
const int q7600_AverageMeasure_Min = 1;

const int q7600_StabilizationTime_Max = 1000;
const int q7600_StabilizationTime_Min = 0;


const int ASCII_DATA_FORMAT_BYTES_PER_ELEMENT = 14;

const int SINGLEPRECISION_DATA_FORMAT_BYTES_PER_ELEMENT = 4;
const int SINGLEPRECISION_DATA_FORMAT_BYTES_OF_TERMINATOR = 1;
const int SINGLEPRECISION_DATA_FORMAT_BYTES_OF_HEADER = 2;

const int NUMBER_OF_DATA_ELEMENTS_MAX = 5;

const int NUMBER_OF_POINTS_PER_SWEEP_MAX = 2499;
const int NUMBER_OF_POINTS_PER_SWEEP_MIN = 2;
const int NUMBER_OF_POINTS_PER_SWEEP_DEFAULT = 101;

const int READBUFFER_SIZE_DEFAULT = NUMBER_OF_POINTS_PER_SWEEP_DEFAULT*NUMBER_OF_DATA_ELEMENTS_MAX*SINGLEPRECISION_DATA_FORMAT_BYTES_PER_ELEMENT
        + SINGLEPRECISION_DATA_FORMAT_BYTES_OF_HEADER + SINGLEPRECISION_DATA_FORMAT_BYTES_OF_TERMINATOR;

const int READBUFFER_SIZE_MAX = NUMBER_OF_POINTS_PER_SWEEP_MAX*NUMBER_OF_DATA_ELEMENTS_MAX*SINGLEPRECISION_DATA_FORMAT_BYTES_PER_ELEMENT
                                + SINGLEPRECISION_DATA_FORMAT_BYTES_OF_HEADER + SINGLEPRECISION_DATA_FORMAT_BYTES_OF_TERMINATOR;

const int READBUFFER_SIZE_MIN = NUMBER_OF_POINTS_PER_SWEEP_MIN*NUMBER_OF_DATA_ELEMENTS_MAX*SINGLEPRECISION_DATA_FORMAT_BYTES_PER_ELEMENT
        + SINGLEPRECISION_DATA_FORMAT_BYTES_OF_HEADER + SINGLEPRECISION_DATA_FORMAT_BYTES_OF_TERMINATOR;


const double NPLC_MIN = 0.01;
const double NPLC_MAX = 10;
const double NPLC_DEFAULT = 1;

const double NPLC_FOR2430_MIN = 0.01;
const double NPLC_FOR2430_MAX = 0.1;
const double NPLC_FOR2430_DEFAULT = 0.1;


#endif // VALIDINSTRUMENTSPARAMETERS_H
