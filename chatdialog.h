#ifndef CHATDIALOG_H
#define CHATDIALOG_H

#include <QDialog>
#include <QTcpSocket>


enum MessageType {
    MSG_TYPE_TEXT = 0,
    MSG_TYPE_FILE = 1
};

// 消息头结构（与服务器一致）
#pragma pack(push,1)
struct MessageHeader {
    MessageType msg_type;
    uint32_t data_len;
    char filename[256];
};
#pragma pack(pop)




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
    void on_btnSendFile_clicked();

private:
    Ui::ChatDialog *ui;
    QTcpSocket* m_sock;
    MessageHeader header;
};
#endif // CHATDIALOG_H
