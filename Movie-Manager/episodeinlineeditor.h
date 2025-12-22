#ifndef EPISODEINLINEEDITOR_H
#define EPISODEINLINEEDITOR_H

#include <QWidget>
#include <QLineEdit>
#include <QDateEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QTextEdit>
#include <QLabel>
#include <QPushButton>
#include <QListWidget>
#include <memory>

#include "mediaeditorinterface.h"
#include "editstate.h"
#include "serie.h"
#include "season.h"
#include "episode.h"
#include "contentinfo.h"

class EpisodeInlineEditor : public QWidget, public IMediaEditor
{
    Q_OBJECT

public:
    explicit EpisodeInlineEditor(QWidget *parent = nullptr);

    void setEpisode(std::shared_ptr<Serie> parentSerie, Season* parentSeason, Episode* episode);
    Episode* getEpisode() const;

    // IMediaEditor interface
    void loadMedia() override;
    void saveMedia() override;
    void cancelEdit() override;
    bool isDirty() const override;
    bool validate() override;
    void setReadOnly(bool readOnly) override;
    void focusPrimaryField() override;
    QPushButton* getSaveButton() const { return saveButton; }

signals:
    void editRequested();
    void saveRequested();
    void cancelRequested();
    void dataChanged();
    void deleteRequested();

private slots:
    void onEditClicked();
    void onSaveClicked();
    void onCancelClicked();
    void onFieldChanged();
    void onDeleteClicked();

    void onAddActorClicked();
    void onRemoveActorClicked();
    void onAddDirectorClicked();
    void onRemoveDirectorClicked();

private:
    std::shared_ptr<Serie> parentSerie;
    Season* parentSeason;
    Episode* episode;
    EditState* editState;

    // UI
    QLabel* breadcrumbLabel;
    QPushButton* editButton;
    QPushButton* saveButton;
    QPushButton* cancelButton;

    QSpinBox* episodeNumberSpin;
    QLineEdit* episodeNameEdit;
    QDateEdit* releaseDateEdit;
    QSpinBox* ratingSpinBox;
    QComboBox* viewStateCombo;
    QTextEdit* descriptionEdit;
    QTextEdit* commentEdit;

    QListWidget* actorList;
    QListWidget* directorList;
    QPushButton* addActorBtn;
    QPushButton* removeActorBtn;
    QPushButton* addDirectorBtn;
    QPushButton* removeDirectorBtn;
    QPushButton* deleteButton;

    void setupUI();
    void connectSignals();
    void updateButtonStates();
    void populateViewStateCombo();

    bool validateName() const;
};

#endif // EPISODEINLINEEDITOR_H
