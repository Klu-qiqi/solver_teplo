#ifndef TEPLO_H
#define TEPLO_H

#include "net.h"
#include "solver.h"
#include <QMainWindow>
#include <QFileDialog>
#include <QDebug>
#include <QMessageBox>
#include <QRegularExpressionValidator>
#include <QLabel>
#include "gran_ysl.h"

QT_BEGIN_NAMESPACE
namespace Ui { class teplo; }
QT_END_NAMESPACE

class teplo : public QMainWindow
{
    Q_OBJECT

public:
    teplo(QWidget *parent = nullptr);
    ~teplo();
    net vvod_net;
    Gran_ysl yslov;

private slots:
    void onTextChanged(const QString &text);

    void on_solve_clicked();

    void on_input_date_clicked();

    void on_chekc_file_clicked();

    void on_action_triggered();

    void on_vibor_gran_activated(int index);

private:
    QRegularExpressionValidator *doubleValidator;
    QLabel *statusLabel;
    Ui::teplo *ui;

};
#endif // TEPLO_H
