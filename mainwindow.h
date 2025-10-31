#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDateTime>
#include <QStringList>
#include <QScrollArea>
#include <QLCDNumber>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    MainWindow(const QStringList &stringList, const QDateTime &startTime, QWidget *parent = nullptr);
    ~MainWindow();


private:
    Ui::MainWindow *ui;

    // Méthode pour ajuster la largeur de la QScrollArea
    void adjustScrollAreaWidth();
    void updateTime();
    void configureClock(QLCDNumber *heureLCD);

};

#endif // MAINWINDOW_H
