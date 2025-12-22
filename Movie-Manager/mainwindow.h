#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QTreeWidget>
#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QLineEdit>
#include <QTabWidget>
#include <QStandardPaths>
#include <QStackedWidget>
#include <memory>
#include "mediamanager.h"
#include "movie.h"
#include "serie.h"
#include "editstate.h"
#include "movieinlineeditor.h"
#include "serieinlineeditor.h"
#include "seasoninlineeditor.h"
#include "episodeinlineeditor.h"
#include "mediaeditorinterface.h"
#include <memory>
#include "jsonserializer.h"
#include <QShortcut>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Movie slots
    void onMovieSelected(QListWidgetItem *current, QListWidgetItem *previous);
    void onSearchTextChanged(const QString &text);
    void onAddMovieClicked();
    void onEditMovieClicked();
    void onDeleteMovieClicked();

    // Serie slots (new functionality)
    void onSerieSelected();
    void onSerieSearchTextChanged();
    void onAddSerieClicked();
    void onEditSerieClicked();
    void onDeleteSerieClicked();

    // Episode interaction
    void onEpisodeDoubleClicked(QTreeWidgetItem* item, int column);

    // Import/Export slots
    void onExportMoviesClicked();
    void onExportSeriesClicked();
    void onImportMoviesClicked();
    void onImportSeriesClicked();
    void onExportAllClicked();

    // === Edit state handlers ===
    void onEditStateChanged(EditState::State newState);

    // === NEW: Phase 2 inline editor slots ===
    void onMovieEditorSaved();
    void onSerieEditorSaved();
    void onSeasonEditorSaved();
    void onEpisodeEditorSaved();

    void onDeleteSeasonClicked();
    void onDeleteEpisodeClicked();

private:

    // === Inline Editors ===
    MovieInlineEditor* movieEditor;
    SerieInlineEditor* serieEditor;
    SeasonInlineEditor* seasonEditor;
    EpisodeInlineEditor* episodeEditor;

    // === Edit State Management ===
    EditState* currentEditState;
    QStackedWidget* editorStack;  // Will replace current detail panel

    // Current media being edited (only one active at a time)
    std::shared_ptr<Movie> currentMovie;
    std::shared_ptr<Serie> currentSerie;
    Season* currentSeason;          // Pointer into serie's season vector
    Episode* currentEpisode;        // Pointer into season's episode vector

    enum EditorType {
        NO_EDITOR,
        MOVIE_EDITOR,
        SERIE_EDITOR,
        SEASON_EDITOR,
        EPISODE_EDITOR
    };
    EditorType currentEditorType;

    // === NEW: Helper methods ===
    bool checkUnsavedChanges();     // Prompt user if dirty
    void switchEditor(EditorType type);
    void updateWindowTitle();       // Show "* (modified)" indicator
    void clearCurrentMedia();       // Clear all current media pointers


    // Setup methods
    void setupUI();
    void createSampleData();
    void setupKeyboardShortcuts();

    // Movie methods
    void refreshMovieList();
    std::shared_ptr<Movie> getSelectedMovie() const;

    // Serie methods (new)
    void refreshSerieTree();
    std::shared_ptr<Serie> getSelectedSerie() const;

    // Shared methods
    void clearDetailsPanel();
    QString getViewStateIcon(ViewState state) const;
    QString getViewStateText(ViewState state) const;

    // JSON persistence
    QString getSaveFilePath() const;
    QString getSeriesSaveFilePath() const;
    void saveToJson();
    void loadFromJson();

    // Import/Export helpers
    QString getExportFilePath(const QString& defaultName) const;
    QString getImportFilePath() const;
    bool confirmImport(const QString& type, int count) const;



private:
    QLineEdit* movieSearchBox;

    Ui::MainWindow *ui;
    MediaManager *mediaManager;  //  replaces MovieManager

    // Tab widget
    QTabWidget *tabWidget;

    // Movie UI
    QWidget *movieTab;
    QListWidget *movieListWidget;   //
    QLineEdit *searchLineEdit;      //
    QPushButton *addMovieButton;    //
    // QPushButton *editButton;        //
    // QPushButton *deleteButton;      //

    // Serie UI (new widgets)
    QWidget *serieTab;
    QTreeWidget *serieTree;
    QLineEdit *serieSearchBox;
    QPushButton *addSerieButton;
    // QPushButton *editSerieButton;
    // QPushButton *deleteSerieButton;

    // Shared details panel
    QLabel *titleLabel;
    QLabel *releaseDateLabel;
    QLabel *ratingLabel;
    QLabel *viewStateLabel;
    QLabel *genresLabel;
    QLabel *commentLabel;
    QLabel *actorsLabel;
    QLabel *directorsLabel;
    QTextEdit *descriptionTextEdit;

    QWidget *centralWidget;

    QShortcut* saveShortcut;
    QShortcut* quitShortcut;
    // QShortcut* searchShortcut;
    QShortcut* newItemShortcut;
    QShortcut* deleteShortcut;
    QShortcut* editShortcut;
    QShortcut* cancelShortcut;
};

#endif // MAINWINDOW_H
