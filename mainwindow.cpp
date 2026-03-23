#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    client = new QMqttClient(this);
    connect(client, &QMqttClient::connected, this, &MainWindow::onConnected);
    connect(client, &QMqttClient::errorChanged, this, &MainWindow::onError);
    connect(client, &QMqttClient::disconnected, this, &MainWindow::onDisconnected);
    client->setHostname(mqtturl);
    client->setPort(mqttport);
    client->setCleanSession(true);
    client->setKeepAlive(60);
    client->setUsername(username);
    client->setPassword(password);
    client->setClientId(clientid);
    client->connectToHost();
}

void MainWindow::onConnected() {
    qDebug() << "Connected to MQTT broker successfully!";
    QMqttSubscription *subscription = client->subscribe(subtopic);
    if (!subscription) {
        qDebug() << "Subscription failed."; // 订阅失败
    } else {
        qDebug() << "Subscription successful."; // 订阅成功

        // 连接订阅对象的信号以获取消息
        connect(subscription, &QMqttSubscription::messageReceived, this, &MainWindow::onMessageReceived);
    }
}

void MainWindow::onMessageReceived(const QMqttMessage &msg) {
    qDebug() << "Received message:" << msg.payload();
    QString data = QString::fromUtf8(msg.payload());

    // 检查消息的第一个字符，并更新相应的 UI 组件
    if (data.length() > 1) { // 确保消息长度足够
        if (data[0] == 't') {
            ui->label_2->setText(QString::number(data.mid(1).toFloat()) + "°C");
        } else if (data[0] == 'h') {
            ui->label_4->setText(QString::number(data.mid(1).toFloat()) + "%");
        } else if (data[0] == 'l') {
            ui->label_6->setText(QString::number(data.mid(1).toFloat()) + "lux");
        } else if (data[0] == 'v') {
            ui->label_11->setText(QString::number(data.mid(1).toFloat()) + "ppm");
        }

    }
}

void MainWindow::onError(QMqttClient::ClientError error) {
    qDebug() << "MQTT error occurred:" << error;
}

void MainWindow::onDisconnected() {
    qDebug() << "Disconnected from MQTT broker.";
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    if(ui->pushButton->text() == "关闭风扇"){
        ui->label_7->setPixmap(QPixmap(":/images/images/fanclose.png"));
        ui->pushButton->setText("打开风扇");
        client->publish(pubtopic,QByteArray("poff"),0);
    }
    else{
        ui->label_7->setPixmap(QPixmap(":/images/images/fanopen.png"));
        ui->pushButton->setText("关闭风扇");
        client->publish(pubtopic,QByteArray("pon"),0);
    }
}


void MainWindow::on_pushButton_2_clicked()
{
    if(ui->pushButton_2->text() == "关闭加热器"){
        ui->label_8->setPixmap(QPixmap(":/images/images/waterheater.png"));
        ui->pushButton_2->setText("打开加热器");
        client->publish(pubtopic,QByteArray("roff"),0);
    }
    else{
        ui->label_8->setPixmap(QPixmap(":/images/images/waterheateropen.png"));
        ui->pushButton_2->setText("关闭加热器");
        client->publish(pubtopic,QByteArray("ron"),0);
    }
}


void MainWindow::on_pushButton_3_clicked()
{
    if(ui->pushButton_3->text() == "关闭补光灯"){
        ui->label_9->setPixmap(QPixmap(":/images/images/ledsclose.png"));
        ui->pushButton_3->setText("打开补光灯");
        client->publish(pubtopic,QByteArray("loff"),0);
    }
    else{
        ui->label_9->setPixmap(QPixmap(":/images/images/ledsopen.png"));
        ui->pushButton_3->setText("关闭补光灯");
        client->publish(pubtopic,QByteArray("lon"),0);
    }
}


void MainWindow::on_pushButton_4_clicked()
{
    if(ui->pushButton_4->text() == "关闭抽水泵"){
        ui->label_12->setPixmap(QPixmap(":/images/images/waterpump.png"));
        ui->pushButton_4->setText("打开抽水泵");
        client->publish(pubtopic,QByteArray("coff"),0);
    }
    else{
        ui->label_12->setPixmap(QPixmap(":/images/images/waterpumpopen.png"));
        ui->pushButton_4->setText("关闭抽水泵");
        client->publish(pubtopic,QByteArray("con"),0);
    }
}

