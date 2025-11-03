#ifndef CHATDIALOG_H
#define CHATDIALOG_H

#include <QDialog>
#include <QTcpSocket>

QT_BEGIN_NAMESPACE
namespace Ui { class ChatDialog; }
QT_END_NAMESPACE

class ChatDialog : public QDialog
{
    Q_OBJECT

public:
    ChatDialog(QWidget *parent = nullptr);
    ~ChatDialog();

private slots:
    void connectSuccess();
    void errorHandle(QAbstractSocket::SocketError socketError);
    void recvMsg();

    void on_btnSend_clicked();

private:
    Ui::ChatDialog *ui;
    QTcpSocket* m_sock;
};
#endif // CHATDIALOG_H
