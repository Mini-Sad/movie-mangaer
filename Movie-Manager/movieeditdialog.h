#ifndef MOVIEEDITDIALOG_H
#define MOVIEEDITDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QDateEdit>
#include <QSpinBox>
#include <QTextEdit>
#include <QComboBox>
#include <QCheckBox>
#include <QListWidget>
#include <QPushButton>
#include "movie.h"
#include "person.h"
#include <vector>
#include <memory>

/**
 * @brief Dialog for adding or editing a movie
 * 
 * Features:
 * - All movie fields editable
 * - Genre checkboxes
 * - View state dropdown
 * - Actor/Director management
 * - Input validation
 */
class MovieEditDialog : public QDialog
{
    Q_OBJECT

public:
    /**
     * @brief Create dialog for adding a new movie
     * @param parent Parent widget
     */
    explicit MovieEditDialog(QWidget *parent = nullptr);
    
    /**
     * @brief Create dialog for editing existing movie
     * @param movie Movie to edit
     * @param parent Parent widget
     */
    explicit MovieEditDialog(std::shared_ptr<Movie> movie, QWidget *parent = nullptr);
    
    /**
     * @brief Get the movie data from the dialog
     * @return Shared pointer to new/updated movie
     */
    std::shared_ptr<Movie> getMovie() const;

private slots:
    void onAddActorClicked();
    void onRemoveActorClicked();
    void onAddDirectorClicked();
    void onRemoveDirectorClicked();
    void onAccepted();

private:
    void setupUI();
    void loadMovieData();
    bool validateInput();
    
    // Mode
    bool editMode;  // true = editing existing, false = creating new
    std::shared_ptr<Movie> originalMovie;
    
    // Basic info widgets
    QLineEdit *titleEdit;
    QDateEdit *dateEdit;
    QSpinBox *ratingSpinBox;
    QComboBox *viewStateCombo;
    QTextEdit *descriptionEdit;
    QLineEdit *commentEdit;
    
    // Genre checkboxes
    std::map<Genre, QCheckBox*> genreCheckboxes;
    
    // Person lists
    QListWidget *actorsList;
    QListWidget *directorsList;
    
    // Person data (temporary storage)
    std::vector<PersonPtr> actors;
    std::vector<PersonPtr> directors;
};

#endif // MOVIEEDITDIALOG_H
