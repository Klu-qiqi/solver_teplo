#include "gran_ysl.h"
#include "ui_gran_ysl.h"

Gran_ysl::Gran_ysl(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Gran_ysl)
{
    ui->setupUi(this);
}

Gran_ysl::~Gran_ysl()
{
    delete ui;
}

void Gran_ysl::on_applay_ysl_clicked()
{
    QString lex = ui->fun_ysl->text();
    lexera = lex.toStdString();
    this->close();
}
