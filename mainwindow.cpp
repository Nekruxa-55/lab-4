#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QRandomGenerator>
#include <cstdio>
#include <fstream>
#include <string>
#include <utility>

static int rnd() { return QRandomGenerator::global()->bounded(-20, 21); }
static QString join(const int *a, int n) {
    QString s;
    for (int i = 0; i < n; i++) s += QString::number(a[i]) + "  ";
    return s;
}
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
}
MainWindow::~MainWindow() { delete ui; }
void MainWindow::out(const QString &s) {
    ui->textOutput->appendPlainText(s);
    qDebug().noquote() << s;
}
bool MainWindow::num(const QString &text, int lo, int hi, int &x) {
    bool ok = false;
    x = text.trimmed().toInt(&ok);
    if (ok && x >= lo && x <= hi) return true;
    QMessageBox::warning(this, "Ошибка", QString("Нужно целое число от %1 до %2").arg(lo).arg(hi));
    return false;
}
void MainWindow::on_pushButton_clicked() {
    ui->textOutput->clear();
    int n, m, a[200];
    if (!num(ui->lineEditN->text(), 1, 100, n) || !num(ui->lineEditM->text(), 0, 1000, m)) return;
    for (int i = 0; i < n; i++) a[i] = rnd();
    out("Исходный: " + join(a, n));
    int imin = 0;
    for (int i = 1; i < n; i++)
        if (a[i] < a[imin]) imin = i;
    if (imin < n - 1) {
        for (int i = imin + 1; i < n - 1; i++) a[i] = a[i + 1];
        n--;
    }
    out("После удаления: " + join(a, n));
    for (int i = 0; i < n; i++)
        if (a[i] % 2 == 0) {
            for (int j = n; j > i + 1; j--) a[j] = a[j - 1];
            a[i + 1] = a[i];
            n++;
            i++;
        }
    out("После добавления: " + join(a, n));
    for (int s = 0; s < m % n; s++) {
        int last = a[n - 1];
        for (int i = n - 1; i > 0; i--) a[i] = a[i - 1];
        a[0] = last;
    }
    out("После сдвига: " + join(a, n));
    int k = 0;
    while (k < n && a[k] >= 0) k++;
    out(k < n ? QString("Первый отрицательный: %1, номер %2").arg(a[k]).arg(k + 1)
              : QString("Отрицательных нет"));
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (a[j] > a[j + 1]) std::swap(a[j], a[j + 1]);
    out("После сортировки: " + join(a, n));
}
