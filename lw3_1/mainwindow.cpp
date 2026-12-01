#include "mainwindow.h"
#include "paintbox.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setCentralWidget(new PaintBox(this));
    resize(800, 600);
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);

    setWindowTitle(QString("Круги на форме. Размер: %1 x %2").arg(event->size().width()).arg(event->size().height()));
}