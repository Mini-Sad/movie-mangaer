#ifndef SERIEEDITDIALOG_H
#define SERIEEDITDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QDateEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QTextEdit>
#include <QCheckBox>
#include <QListWidget>
#include <QPushButton>
#include <memory>
#include <map>
#include "serie.h"

class SerieEditDialog : public QDialog
{
    Q_OBJECT

public:
    // Constructor for adding new serie
    explicit SerieEditDialog(QWidget *parent = nullptr);

    // Constructor for editing existing serie
    explicit SerieEditDialog(std::shared_ptr<Serie> serie, QWidget *parent = nullptr);

    // Get the created/modified serie
    std::shared_ptr<Serie> getSerie() const;

private slots:
    void onAccepted();

    // Season management slots (NEW)
    void onAddSeasonClicked();
    void onEditSeasonClicked();
    void onDeleteSeasonClicked();
    void onSeasonDoubleClicked(QListWidgetItem* item);

private:
    void setupUI();
    void loadSerieData();
    bool validateInput();

    // Season helpers (NEW)
    void refreshSeasonList();
    Season* getSelectedSeason();

    // Basic info widgets
    QLineEdit *titleEdit;
    QDateEdit *dateEdit;
    QSpinBox *ratingSpinBox;
    QComboBox *viewStateCombo;
    QTextEdit *descriptionEdit;
    QLineEdit *commentEdit;
    std::map<Genre, QCheckBox*> genreCheckboxes;

    // Season widgets (NEW)
    QListWidget *seasonList;
    QPushButton *addSeasonBtn;
    QPushButton *editSeasonBtn;
    QPushButton *deleteSeasonBtn;

    // Data
    bool editMode;
    std::shared_ptr<Serie> originalSerie;
    std::shared_ptr<Serie> workingSerie;  // Working copy for nested edits
};

#endif // SERIEEDITDIALOG_H
