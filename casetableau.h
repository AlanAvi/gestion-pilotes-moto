#ifndef CASETABLEAU_H
#define CASETABLEAU_H

#include <QWidget>
#include <QDateTime>

namespace Ui {
class CaseTableau;
}

class CaseTableau : public QWidget
{
    Q_OBJECT

public:
    explicit CaseTableau(const QDateTime &entree, const QString &nomPilote, QWidget *parent = nullptr);
    ~CaseTableau();

    void updateBackgroundColor();

private:
    Ui::CaseTableau *ui;
    QDateTime entree;
};

#endif // CASETABLEAU_H
