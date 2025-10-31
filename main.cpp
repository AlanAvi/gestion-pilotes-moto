#include "choixpilotes.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    ChoixPilotes choixPilotesWindow;
    choixPilotesWindow.exec();

    return a.exec();
}
