#pragma once

#include <QWidget>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>

class TicketingWindow : public QWidget
{
    Q_OBJECT

private:
    QComboBox* m_tripSelector;
    QComboBox* m_fareType;
    QComboBox* m_paymentMethod;

    QLineEdit* m_passengerName;

    QPushButton* m_issueBtn;
    QLabel* m_statusLabel;

private slots:
    void issueTicket();

public:
    explicit TicketingWindow(QWidget *parent = nullptr);
};