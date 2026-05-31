#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "client.h"

class MainWindow : public QMainWindow {
    Q_OBJECT 

public:
    MainWindow();
    ~MainWindow();

private slots:
    void onConnectButtonClicked();

private:
    std::unique_ptr<Client> m_client;
};

#endif // MAINWINDOW_H