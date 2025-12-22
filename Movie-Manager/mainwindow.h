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
#include <memory>
#include "mediamanager.h"
#include "movie.h"
#include "serie.h"
#include "movieeditdialog.h"
#include "jsonserializer.h"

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

private:
    // Setup methods
    void setupUI();
    void createSampleData();

    // Movie methods
    void refreshMovieList();
    void displayMovieDetails(std::shared_ptr<Movie> movie);
    std::shared_ptr<Movie> getSelectedMovie() const;

    // Serie methods (new)
    void refreshSerieTree();
    void displaySerieDetails(std::shared_ptr<Serie> serie);
    void displaySeasonDetails(std::shared_ptr<Serie> serie, Season* season);
    void displayEpisodeDetails(std::shared_ptr<Serie> serie, Season* season, Episode* episode);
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
    Ui::MainWindow *ui;
    MediaManager *mediaManager;  //  replaces MovieManager

    // Tab widget
    QTabWidget *tabWidget;

    // Movie UI
    QWidget *movieTab;
    QListWidget *movieListWidget;   //
    QLineEdit *searchLineEdit;      //
    QPushButton *addMovieButton;    //
    QPushButton *editButton;        //
    QPushButton *deleteButton;      //

    // Serie UI (new widgets)
    QWidget *serieTab;
    QTreeWidget *serieTree;
    QLineEdit *serieSearchBox;
    QPushButton *addSerieButton;
    QPushButton *editSerieButton;
    QPushButton *deleteSerieButton;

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
};

#endif // MAINWINDOW_H
