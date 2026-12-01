#include "numbersmodel.h"

#include <QCoreApplication>
#include <QFile>
#include <QTextStream>

NumbersModel::NumbersModel(QObject *parent) : QObject(parent), _a(10), _b(50), _c(90)
{
    load();
}

NumbersModel::~NumbersModel()
{
    save();
}

int NumbersModel::minimum() const
{
    return MIN_VALUE;
}

int NumbersModel::maximum() const
{
    return MAX_VALUE;
}

int NumbersModel::a() const
{
    return _a;
}

int NumbersModel::b() const
{
    return _b;
}

int NumbersModel::c() const
{
    return _c;
}

void NumbersModel::setA(int value)
{
    const int a = limit(value);
    const int b = qMax(_b, a);
    const int c = qMax(_c, b);
    apply(a, b, c);
}

void NumbersModel::setB(int value)
{
    const int b = qBound(_a, value, _c);
    apply(_a, b, _c);
}

void NumbersModel::setC(int value)
{
    const int c = limit(value);
    const int b = qMin(_b, c);
    const int a = qMin(_a, b);
    apply(a, b, c);
}

int NumbersModel::limit(int value) const
{
    return qBound(MIN_VALUE, value, MAX_VALUE);
}

void NumbersModel::apply(int a, int b, int c)
{
    if (a == _a && b == _b && c == _c)
        return;

    _a = a;
    _b = b;
    _c = c;
    emit changed();
}

void NumbersModel::load()
{
    QFile file(filePath());
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    int a = 0;
    int b = 0;
    int c = 0;
    QTextStream in(&file);
    in >> a >> b >> c;
    if (in.status() != QTextStream::Ok)
        return;

    a = limit(a);
    c = qMax(limit(c), a);
    b = qBound(a, b, c);

    _a = a;
    _b = b;
    _c = c;
}

void NumbersModel::save() const
{
    QFile file(filePath());
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream out(&file);
    out << _a << "\n" << _b << "\n" << _c << "\n";
}

QString NumbersModel::filePath()
{
    return QCoreApplication::applicationDirPath() + "/numbers.txt";
}
