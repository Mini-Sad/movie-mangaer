#ifndef MOVIEINLINEEDITOR_H
#define MOVIEINLINEEDITOR_H

#include <QWidget>
#include <QLineEdit>
#include <QDateEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QTextEdit>
#include <QCheckBox>
#include <QListWidget>
#include <QPushButton>
#include <QMap>
#include <memory>

#include "mediaeditorinterface.h"
#include "editstate.h"
#include "movie.h"
#include "media.h"  // For Genre enum
#include "person.h"

/**
 * @brief Inline editor widget for Movie objects
 *
 * Provides an editable form for movie details with Edit/Save/Cancel workflow.
 * Replaces the modal MovieEditDialog with an always-visible inline editor.
 */
class MovieInlineEditor : public QWidget, public IMediaEditor
{
    Q_OBJECT

public:
    explicit MovieInlineEditor(QWidget *parent = nullptr);

    // Set/get the movie being edited
    void setMovie(std::shared_ptr<Movie> movie);
    std::shared_ptr<Movie> getMovie() const;

    // IMediaEditor interface implementation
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
    void dataChanged();  // Emitted after successful save
    void deleteRequested();

private slots:
    void onEditClicked();
    void onSaveClicked();
    void onCancelClicked();
    void onDeleteClicked();
    void onFieldChanged();  // Track changes to any field

    // Person list management
    void onAddActorClicked();
    void onRemoveActorClicked();
    void onAddDirectorClicked();
    void onRemoveDirectorClicked();

private:
    std::shared_ptr<Movie> movie;
    EditState* editState;

    // === UI Widgets ===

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

    // Genre checkboxes (18 genres)
    QMap<Genre, QCheckBox*> genreCheckboxes;

    // Actor/Director lists
    QListWidget* actorList;
    QListWidget* directorList;
    QPushButton* addActorBtn;
    QPushButton* removeActorBtn;
    QPushButton* addDirectorBtn;
    QPushButton* removeDirectorBtn;

    // === Helper Methods ===

    void setupUI();
    void connectSignals();
    void updateButtonStates();  // Show/hide Edit/Save/Cancel based on mode

    // Validation helpers
    bool validateName() const;
    bool validateDate() const;

    // UI population helpers
    void populateViewStateCombo();
    void createGenreCheckboxes(QWidget* parent);
};

#endif // MOVIEINLINEEDITOR_H
