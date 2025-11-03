#include "chatdialog.h"
#include "ui_chatdialog.h"

ChatDialog::ChatDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ChatDialog)
{
    ui->setupUi(this);

    ui->btnSend->setEnabled(false);

    m_sock = new QTcpSocket(this);

    connect(m_sock, &QTcpSocket::connected, this, &ChatDialog::connectSuccess);
    connect(m_sock, &QTcpSocket::readyRead, this, &ChatDialog::recvMsg);
    connect(m_sock, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::error), this, &ChatDialog::errorHandle);

    ui->edtReconrd->appendPlainText("[系统] 正在连接服务器，请稍侯...\n");
    m_sock->connectToHost("39.103.62.75", 8879);
}

ChatDialog::~ChatDialog()
{
    delete ui;
}

void ChatDialog::connectSuccess()
{
    ui->edtReconrd->appendPlainText("[系统] 连接服务器成功！\n\n");
    ui->btnSend->setEnabled(true);
}

void ChatDialog::errorHandle(QAbstractSocket::SocketError socketError)
{
    ui->edtReconrd->appendPlainText("[系统] 连接服务器失败！\n\n");
    ui->btnSend->setEnabled(false);
    m_sock->connectToHost("39.103.76.61", 8879);
}

void ChatDialog::recvMsg()
{
    QByteArray data = m_sock->readAll();

    ui->edtReconrd->appendPlainText(QString::fromUtf8(data) + "\n\n");
}


void ChatDialog::on_btnSend_clicked()
{
    QString msg = ui->edtMsg->toPlainText();

    m_sock->write(msg.toUtf8());

}
