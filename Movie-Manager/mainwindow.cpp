#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "moviemanager.h"

#include <QKeySequence>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    auto *model = new MovieManager(this);
    ui->listView->setModel(model);

    setupActions();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupActions()
{
    // Ctrl+Q shortcut
    QAction *quitAction = new QAction(QObject::tr("&Quit"), this);
    quitAction->setShortcut(QKeySequence::Quit);
    connect(quitAction, &QAction::triggered, this, &QWidget::close);
    this->addAction(quitAction);

    // Ctrl+F shortcut
    QAction *searchAction = new QAction(QObject::tr("&Search"), this);
    searchAction->setShortcut(QKeySequence::Find);
    connect(searchAction, &QAction::triggered, ui->searchBar, qOverload<>(&QWidget::setFocus));
    this->addAction(searchAction);

    // Ctrl+N shortcut
    // QAction *newAction = new QAction(QObject::tr("&New"), this);
    // newAction->setShortcut(QKeySequence::New);
    // connect(newAction, &QAction::triggered, , );
    // this->addAction(newAction);
}
