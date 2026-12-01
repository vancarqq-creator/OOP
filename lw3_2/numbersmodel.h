#ifndef NUMBERSMODEL_H
#define NUMBERSMODEL_H

#include <QObject>

class NumbersModel : public QObject
{
    Q_OBJECT

public:
    explicit NumbersModel(QObject *parent = nullptr);
    ~NumbersModel() override;

    int minimum() const;
    int maximum() const;

    int a() const;
    int b() const;
    int c() const;

    void setA(int value);
    void setB(int value);
    void setC(int value);

signals:
    void changed();

private:
    int limit(int value) const;
    void apply(int a, int b, int c);
    void load();
    void save() const;
    static QString filePath();

    static constexpr int MIN_VALUE = 0;
    static constexpr int MAX_VALUE = 100;

    int _a;
    int _b;
    int _c;
};

#endif
