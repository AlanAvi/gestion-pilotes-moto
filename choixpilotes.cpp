#include "choixpilotes.h"
#include "ui_choixpilotes.h"
#include "mainwindow.h"

#include <iostream>

#include <QString>

using namespace std;

ChoixPilotes::ChoixPilotes(QWidget *parent)
    : QDialog(parent), ui(new Ui::ChoixPilotes) {
    ui->setupUi(this);

    QTime currentTime = QTime::currentTime();
    ui->timeEdit->setTime(currentTime);

    connect(ui->boutonStart, &QPushButton::clicked, this, &ChoixPilotes::topDepart);

}

ChoixPilotes::~ChoixPilotes() {
    delete ui;
}

void ChoixPilotes::topDepart() {
    QString pilote_1 = ui->lineEditPilote1->text();
    QString pilote_2 = ui->lineEditPilote2->text();
    QString pilote_3 = ui->lineEditPilote3->text();
    QString pilote_4 = ui->lineEditPilote4->text();
    QString pilote_5 = ui->lineEditPilote5->text();
    QString pilote_6 = ui->lineEditPilote6->text();

    QTime tempsDepart = ui->timeEdit->time();

    // Créer un QDateTime à partir de QTime et de la date actuelle
    QDateTime dateTimeDepart = QDateTime(QDate::currentDate(), tempsDepart);

    QStringList pilotes = {pilote_1, pilote_2, pilote_3, pilote_4, pilote_5, pilote_6};

    // Passer QDateTime au constructeur de MainWindow
    MainWindow *w = new MainWindow(pilotes, dateTimeDepart);
    w->showMaximized();

    this->close();
}
