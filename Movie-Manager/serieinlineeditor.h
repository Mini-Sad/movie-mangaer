#ifndef SERIEINLINEEDITOR_H
#define SERIEINLINEEDITOR_H

#include <QWidget>
#include <QLineEdit>
#include <QDateEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QTextEdit>
#include <QCheckBox>
#include <QListWidget>
#include <QPushButton>
#include <QProgressBar>
#include <QTreeWidget>
#include <QMap>
#include <QLabel>
#include <memory>
#include "mediaeditorinterface.h"
#include "editstate.h"
#include "serie.h"
#include "media.h"
#include "person.h"

class SerieInlineEditor : public QWidget, public IMediaEditor
{
    Q_OBJECT

public:
    explicit SerieInlineEditor(QWidget *parent = nullptr);

    void setSerie(std::shared_ptr<Serie> serie);
    std::shared_ptr<Serie> getSerie() const;

    // IMediaEditor interface
    void loadMedia() override;
    void saveMedia() override;
    void cancelEdit() override;
    bool isDirty() const override;
    bool validate() override;
    void setReadOnly(bool readOnly) override;
    void focusPrimaryField() override;
    QPushButton* getSaveButton() const { return saveButton;}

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

    void onAddSeasonClicked();
    void onRemoveSeasonClicked();
    void onDeleteClicked();

private:
    std::shared_ptr<Serie> serie;
    EditState* editState;

    // Action buttons
    QPushButton* editButton;
    QPushButton* saveButton;
    QPushButton* cancelButton;
    QPushButton* deleteButton;

    // Basic info
    QLineEdit* nameEdit;
    QDateEdit* releaseDateEdit;
    QSpinBox* ratingSpinBox;
    QComboBox* viewStateCombo;
    QTextEdit* descriptionEdit;
    QTextEdit* commentEdit;

    // Progress bar
    QProgressBar* progressBar;
    QLabel* progressLabel;

    // Genre checkboxes
    QMap<Genre, QCheckBox*> genreCheckboxes;

    // Season list
    QTreeWidget* seasonTree;
    QPushButton* addSeasonBtn;
    // QPushButton* editSeasonBtn;
    QPushButton* removeSeasonBtn;

    void setupUI();
    void connectSignals();
    void updateButtonStates();
    void updateProgressBar();
    void populateViewStateCombo();
    void createGenreCheckboxes(QWidget* parent);
    void loadSeasons();

    bool validateName() const;
    bool validateDate() const;
};

#endif // SERIEINLINEEDITOR_H
