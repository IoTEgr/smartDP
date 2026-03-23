#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtMqtt/qmqttclient.h>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void onConnected();
    void onError(QMqttClient::ClientError error);
    void onDisconnected();
    void onMessageReceived(const QMqttMessage &msg);

private slots:

    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_4_clicked();

private:
    Ui::MainWindow *ui;
    QMqttClient *client;
    QString mqtturl = QString("fc391b9718.st1.iotda-device.cn-east-3.myhuaweicloud.com");
    QString clientid = QString("6739d9160c504e29c714d157_window_0_0_2024111712");
    QString username = QString("6739d9160c504e29c714d157_window");
    QString password = QString("9ae56a3a7a2caaa589a0ab36390f33b170ed33430b88bc55881cf9211d17e3b1");
    QString subtopic = QString("data");
    QString pubtopic = QString("$oc/devices/"+username+"/sys/messages/up");
    quint16 mqttport = 1883;
};
#endif // MAINWINDOW_H
