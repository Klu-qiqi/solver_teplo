#ifndef NET_H
#define NET_H

#include <QWidget>
#include <QRegularExpressionValidator>
#include <QLabel>
#include <QDebug>
#include "solver.h"


namespace Ui {
class net;
}

class net : public QWidget
{
    Q_OBJECT

public:
    explicit net(QWidget *parent = nullptr);
    ~net();
    Solver bdsm;

private slots:

    void on_applay_net_clicked();
    void onTextChanged(const QString &text);

private:
    Ui::net *ui;
    QRegularExpressionValidator *doubleValidator;
    QLabel *statusLabel;
};

#endif // NET_H
