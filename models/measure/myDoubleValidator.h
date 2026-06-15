#ifndef MYDOUBLEVALIDATOR_H
#define MYDOUBLEVALIDATOR_H

#include <QValidator>
#include <QDoubleValidator>
#include "iostream"

class MyDoubleValidator: public QDoubleValidator{

public:

    MyDoubleValidator(double bottom, double top, int decimals, QObject* parent = 0) :
        QDoubleValidator(bottom, top, decimals, parent)
    {
    }

    /**
     * @brief QDoubleValidator redefinition
     * @param QString parameter to be evaluated
     * @param integer parameter with the number of decimals of the double value in the QString parameter
     * @return QValidator State (Acceptable, Invalid or Intermediate)
     */
    QValidator::State validate(QString &s, int &i) const
        {
            if (s.isEmpty() /*|| s == "-" */|| s.toDouble() == 0) {
                return QValidator::Intermediate;
            }


//            QChar decimalPoint = locale().decimalPoint();

//            if(s.indexOf(decimalPoint) != -1){
//                int charsAfterPoint = s.length() - s.indexOf(decimalPoint) - 1;

//                if (charsAfterPoint > decimals()){
//                    return QValidator::Invalid;
//                }
//            }

            bool ok = false;
            double d = s.toDouble(&ok);
//            double d = locale().toDouble(s, &ok);

            if (ok and d >= bottom() and d <= top()) {
                return QValidator::Acceptable;
            } else {
                return QValidator::Invalid;
            }
        }

};

#endif // MYDOUBLEVALIDATOR_H
