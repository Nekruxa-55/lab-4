#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDebug>
#include <QVector>
#include <math.h>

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
    ~MainWindow() override;

private slots:
    void on_pushButton_clicked();

private:
    void out(const QString &s);                              // вывод в окно и qDebug
    bool num(const QString &text, int lo, int hi, int &x);  // проверка ввода
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
