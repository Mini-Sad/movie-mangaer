#ifndef SEASONEDITDIALOG_H
#define SEASONEDITDIALOG_H

#include <QDialog>
#include <QSpinBox>
#include <QLineEdit>
#include <QDateEdit>
#include <QTextEdit>
#include <QListWidget>
#include <QPushButton>
#include "season.h"
#include "serie.h"

class EpisodeEditDialog;  // Forward declaration

class SeasonEditDialog : public QDialog
{
    Q_OBJECT

public:
    // Add mode: parent serie needed for validation
    SeasonEditDialog(Serie* parentSerie, QWidget *parent = nullptr);

    // Edit mode: season and parent serie
    SeasonEditDialog(Season* season, Serie* parentSerie, QWidget *parent = nullptr);

    Season getSeason() const;  // Returns modified season

private slots:
    void onAccepted();
    void onAddEpisodeClicked();
    void onEditEpisodeClicked();
    void onDeleteEpisodeClicked();
    void onEpisodeDoubleClicked(QListWidgetItem* item);

private:
    void setupUI();
    void loadSeasonData();
    bool validateInput();
    void refreshEpisodeList();
    Episode* getSelectedEpisode();

    // UI widgets
    QSpinBox *numberSpin;
    QLineEdit *nameEdit;
    QDateEdit *dateEdit;
    QSpinBox *ratingSpin;
    QTextEdit *descriptionEdit;
    QLineEdit *commentEdit;

    QListWidget *episodeList;
    QPushButton *addEpisodeBtn;
    QPushButton *editEpisodeBtn;
    QPushButton *deleteEpisodeBtn;

    // Data
    bool editMode;
    Season* originalSeason;
    Season workingSeason;  // Value copy for editing
    Serie* parentSerie;
};

#endif
