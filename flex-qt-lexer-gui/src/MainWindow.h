#pragma once
#include <QMainWindow>
#include <QPlainTextEdit>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include <vector>

namespace FlexQt { struct Token; } 

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void analyze();
    void loadSample();
    void clearAll();
    void exportCSV();

private:
    QPlainTextEdit* editor_;
    QTableWidget* table_;
    QLabel* status_;

    void populateTable(const std::vector<FlexQt::Token>& tokens);
};
