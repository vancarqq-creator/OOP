#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(NumbersModel &model, QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow), _model(model)
{
    ui->setupUi(this);

    const int min = _model.minimum();
    const int max = _model.maximum();
    ui->spinA->setRange(min, max);
    ui->spinB->setRange(min, max);
    ui->spinC->setRange(min, max);
    ui->sliderA->setRange(min, max);
    ui->sliderB->setRange(min, max);
    ui->sliderC->setRange(min, max);

    connect(&_model, &NumbersModel::changed, this, &MainWindow::showValues);

    connect(ui->spinA, &QSpinBox::valueChanged, this, &MainWindow::onAChanged);
    connect(ui->sliderA, &QSlider::valueChanged, this, &MainWindow::onAChanged);
    connect(ui->spinB, &QSpinBox::valueChanged, this, &MainWindow::onBChanged);
    connect(ui->sliderB, &QSlider::valueChanged, this, &MainWindow::onBChanged);
    connect(ui->spinC, &QSpinBox::valueChanged, this, &MainWindow::onCChanged);
    connect(ui->sliderC, &QSlider::valueChanged, this, &MainWindow::onCChanged);

    connect(ui->leA, &QLineEdit::editingFinished, this, &MainWindow::onLeAFinished);
    connect(ui->leB, &QLineEdit::editingFinished, this, &MainWindow::onLeBFinished);
    connect(ui->leC, &QLineEdit::editingFinished, this, &MainWindow::onLeCFinished);

    showValues();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onAChanged(int value)
{
    if (_updating)
        return;
    _model.setA(value);
    showValues();
}

void MainWindow::onBChanged(int value)
{
    if (_updating)
        return;
    _model.setB(value);
    showValues();
}

void MainWindow::onCChanged(int value)
{
    if (_updating)
        return;
    _model.setC(value);
    showValues();
}

void MainWindow::onLeAFinished()
{
    _model.setA(readNumber(ui->leA, _model.a()));
    showValues();
}

void MainWindow::onLeBFinished()
{
    _model.setB(readNumber(ui->leB, _model.b()));
    showValues();
}

void MainWindow::onLeCFinished()
{
    _model.setC(readNumber(ui->leC, _model.c()));
    showValues();
}

void MainWindow::showValues()
{
    _updating = true;
    showNumber(ui->leA, ui->spinA, ui->sliderA, _model.a());
    showNumber(ui->leB, ui->spinB, ui->sliderB, _model.b());
    showNumber(ui->leC, ui->spinC, ui->sliderC, _model.c());
    _updating = false;
}

void MainWindow::showNumber(QLineEdit *edit, QSpinBox *spin, QSlider *slider, int value)
{
    edit->setText(QString::number(value));
    spin->setValue(value);
    slider->setValue(value);
}

int MainWindow::readNumber(QLineEdit *edit, int current) const
{
    bool ok = false;
    const int value = edit->text().toInt(&ok);
    return ok ? value : current;
}
