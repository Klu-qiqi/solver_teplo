#ifndef GRAN_YSL_H
#define GRAN_YSL_H

#include <QWidget>
#include <string>
#include <QString>


namespace Ui {
class Gran_ysl;
}

class Gran_ysl : public QWidget
{
    Q_OBJECT

public:
    explicit Gran_ysl(QWidget *parent = nullptr);
    ~Gran_ysl();
    std::string lexera;

private slots:
    void on_applay_ysl_clicked();

private:
    Ui::Gran_ysl *ui;
};

#endif // GRAN_YSL_H
