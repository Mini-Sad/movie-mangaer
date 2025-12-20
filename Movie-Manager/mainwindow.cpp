#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QShortcut>
#include <QKeySequence>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Ctrl+Q shortcut
    QShortcut *quitShortcut = new QShortcut(QKeySequence("Ctrl+Q"), this);
    connect(quitShortcut, &QShortcut::activated, this, &MainWindow::close);
}

MainWindow::~MainWindow()
{
    delete ui;
}

