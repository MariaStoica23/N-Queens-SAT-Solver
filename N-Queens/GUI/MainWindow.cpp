#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QDesktopServices>
#include <QUrl>
#include <QtConcurrent>
#include <QFuture>
#include <QFutureWatcher>

#include "Encoder.h"
#include "DimacsWriter.h"
#include "SATSolver.h"
#include "CNFVerifier.h"
#include "Decoder.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    ui.setupUi(this);

    setWindowTitle("N-Queens SAT Solver");
    setMinimumSize(800, 600);

    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout* mainLayout = new QVBoxLayout(central);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(15, 15, 15, 15);

    InitInputLayout(mainLayout);
    InitCenterLayout(mainLayout);
    InitStatusLayout(mainLayout);
    InitConnections();
}

MainWindow::~MainWindow()
{}

void MainWindow::InitInputLayout(QVBoxLayout* mainLayout) {
    QHBoxLayout* inputLayout = new QHBoxLayout();

    QLabel* nLabel = new QLabel("Number of queens:", this);
    m_spinBox = new QSpinBox(this);
    m_spinBox->setRange(1, 20);
    m_spinBox->setValue(4);

    m_solveButton = new QPushButton("Solve", this);
    m_openDimacsButton = new QPushButton("Open DIMACS", this);
    m_openDimacsButton->setEnabled(false);

    inputLayout->addWidget(nLabel);
    inputLayout->addWidget(m_spinBox);
    inputLayout->addWidget(m_solveButton);
    inputLayout->addWidget(m_openDimacsButton);
    inputLayout->addStretch();

    mainLayout->addLayout(inputLayout);
}

void MainWindow::InitCenterLayout(QVBoxLayout* mainLayout) {
    QSplitter* splitter = new QSplitter(Qt::Horizontal, this);

    m_boardWidget = new BoardWidget(this);
    m_boardWidget->setMinimumSize(400, 400);

    m_detailsPanel = new QTextEdit(this);
    m_detailsPanel->setReadOnly(true);
    m_detailsPanel->setMinimumWidth(250);
    m_detailsPanel->setFont(QFont("Courier New", 10));
    m_detailsPanel->setPlaceholderText("Details will appear here after solving...");

    splitter->addWidget(m_boardWidget);
    splitter->addWidget(m_detailsPanel);
    splitter->setStretchFactor(0, 2);
    splitter->setStretchFactor(1, 1);

    mainLayout->addWidget(splitter, 1);
}

void MainWindow::InitStatusLayout(QVBoxLayout* mainLayout) {
    m_statusLabel = new QLabel("Enter N and press Solve.", this);
    m_statusLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_statusLabel);
}

void MainWindow::InitConnections() {
    connect(m_solveButton, &QPushButton::clicked, this, &MainWindow::OnSolve);
    connect(m_openDimacsButton, &QPushButton::clicked, this, &MainWindow::OnOpenDimacs);
}

void MainWindow::OnSolve() {
    int n = m_spinBox->value();
    ClearDetails();
    m_boardWidget->ClearBoard(n);
    m_solveButton->setEnabled(false);
    SetStatus("Solving...", false);

    AppendDetail("--- ENCODE ---");
    Encoder encoder(n);
    CNF cnf = encoder.Encode();
    AppendDetail("Generating CNF... OK");
    AppendDetail("  Variables : " + QString::number(n * n));
    AppendDetail("  Clauses   : " + QString::number(cnf.size()));

    m_dimacsFileName = "nqueens_" + QString::number(n) + ".cnf";
    DimacsWriter::Write(n * n, cnf, m_dimacsFileName.toStdString());
    AppendDetail("Writing DIMACS... OK -> " + m_dimacsFileName);
    m_openDimacsButton->setEnabled(true);

    AppendDetail("\n--- SOLVE ---");
    AppendDetail("Running SAT solver... OK");

    QString dimacsFile = m_dimacsFileName;
    QFutureWatcher<SolverResult>* watcher = new QFutureWatcher<SolverResult>(this);

    connect(watcher, &QFutureWatcher<SolverResult>::finished, this, [this, watcher, cnf, n]() {
        SolverResult result = watcher->result();
        watcher->deleteLater();
        m_solveButton->setEnabled(true);
        OnSolveFinished(result, cnf, n);
        });

    QFuture<SolverResult> future = QtConcurrent::run([dimacsFile]() {
        return SATSolver::Solve(dimacsFile.toStdString());
        });

    watcher->setFuture(future);
}

void MainWindow::OnSolveFinished(const SolverResult& result, const CNF& cnf, int n) {
    AppendDetail("OK");

    if (!result.isSat) {
        AppendDetail("Result: UNSAT");
        SetStatus("UNSAT - no solution exists for N=" + QString::number(n), true);
        return;
    }

    AppendDetail("Result: SAT");

    QString modelStr = "Model:";
    for (int i = 0; i < (int)result.model.size(); i++) {
        modelStr += QString(" %1").arg(result.model[i], 3);
        if ((i + 1) % n == 0 && i + 1 < (int)result.model.size())
            modelStr += "\n      ";
    }
    AppendDetail(modelStr);

    AppendDetail("\n--- DECODE ---");
    for (int literal : result.model) {
        if (literal > 0) {
            int row = (literal - 1) / n + 1;
            int col = (literal - 1) % n + 1;
            AppendDetail(QString("  Var %1 -> Queen at (row %2, col %3)").arg(literal, 2).arg(row).arg(col));
        }
    }

    AppendDetail("\n--- VERIFY ---");
    AppendDetail("Checking model against CNF... ");
    if (!CNFVerifier::Verify(cnf, result.model, n * n)) {
        AppendDetail("FAILED!");
        SetStatus("Error: model does not satisfy the CNF!", true);
        return;
    }
    AppendDetail("OK");

    Board board = Decoder::Decode(result.model, n);
    m_boardWidget->SetBoard(board);
    SetStatus("SAT - solution found and verified!");
}

void MainWindow::OnOpenDimacs() {
    QDesktopServices::openUrl(QUrl::fromLocalFile(m_dimacsFileName));
}

void MainWindow::SetStatus(const QString& message, bool isError) {
    m_statusLabel->setText(message);
    m_statusLabel->setStyleSheet(isError ? "color: red;" : "color: green;");
}

void MainWindow::AppendDetail(const QString& text) {
    m_detailsPanel->append(text);
}

void MainWindow::ClearDetails() {
    m_detailsPanel->clear();
}