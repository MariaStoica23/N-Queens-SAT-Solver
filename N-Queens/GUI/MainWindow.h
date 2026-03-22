#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_MainWindow.h"

#include <QSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QTextEdit>
#include <QVBoxLayout>

#include "SATSolver.h"
#include "BoardWidget.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void OnSolve();
    void OnOpenDimacs();
    void OnSolveFinished(const SolverResult& result, const CNF& cnf, int n);

private:
    void InitInputLayout(QVBoxLayout* mainLayout);
    void InitCenterLayout(QVBoxLayout* mainLayout);
    void InitStatusLayout(QVBoxLayout* mainLayout);
    void InitConnections();

    void SetStatus(const QString& message, bool isError = false);
    void AppendDetail(const QString& text);
    void ClearDetails();

private:
    Ui::MainWindowClass ui;

    QSpinBox* m_spinBox;
    QPushButton* m_solveButton;
    QPushButton* m_openDimacsButton;
    BoardWidget* m_boardWidget;
    QTextEdit* m_detailsPanel;
    QLabel* m_statusLabel;

    QString m_dimacsFileName;
};

