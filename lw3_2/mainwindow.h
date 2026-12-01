#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "numbersmodel.h"

class QLineEdit;
class QSpinBox;
class QSlider;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(NumbersModel &model, QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onAChanged(int value);
    void onBChanged(int value);
    void onCChanged(int value);

    void onLeAFinished();
    void onLeBFinished();
    void onLeCFinished();

private:
    void showValues();
    void showNumber(QLineEdit *edit, QSpinBox *spin, QSlider *slider, int value);
    int readNumber(QLineEdit *edit, int current) const;

    Ui::MainWindow *ui;
    NumbersModel &_model;
    bool _updating = false;
};

#endif
