#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel> 


MainWindow::MainWindow() {
    setWindowTitle("Chess");
    setFixedSize(800, 850);  

    QWidget* central = new QWidget(this);
    setCentralWidget(central);
    
    QHBoxLayout* layout = new QHBoxLayout(central);
    QLabel* label1 = new QLabel("Some text"); 
    QLabel* label2 = new QLabel("Some text"); 
    QLabel* label3 = new QLabel("Some text"); 


    layout->addWidget(label1); 
    layout->addWidget(label2);
    layout->addWidget(label3);
}

MainWindow::~MainWindow() {
   
}