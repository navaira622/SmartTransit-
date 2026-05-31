#include "gui/TicketingWindow.h"

#include <QVBoxLayout>
#include <QMessageBox>

TicketingWindow::TicketingWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("Ticketing System");
    resize(450, 350);

    auto* layout = new QVBoxLayout(this);

    m_tripSelector = new QComboBox(this);
    m_fareType = new QComboBox(this);
    m_paymentMethod = new QComboBox(this);

    m_passengerName = new QLineEdit(this);

    m_issueBtn = new QPushButton("Issue Ticket", this);
    m_statusLabel = new QLabel("Fill details to issue ticket", this);

    m_tripSelector->addItems({"Trip 1 - City Loop - 10:00", "Trip 2 - Metro Connector - 12:00", "Trip 3 - Airport Express - 14:30"});
    m_fareType->addItems({"Standard", "Student", "VIP"});
    m_paymentMethod->addItems({"Cash", "Card", "Wallet"});

    layout->addWidget(new QLabel("Passenger Name"));
    layout->addWidget(m_passengerName);

    layout->addWidget(new QLabel("Trip"));
    layout->addWidget(m_tripSelector);

    layout->addWidget(new QLabel("Fare Type"));
    layout->addWidget(m_fareType);

    layout->addWidget(new QLabel("Payment Method"));
    layout->addWidget(m_paymentMethod);

    layout->addWidget(m_issueBtn);
    layout->addWidget(m_statusLabel);

    connect(m_issueBtn, &QPushButton::clicked,
            this, &TicketingWindow::issueTicket);
}

void TicketingWindow::issueTicket()
{
    try
    {
        if (m_passengerName->text().isEmpty())
        {
            throw std::runtime_error("Passenger name cannot be empty");
        }

        QString msg = "Ticket Issued:\n"
                      "Passenger: " + m_passengerName->text() + "\n"
                                                  "Trip: " + m_tripSelector->currentText() + "\n"
                                                        "Fare: " + m_fareType->currentText() + "\n"
                                                    "Payment: " + m_paymentMethod->currentText();

        QMessageBox::information(this, "Success", msg);

        m_statusLabel->setText("Ticket issued successfully");
    }
    catch (const std::exception& e)
    {
        QMessageBox::critical(this, "Error", e.what());
    }
}