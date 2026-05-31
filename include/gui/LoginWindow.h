#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QComboBox>
#include <QLabel>

class LoginWindow : public QWidget
{
    Q_OBJECT

private:
    QLineEdit* m_username;
    QLineEdit* m_password;
    QComboBox* m_roleSelector;
    QPushButton* m_loginBtn;
    QLabel* m_statusLabel;

public:
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();

signals:
    void loginSuccess(QString role, QString username);

private slots:
    void handleLogin();
};

#endif