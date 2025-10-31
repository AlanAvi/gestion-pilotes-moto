#ifndef CHOIXPILOTES_H
#define CHOIXPILOTES_H

#include <QDialog>

namespace Ui {
class ChoixPilotes;
}

class ChoixPilotes : public QDialog  // Hériter de QDialog
{
    Q_OBJECT

public:
    explicit ChoixPilotes(QWidget *parent = nullptr);
    ~ChoixPilotes();

private slots:
    void topDepart();  // Déclarez ici la méthode topDepart()

private:
    Ui::ChoixPilotes *ui;
};

#endif // CHOIXPILOTES_H
