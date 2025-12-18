#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QTextEdit>
#include <QStandardPaths>
#include "moviemanager.h"
#include "movieeditdialog.h"
#include "jsonserializer.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    /**
     * @brief Called when user clicks on a movie in the list
     * @param current Currently selected item
     */
    void onMovieSelected(QListWidgetItem *current, QListWidgetItem *previous);
    
    /**
     * @brief Called when search text changes
     * @param text Current search query
     */
    void onSearchTextChanged(const QString &text);
    
    /**
     * @brief Called when Add Movie button clicked
     */
    void onAddMovieClicked();
    
    /**
     * @brief Called when Delete button clicked
     */
    void onDeleteMovieClicked();
    
    /**
     * @brief Refresh movie list (after add/delete/search)
     */
    void refreshMovieList();

    void onEditMovieClicked();


private:
    /**
     * @brief Setup all UI widgets
     */
    void setupUI();
    
    /**
     * @brief Create sample movies for testing
     */
    void createSampleData();
    
    /**
     * @brief Display selected movie details in right panel
     * @param movie Movie to display
     */
    void displayMovieDetails(std::shared_ptr<Movie> movie);
    
    /**
     * @brief Clear the details panel
     */
    void clearDetailsPanel();
    
    /**
     * @brief Get currently selected movie
     * @return Shared pointer to movie, or nullptr if none selected
     */
    std::shared_ptr<Movie> getSelectedMovie() const;

    /**
     * @brief Get path to JSON save file
     */
    QString getSaveFilePath() const;
    
    /**
     * @brief Save all movies to JSON
     */
    void saveToJson();
    
    /**
     * @brief Load movies from JSON
     */
    void loadFromJson();

    
private:
    Ui::MainWindow *ui;
    MovieManager *movieManager;
    
    // Left panel widgets
    QListWidget *movieListWidget;
    QLineEdit *searchLineEdit;
    QPushButton *addMovieButton;
    
    // Right panel widgets
    QLabel *titleLabel;
    QLabel *releaseDateLabel;
    QLabel *ratingLabel;
    QLabel *viewStateLabel;
    QLabel *genresLabel;
    QLabel *commentLabel;
    QTextEdit *descriptionTextEdit;
    QLabel *actorsLabel;
    QLabel *directorsLabel;
    QPushButton *deleteButton;
    
    // Central widget
    QWidget *centralWidget;

    QPushButton *editButton;

};

#endif // MAINWINDOW_H
