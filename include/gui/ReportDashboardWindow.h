#pragma once

#include <QWidget>
#include <QComboBox>
#include <QDateEdit>
#include <QPushButton>
#include <QTextBrowser>
#include <QLabel>

class ReportDashboardWindow : public QWidget
{
    Q_OBJECT

private:
    QComboBox* m_reportSelector;
    QDateEdit* m_fromDate;
    QDateEdit* m_toDate;

    QPushButton* m_generateBtn;
    QPushButton* m_exportBtn;

    QTextBrowser* m_preview;
    QLabel* m_status;

public:
    explicit ReportDashboardWindow(QWidget *parent = nullptr);
    ~ReportDashboardWindow();

private slots:
    void generateReport();
    void exportCSV();
};