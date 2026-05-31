#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel> 
#include <QDebug> 
#include <QPushButton> 
#include "client.h"

MainWindow::MainWindow() {

    m_client = std::make_unique<Client>(this);

    setWindowTitle("Chess");
    setFixedSize(430, 750);  

    QWidget* central = new QWidget(this);
    setCentralWidget(central);
    
    QVBoxLayout* layout = new QVBoxLayout(central);

    QPushButton* button = new QPushButton("Новая игра", central);
    connect(button, &QPushButton::clicked, [this]() {
        onConnectButtonClicked();
    });

    button->setStyleSheet(R"(
        QPushButton {
            background-color: #313244;
            color: #cdd6f4;
            border: none;
            border-radius: 8px;
            padding: 12px 24px;
            font-size: 14px;
            font-weight: bold;
            font-family: 'Segoe UI';
        }
        QPushButton:hover {
            background-color: #45475a;
            color: #89b4fa;
        }
        QPushButton:pressed {
            background-color: #1e1e2e;
            padding-top: 14px;
            padding-bottom: 10px;
        }
    )");

    layout->addStretch();
    layout->addWidget(button, 0, Qt::AlignCenter);
}

MainWindow::~MainWindow() = default;


void MainWindow::onConnectButtonClicked() {
    qDebug() << "Button clicked!";
    m_client->connect("localhost", 3333);
}