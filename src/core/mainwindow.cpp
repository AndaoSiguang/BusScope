#include "mainwindow.h"

#include <QAction>
#include <QCloseEvent>
#include <QDockWidget>
#include <QMenu>
#include <QMenuBar>
#include <QPlainTextEdit>
#include <QSettings>
#include <QStatusBar>
#include <QToolBar>
#include <QTableView>
#include "models/packet_table_model.h"
#include "models/fake_data_source.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_model(new PacketTableModel(this))
    , m_dataSource(nullptr)
{
    resize(1000, 700);
    setWindowTitle(tr("Bus Scope"));

    createBars();
    createCentralWidget();

    QMenu *viewMenu = menuBar()->addMenu(tr("视图"));

    // 日志停靠面板
    QDockWidget *logDock = new QDockWidget(tr("日志窗口"), this);
    logDock->setObjectName(QStringLiteral("LogDock"));
    logDock->setAllowedAreas(Qt::BottomDockWidgetArea);
    logDock->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetClosable);
    viewMenu->addAction(logDock->toggleViewAction());

    QPlainTextEdit *logEdit = new QPlainTextEdit(tr("日志"), logDock);
    logEdit->setReadOnly(true);
    logDock->setWidget(logEdit);

    addDockWidget(Qt::BottomDockWidgetArea, logDock);

    logEdit->appendPlainText(tr("这是一条占位日志。"));

    loadSettings();
}

MainWindow::~MainWindow() = default;

void MainWindow::closeEvent(QCloseEvent *event)
{
    saveSettings();

    QMainWindow::closeEvent(event);
}

void MainWindow::createBars()
{
    QList<QAction *> sharedActions;
    sharedActions.append(new QAction(tr("打开文件"), this));
    sharedActions.append(new QAction(tr("打开项目"), this));

    createMenuBar(sharedActions);
    createToolbar(sharedActions);
    createStatusBar();
}

void MainWindow::createMenuBar(const QList<QAction *> &sharedActions)
{
    QMenu *fileMenu = menuBar()->addMenu(tr("文件"));

    QAction *exitAction = new QAction(tr("退出"), this);

    for (QAction *action : sharedActions) {
        fileMenu->addAction(action);
    }

    fileMenu->addAction(exitAction);

    connect(exitAction, &QAction::triggered, this, &MainWindow::close);
}

void MainWindow::createToolbar(const QList<QAction *> &sharedActions)
{
    QToolBar *fileToolbar = addToolBar(tr("文件"));
    fileToolbar->setObjectName(QStringLiteral("FileToolbar"));

    QAction *printAction = new QAction(tr("打印"), this);

    for (QAction *action : sharedActions) {
        fileToolbar->addAction(action);
    }

    fileToolbar->addAction(printAction);
}

void MainWindow::createStatusBar()
{
    statusBar()->showMessage(tr("就绪"));
}

void MainWindow::createCentralWidget()
{
    QTableView *centralView = new QTableView(this);
    centralView->setObjectName("PacketTableView");
    centralView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    centralView->setSelectionBehavior(QAbstractItemView::SelectRows);
    centralView->setModel(m_model);
    setCentralWidget(centralView);

    m_dataSource = new FakeDataSource(this);
    connect(m_dataSource, &FakeDataSource::rowsReady, m_model, &PacketTableModel::appendRows);
    connect(m_model, &PacketTableModel::rowsInserted, centralView, &QTableView::scrollToBottom);
    m_dataSource->start();
}

void MainWindow::loadSettings()
{
    QSettings settings;

    const QByteArray geometry =
        settings.value(QStringLiteral("MainWindow/geometry")).toByteArray();
    if (!geometry.isEmpty()) {
        restoreGeometry(geometry);
    }

    const QByteArray state =
        settings.value(QStringLiteral("MainWindow/windowState")).toByteArray();
    if (!state.isEmpty()) {
        restoreState(state);
    }
}

void MainWindow::saveSettings()
{
    QSettings settings;
    settings.setValue(QStringLiteral("MainWindow/geometry"), saveGeometry());
    settings.setValue(QStringLiteral("MainWindow/windowState"), saveState());
}

