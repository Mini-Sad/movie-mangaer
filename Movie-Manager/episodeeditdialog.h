#ifndef EPISODEEDITDIALOG_H
#define EPISODEEDITDIALOG_H

#include <QDialog>
#include <QSpinBox>
#include <QLineEdit>
#include <QDateEdit>
#include <QComboBox>
#include <QTextEdit>
#include <QListWidget>
#include <QPushButton>
#include <memory>
#include <vector>
#include "episode.h"
#include "season.h"

class EpisodeEditDialog : public QDialog
{
    Q_OBJECT

public:
    // Add mode
    EpisodeEditDialog(Season* parentSeason, QWidget *parent = nullptr);

    // Edit mode
    EpisodeEditDialog(Episode* episode, Season* parentSeason, QWidget *parent = nullptr);

    Episode getEpisode() const;

private slots:
    void onAccepted();
    void onAddActorClicked();
    void onRemoveActorClicked();
    void onAddDirectorClicked();
    void onRemoveDirectorClicked();

private:
    void setupUI();
    void loadEpisodeData();
    bool validateInput();

    // UI widgets
    QSpinBox *numberSpin;
    QLineEdit *titleEdit;
    QDateEdit *dateEdit;
    QSpinBox *ratingSpin;
    QComboBox *viewStateCombo;
    QTextEdit *descriptionEdit;
    QLineEdit *commentEdit;

    QListWidget *actorsList;
    QListWidget *directorsList;

    // Data
    bool editMode;
    Episode* originalEpisode;
    Episode workingEpisode;
    Season* parentSeason;

    std::vector<PersonPtr> actors;
    std::vector<PersonPtr> directors;
};

#endif // EPISODEEDITDIALOG_H
