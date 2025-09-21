#include "net.h"
#include "ui_net.h"

net::net(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::net)
{
    ui->setupUi(this);

    doubleValidator = new QRegularExpressionValidator(QRegularExpression("-?\\d*\\.?\\d*"), this);

    ui->x1->setValidator(doubleValidator);
    ui->x2->setValidator(doubleValidator);
    ui->y1->setValidator(doubleValidator);
    ui->y2->setValidator(doubleValidator);
    ui->dx->setValidator(doubleValidator);
    ui->dy->setValidator(doubleValidator);
    ui->T_e->setValidator(doubleValidator);

    connect(ui->x1, &QLineEdit::textChanged,this, &net::onTextChanged);
    connect(ui->x2, &QLineEdit::textChanged,this, &net::onTextChanged);
    connect(ui->y1, &QLineEdit::textChanged,this, &net::onTextChanged);
    connect(ui->y2, &QLineEdit::textChanged,this, &net::onTextChanged);
    connect(ui->dx, &QLineEdit::textChanged,this, &net::onTextChanged);
    connect(ui->dy, &QLineEdit::textChanged,this, &net::onTextChanged);
    connect(ui->T_e,&QLineEdit::textChanged,this, &net::onTextChanged);

    onTextChanged("");

}

net::~net()
{
    delete ui;
}

void net::on_applay_net_clicked()
{
    double x_b, x_e, y_b, y_e, hx, hy, t_e;
    x_b = ui->x1->text().toDouble();
    x_e = ui->x2->text().toDouble();
    y_b = ui->y1->text().toDouble();
    y_e = ui->y2->text().toDouble();
    hx = ui->dx->text().toDouble();
    hy = ui->dy->text().toDouble();
    t_e = ui->T_e->text().toDouble();

    bdsm.set_net(x_b, x_e, y_b, y_e, hx, hy, t_e);
    this->close();
}

void net::onTextChanged(const QString &text)
{
    QLineEdit *senderEdit = qobject_cast<QLineEdit*>(sender());
        if (!senderEdit) return;

        if (senderEdit == ui->x1) {
            int pos = 0;
            QString inputText = text;
            QValidator::State state = doubleValidator->validate(inputText, pos);
            QString styleSheet;
            if (text.isEmpty())
                styleSheet = "";
             else if (state == QValidator::Acceptable)
                styleSheet = "QLineEdit { background-color: #DFF0D8; border: 2px solid #3C763D; }";

             ui->x1->setStyleSheet(styleSheet);
        }
        else if (senderEdit == ui->x2) {
            int pos = 0;
            QString inputText = text;
            QValidator::State state = doubleValidator->validate(inputText, pos);
            QString styleSheet;
            if (text.isEmpty())
                styleSheet = "";
             else if (state == QValidator::Acceptable)
                styleSheet = "QLineEdit { background-color: #DFF0D8; border: 2px solid #3C763D; }";

             ui->x2->setStyleSheet(styleSheet);
        }
        else if (senderEdit == ui->y1) {
            int pos = 0;
            QString inputText = text;
            QValidator::State state = doubleValidator->validate(inputText, pos);
            QString styleSheet;
            if (text.isEmpty())
                styleSheet = "";
             else if (state == QValidator::Acceptable)
                styleSheet = "QLineEdit { background-color: #DFF0D8; border: 2px solid #3C763D; }";

             ui->y1->setStyleSheet(styleSheet);
        }
        else if (senderEdit == ui->y2) {
            int pos = 0;
            QString inputText = text;
            QValidator::State state = doubleValidator->validate(inputText, pos);
            QString styleSheet;
            if (text.isEmpty())
                styleSheet = "";
             else if (state == QValidator::Acceptable)
                styleSheet = "QLineEdit { background-color: #DFF0D8; border: 2px solid #3C763D; }";

             ui->y2->setStyleSheet(styleSheet);
        }
        else if (senderEdit == ui->dx) {
            int pos = 0;
            QString inputText = text;
            QValidator::State state = doubleValidator->validate(inputText, pos);
            QString styleSheet;
            if (text.isEmpty())
                styleSheet = "";
             else if (state == QValidator::Acceptable)
                styleSheet = "QLineEdit { background-color: #DFF0D8; border: 2px solid #3C763D; }";

             ui->dx->setStyleSheet(styleSheet);
        }
        else if (senderEdit == ui->dy) {
            int pos = 0;
            QString inputText = text;
            QValidator::State state = doubleValidator->validate(inputText, pos);
            QString styleSheet;
            if (text.isEmpty())
                styleSheet = "";
             else if (state == QValidator::Acceptable)
                styleSheet = "QLineEdit { background-color: #DFF0D8; border: 2px solid #3C763D; }";

             ui->dy->setStyleSheet(styleSheet);
        }
        else if (senderEdit == ui->T_e) {
            int pos = 0;
            QString inputText = text;
            QValidator::State state = doubleValidator->validate(inputText, pos);
            QString styleSheet;
            if (text.isEmpty())
                styleSheet = "";
             else if (state == QValidator::Acceptable)
                styleSheet = "QLineEdit { background-color: #DFF0D8; border: 2px solid #3C763D; }";

             ui->T_e->setStyleSheet(styleSheet);
        }

}
