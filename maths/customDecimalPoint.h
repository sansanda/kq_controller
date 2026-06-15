#ifndef CUSTOMDECIMALPOINT_H
#define CUSTOMDECIMALPOINT_H

#include <QString>
#include <QLocale>

class CustomDecimalPoint{

public:

    CustomDecimalPoint(){}
    ~CustomDecimalPoint(){}

    static QString changeDecimalPoint(double num, QString yourDecimalPointChar, QString groupSeparator = 0)
    {
        const QLocale & cLocale = QLocale::c();
        QString ss = cLocale.toString(num, 'E');
        ss.replace(cLocale.groupSeparator(), groupSeparator);
        ss.replace(cLocale.decimalPoint(), yourDecimalPointChar);

        return ss;
    }

};

#endif // CUSTOMDECIMALPOINT_H
