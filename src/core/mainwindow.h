#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QList>
#include <QMainWindow>

class QAction;
class QCloseEvent;
class PacketTableModel;
class FakeDataSource;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    void createBars();
    void createMenuBar(const QList<QAction *> &sharedActions);
    void createToolbar(const QList<QAction *> &sharedActions);
    void createStatusBar();
    void createCentralWidget();

    void loadSettings();
    void saveSettings();

private:
    PacketTableModel *m_model;
    FakeDataSource *m_dataSource;
};

#endif // MAINWINDOW_H
