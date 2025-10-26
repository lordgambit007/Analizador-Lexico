#include "MainWindow.h"
#include "LexerWrapper.h"
#include "Token.h"

#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QFileDialog>
#include <QMessageBox>
#include <QHeaderView>
#include <QTextStream>
#include <QFile>

using namespace FlexQt;

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    auto* central = new QWidget(this);
    auto* v = new QVBoxLayout(central);

    auto* topRow = new QHBoxLayout();
    auto* btnAnalyze = new QPushButton("Analizar");
    auto* btnSample  = new QPushButton("Cargar ejemplo");
    auto* btnClear   = new QPushButton("Limpiar");
    auto* btnExport  = new QPushButton("Exportar CSV");
    topRow->addWidget(btnAnalyze);
    topRow->addWidget(btnSample);
    topRow->addWidget(btnClear);
    topRow->addWidget(btnExport);
    topRow->addStretch();

    editor_ = new QPlainTextEdit();
    editor_->setPlaceholderText("Escribe o pega el código aquí...");
    editor_->setTabChangesFocus(false);
    QFont f("Consolas");
    f.setStyleHint(QFont::Monospace);
    editor_->setFont(f);
    editor_->setMinimumHeight(220);

    table_ = new QTableWidget(0, 4);
    table_->setHorizontalHeaderLabels({"Tipo", "Lexema", "Línea", "Columna"});
    table_->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    table_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    table_->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    table_->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);

    status_ = new QLabel("Listo");

    v->addLayout(topRow);
    v->addWidget(editor_);
    v->addWidget(table_, 1);
    v->addWidget(status_);
    setCentralWidget(central);

    connect(btnAnalyze, &QPushButton::clicked, this, &MainWindow::analyze);
    connect(btnSample,  &QPushButton::clicked, this, &MainWindow::loadSample);
    connect(btnClear,   &QPushButton::clicked, this, &MainWindow::clearAll);
    connect(btnExport,  &QPushButton::clicked, this, &MainWindow::exportCSV);

    setWindowTitle("Analizador Léxico (Flex + Qt)");
    resize(900, 700);
}

void MainWindow::populateTable(const std::vector<Token>& tokens) {
    table_->setRowCount(0);
    table_->setSortingEnabled(false);
    for (const auto& tk : tokens) {
        int row = table_->rowCount();
        table_->insertRow(row);
        table_->setItem(row, 0, new QTableWidgetItem(tokenTypeName(tk.type)));
        table_->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(tk.lexeme)));
        table_->setItem(row, 2, new QTableWidgetItem(QString::number(tk.line)));
        table_->setItem(row, 3, new QTableWidgetItem(QString::number(tk.column)));
    }
    table_->setSortingEnabled(true);
    status_->setText(QString("Tokens: %1").arg(table_->rowCount()));
}

void MainWindow::analyze() {
    auto text = editor_->toPlainText().toStdString();
    auto tokens = LexerWrapper::scan(text);
    populateTable(tokens);
}

void MainWindow::loadSample() {
    const char* sample =
        "int main() {\n"
        "  // Comentario de una línea\n"
        "  float x = 3.14;\n"
        "  if (x >= 1.0) {\n"
        "    x = x + 1;\n"
        "  } else {\n"
        "    x = 0;\n"
        "  }\n"
        "}\n";
    editor_->setPlainText(QString::fromUtf8(sample));
    status_->setText("Ejemplo cargado");
}

void MainWindow::clearAll() {
    editor_->clear();
    table_->setRowCount(0);
    status_->setText("Limpio");
}

void MainWindow::exportCSV() {
    QString path = QFileDialog::getSaveFileName(this, "Guardar tokens como CSV", "tokens.csv", "CSV (*.csv)");
    if (path.isEmpty()) return;
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "No se pudo escribir el archivo.");
        return;
    }
    QTextStream out(&file);
    out << "Tipo,Lexema,Linea,Columna\n";
    for (int r = 0; r < table_->rowCount(); ++r) {
        auto t = table_->item(r, 0)->text();
        auto l = table_->item(r, 1)->text();
        auto ln = table_->item(r, 2)->text();
        auto c = table_->item(r, 3)->text();
        // Escape quotes
        l.replace("\"", "\"\"");
        out << t << ",\"" << l << "\"," << ln << "," << c << "\n";
    }
    file.close();
    status_->setText("CSV exportado");
}
