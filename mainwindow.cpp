#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "casetableau.h"

#include <QGridLayout>
#include <QScrollArea>
#include <QLCDNumber>
#include <QTimer>
#include <QDateTime>
#include <QFont>
#include <QPalette>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::MainWindow(const QStringList &stringList, const QDateTime &startTime, QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    QGridLayout *gridLayout = new QGridLayout(centralWidget);
    gridLayout->setContentsMargins(0, 0, 0, 0);

    // --- Colonne de gauche : QScrollArea ---
    QScrollArea *scrollArea = new QScrollArea(centralWidget);
    scrollArea->setWidgetResizable(true);
    QWidget *gridWidget = new QWidget(scrollArea);
    QGridLayout *gridContentLayout = new QGridLayout(gridWidget);

    QList<CaseTableau*> caseList;
    int totalPilotes = stringList.size();
    int piloteIndex = 0;
    QDateTime currentTime = startTime.isValid() ? startTime : QDateTime(QDate::currentDate(), QTime(0,0));

    for (int col = 0; col < 6; ++col) {
        for (int row = 0; row < 8; ++row) {
            QString pilote = stringList[piloteIndex].toUpper(); // récupère le pilote courant
            CaseTableau *tableCell = new CaseTableau(currentTime, pilote, this); // passe le nom du pilote
            gridContentLayout->addWidget(tableCell, row, col);
            caseList.append(tableCell);

            // Passe au pilote suivant
            piloteIndex = (piloteIndex + 1) % totalPilotes;

            // Incrémente le temps de 30 minutes
            currentTime = currentTime.addSecs(30 * 60);
        }
    }
    
    scrollArea->setWidget(gridWidget);
    gridLayout->addWidget(scrollArea, 0, 0);

    // --- Colonne de droite : Horloge en haut à droite ---
    QLCDNumber *heureLCD = new QLCDNumber(centralWidget);
    configureClock(heureLCD);
    gridLayout->addWidget(heureLCD, 0, 1, Qt::AlignTop | Qt::AlignRight);

    gridLayout->setColumnStretch(0, 1);
    gridLayout->setColumnStretch(1, 1);

    setMinimumSize(800, 400);
    resize(800, 400);

    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, [heureLCD]() {
        heureLCD->display(QTime::currentTime().toString("hh:mm:ss"));
    });
    timer->start(1000);

    // Mise à jour des couleurs toutes les minutes
    QTimer *colorUpdateTimer = new QTimer(this);
    connect(colorUpdateTimer, &QTimer::timeout, [caseList]() {
        for (CaseTableau *caseTable : caseList) {
            if (caseTable) {
                caseTable->updateBackgroundColor();
            }
        }
    });
    colorUpdateTimer->start(1000);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::configureClock(QLCDNumber *heureLCD)
{
    heureLCD->setSegmentStyle(QLCDNumber::Filled);
    heureLCD->setDigitCount(8);

    QFont font = heureLCD->font();
    font.setPointSize(80);
    heureLCD->setFont(font);

    QPalette palette = heureLCD->palette();
    palette.setColor(QPalette::WindowText, Qt::red);
    heureLCD->setPalette(palette);

    heureLCD->setStyleSheet("background-color: black;");

    heureLCD->setFixedSize(350, 150);
}
