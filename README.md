# Projet Qt - Gestion de Relais Moto

## Description

Cette application Qt permet de gérer un relais de moto en affichant les horaires de passage des pilotes sur une interface graphique. Chaque pilote a un créneau de 30 minutes, et la couleur des cases change selon l'état du créneau :

- **Gris clair** : avant l'entrée en piste
- **Jaune** : pilote actuellement sur la piste
- **Gris foncé** : pilote sorti de la piste

Une horloge numérique affiche l'heure en haut à droite de l'application.

## Structure du projet

### Fichiers principaux

- `main.cpp` : point d'entrée de l'application, lance la fenêtre de sélection des pilotes.
- `choixpilotes.h/cpp` : interface pour saisir les noms des pilotes et l'heure de départ.
- `mainwindow.h/cpp` : fenêtre principale affichant le tableau des créneaux horaires.
- `casetableau.h/cpp` : classe représentant une case du tableau (un créneau horaire).
- `*.ui` : fichiers Qt Designer définissant l'interface graphique :
  - `choixpilotes.ui`
  - `mainwindow.ui`
  - `casetableau.ui`

## Fonctionnement

1. L'utilisateur saisit les noms des 6 pilotes et l'heure de départ dans la fenêtre `ChoixPilotes`.
2. À l'appui du bouton **START**, la fenêtre principale (`MainWindow`) s'ouvre avec un tableau de créneaux horaires.
3. Chaque case (`CaseTableau`) affiche :
   - l'heure d'entrée sur la piste
   - l'heure de sortie prévue
4. La couleur des cases est mise à jour automatiquement toutes les minutes.
5. L'horloge numérique affiche l'heure actuelle en haut à droite.

## Technologies utilisées

- Qt 5/6
- C++
- QWidgets, QGridLayout, QScrollArea, QLCDNumber, QTimer

## Instructions de compilation

1. Ouvrir le projet `.pro` ou créer un projet Qt Creator.
2. Ajouter tous les fichiers `.cpp`, `.h` et `.ui` au projet.
3. Compiler et exécuter l'application depuis Qt Creator.

## Remarques

- Les créneaux horaires sont incrémentés automatiquement de 30 minutes pour chaque pilote.
- L'application est adaptée pour une interface maximisée, mais la taille minimale est définie à 800x400.
- La mise à jour des couleurs des cases utilise un QTimer avec une période d'1 seconde pour refléter l'état actuel.
