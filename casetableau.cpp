#include "casetableau.h"
#include "ui_casetableau.h"
#include <QVBoxLayout>
#include <QSpacerItem>
#include <QSizePolicy>
#include <QPalette>
#include <QDateTime>

CaseTableau::CaseTableau(const QDateTime &entree, const QString &nomPilote, QWidget *parent)
    : QWidget(parent), ui(new Ui::CaseTableau), entree(entree)
{
    ui->setupUi(this);

    QString entreeStr = nomPilote + " - Entrée à " + entree.toString("hh:mm");
    ui->label_entree->setText(entreeStr);
    ui->label_entree->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(ui->label_entree);
    layout->addSpacerItem(new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding));

    QDateTime sortie = entree.addSecs(30 * 60);
    QString sortieStr = "Sortie prévue à " + sortie.toString("hh:mm");
    ui->label_sortie->setText(sortieStr);
    ui->label_sortie->setAlignment(Qt::AlignLeft | Qt::AlignBottom);
    layout->addWidget(ui->label_sortie);

    setLayout(layout);

    updateBackgroundColor();
}


CaseTableau::~CaseTableau()
{
    delete ui;
}

void CaseTableau::updateBackgroundColor()
{
    QString bgColor;
    QDateTime currentTime = QDateTime::currentDateTime();

    qDebug()<< currentTime;
    qDebug()<< this->entree;

    if (currentTime < this->entree) {
        bgColor = "background-color: rgb(220, 220, 220);";  // Gris clair
    }
    else if (currentTime < this->entree.addSecs(30 * 60)) {
        bgColor = "background-color: rgb(255, 255, 0);";  // Jaune
    }
    else {
        bgColor = "background-color: rgb(100, 100, 100);";  // Gris
    }

    ui->frame->setStyleSheet(bgColor);
    update();
}
