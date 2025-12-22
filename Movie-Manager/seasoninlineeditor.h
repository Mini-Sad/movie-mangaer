#ifndef SEASONINLINEEDITOR_H
#define SEASONINLINEEDITOR_H

#include <QWidget>
#include <QLineEdit>
#include <QDateEdit>
#include <QSpinBox>
#include <QTextEdit>
#include <QLabel>
#include <QPushButton>
#include <QListWidget>
#include <QProgressBar>
#include <memory>

#include "mediaeditorinterface.h"
#include "editstate.h"
#include "serie.h"
#include "season.h"

class SeasonInlineEditor : public QWidget, public IMediaEditor
{
    Q_OBJECT

public:
    explicit SeasonInlineEditor(QWidget *parent = nullptr);

    void setSeason(std::shared_ptr<Serie> parentSerie, Season* season);
    Season* getSeason() const;
    std::shared_ptr<Serie> getParentSerie() const;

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
    void editEpisodeRequested(Episode* episode);
    void deleteRequested();

private slots:
    void onEditClicked();
    void onSaveClicked();
    void onCancelClicked();
    void onFieldChanged();

    void onAddEpisodeClicked();
    void onRemoveEpisodeClicked();
    void onDeleteClicked();

private:
    std::shared_ptr<Serie> parentSerie;
    Season* season;
    EditState* editState;

    // UI
    QLabel* parentSerieLabel;
    QPushButton* editButton;
    QPushButton* saveButton;
    QPushButton* cancelButton;
    QPushButton* deleteButton;

    QSpinBox* seasonNumberSpin;
    QLineEdit* seasonNameEdit;
    QDateEdit* releaseDateEdit;
    QTextEdit* descriptionEdit;
    QTextEdit* commentEdit;

    QProgressBar* progressBar;
    QLabel* progressLabel;

    QListWidget* episodeList;
    QPushButton* addEpisodeBtn;
    QPushButton* removeEpisodeBtn;

    void setupUI();
    void connectSignals();
    void updateButtonStates();
    void updateProgressBar();
    void loadEpisodes();

    bool validateName() const;
};

#endif // SEASONINLINEEDITOR_H
