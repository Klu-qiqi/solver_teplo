#include "teplo.h"
#include "ui_teplo.h"

teplo::teplo(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::teplo)
{
    ui->setupUi(this);

    doubleValidator = new QRegularExpressionValidator(QRegularExpression("-?\\d*\\.?\\d*"), this);

    ui->koef_toplo->setValidator(doubleValidator);
    statusLabel = new QLabel(this);
    statusLabel->setMinimumWidth(200);
    ui->statusbar->addWidget(statusLabel);
    connect(ui->koef_toplo, &QLineEdit::textChanged,this, &teplo::onTextChanged);
    onTextChanged("");


}

teplo::~teplo()
{
    delete ui;
}

void teplo::onTextChanged(const QString &text)
{
    int pos = 0;
    QString inputText = text;
    QValidator::State state = doubleValidator->validate(inputText, pos);
    QString message;
    QString styleSheet;
    if (text.isEmpty())
        styleSheet = "";
     else if (state == QValidator::Acceptable)
        styleSheet = "QLineEdit { background-color: #DFF0D8; border: 2px solid #3C763D; }";

     ui->koef_toplo->setStyleSheet(styleSheet);
     statusLabel->setText(message);

}


void teplo::on_solve_clicked()
{
    vvod_net.bdsm.set_coef(ui->koef_toplo->text().toDouble());
    /*
     * код для гран условий и начальных условий
     *
     */



    vvod_net.bdsm.solve_teplo();
}

void teplo::on_input_date_clicked()
{
    vvod_net.setWindowTitle("Геометрия расчетной области");
    vvod_net.show();
}

void teplo::on_chekc_file_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Выберите файл");

    if (!fileName.isEmpty()) {
        qDebug() << "Выбран файл:" << fileName;
    }

}

void teplo::on_action_triggered()
{
    QMessageBox::information(
            this,
            "Помощь пользователю",
            "Для того чтобы сделать эту фигню сделайте вот эту фигню "
        );

}

void teplo::on_vibor_gran_activated(int index)
{
    if(index ==0){
        vvod_net.bdsm.set_number_yslov(0);
        yslov.setWindowTitle("Задание граничных условий первого типа");
        yslov.show();
        vvod_net.bdsm.set_gran_yslov(yslov.lexera);
    }
    if(index ==1){
        vvod_net.bdsm.set_number_yslov(1);
        yslov.setWindowTitle("Задание граничных условий второго типа");
        yslov.show();
        vvod_net.bdsm.set_gran_yslov(yslov.lexera);
    }
    if(index ==2){
        vvod_net.bdsm.set_number_yslov(2);
        yslov.setWindowTitle("Задание граничных условий третьего типа");
        yslov.show();
        vvod_net.bdsm.set_gran_yslov(yslov.lexera);

    }

}

void teplo::on_begin_ysl_clicked()
{
    yslov.setWindowTitle("Задание начальных условий ");
    yslov.show();
    vvod_net.bdsm.set_begin_yslov(yslov.lexera);

}
