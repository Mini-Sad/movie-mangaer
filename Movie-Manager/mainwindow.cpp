#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "jsonserializer.h"
#include "serieinlineeditor.h"
#include <QFileDialog>
#include <QSplitter>
#include <QGroupBox>
#include <QFormLayout>
#include <QMessageBox>
#include <QDebug>
#include <QDir>
#include <QStandardPaths>
#include <QShortcut>
#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , mediaManager(new MediaManager(this))
{
    ui->setupUi(this);
    setWindowTitle("Movie Manager - Qt Application");
    resize(1200, 700);

    setupUI();
    loadFromJson();
    createSampleData();
    refreshMovieList();
    refreshSerieTree();
    // Connect refresh signals
    connect(mediaManager->getMovieManager(), &MovieManager::dataChanged,
            this, &MainWindow::refreshMovieList);
    connect(mediaManager->getSerieManager(), &SerieManager::dataChanged,
            this, &MainWindow::refreshSerieTree);

    // AUTO-SAVE CONNECTIONS (ADD THESE)
    connect(mediaManager->getMovieManager(), &MovieManager::dataChanged,
            this, &MainWindow::saveToJson);
    connect(mediaManager->getSerieManager(), &SerieManager::dataChanged,  // CRITICAL!
            this, &MainWindow::saveToJson);

    // === PHASE 1: Initialize edit state ===
    currentEditState = new EditState(this);
    currentEditorType = NO_EDITOR;

    // Connect edit state signals
    connect(currentEditState, &EditState::stateChanged,
            this, &MainWindow::onEditStateChanged);

    qDebug() << "Phase 1: Edit state initialized";

}


MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupUI() {
    // Central widget
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);

    // === CREATE TAB WIDGET ===
    tabWidget = new QTabWidget(this);

    // === MOVIE TAB (your existing UI, wrapped in a tab) ===
    movieTab = new QWidget();
    QVBoxLayout* movieLayout = new QVBoxLayout(movieTab);

    // Movie toolbar (your existing toolbar)
    QHBoxLayout* movieToolbar = new QHBoxLayout();
    addMovieButton = new QPushButton("➕ Add Movie", this);
    searchLineEdit = new QLineEdit(this);
    searchLineEdit->setPlaceholderText("🔍 Search movies...");
    movieToolbar->addWidget(addMovieButton);
    movieToolbar->addWidget(searchLineEdit);
    movieLayout->addLayout(movieToolbar);

    // Movie list (your existing list)
    movieListWidget = new QListWidget(this);
    movieListWidget->setAlternatingRowColors(true);
    movieLayout->addWidget(movieListWidget);

    // Serie search box
    serieSearchBox = new QLineEdit(this);
    serieSearchBox->setPlaceholderText("Search series...");

    // Movie search box
    movieSearchBox = new QLineEdit(this);
    movieSearchBox->setPlaceholderText("Search movies...");

    // Movie buttons (your existing buttons)
    QHBoxLayout* movieButtonLayout = new QHBoxLayout();

    tabWidget->addTab(movieTab, "🎬 Movies");

    // === SERIE TAB (new UI) ===
    serieTab = new QWidget();
    QVBoxLayout* serieLayout = new QVBoxLayout(serieTab);

    // Serie toolbar
    QHBoxLayout* serieToolbar = new QHBoxLayout();
    addSerieButton = new QPushButton("➕ Add Series", this);
    serieSearchBox = new QLineEdit(this);
    serieSearchBox->setPlaceholderText("🔍 Search series...");
    serieToolbar->addWidget(addSerieButton);
    serieToolbar->addWidget(serieSearchBox);
    serieLayout->addLayout(serieToolbar);

    // Serie tree (NEW: hierarchical view)
    serieTree = new QTreeWidget(this);
    serieTree->setHeaderLabels({"Title", "Episodes", "Progress"});
    serieTree->setAlternatingRowColors(true);
    serieTree->setColumnWidth(0, 300);
    serieTree->setColumnWidth(1, 100);
    serieTree->header()->setStretchLastSection(true);
    serieLayout->addWidget(serieTree);

    // Serie buttons
    QHBoxLayout* serieButtonLayout = new QHBoxLayout();

    tabWidget->addTab(serieTab, "📺 Series");

    // === STACKED WIDGET FOR EDITORS (Phase 2) ===
    editorStack = new QStackedWidget(this);

    // Create movie inline editor
    movieEditor = new MovieInlineEditor(this);
    editorStack->addWidget(movieEditor);  // Index 0

    // CREATE SERIE EDITOR
    serieEditor = new SerieInlineEditor(this);
    editorStack->addWidget(serieEditor);  // Index 1

    seasonEditor = new SeasonInlineEditor(this);
    editorStack->addWidget(seasonEditor); // index 2

    episodeEditor = new EpisodeInlineEditor(this);
    editorStack->addWidget(episodeEditor); // index 3

    // Placeholder for no selection
    QWidget* placeholderWidget = new QWidget(this);
    QVBoxLayout* placeholderLayout = new QVBoxLayout(placeholderWidget);
    QLabel* placeholderLabel = new QLabel("Select an item to view details", this);
    placeholderLabel->setAlignment(Qt::AlignCenter);
    placeholderLabel->setStyleSheet("color: #999; font-size: 14pt;");
    placeholderLayout->addStretch();
    placeholderLayout->addWidget(placeholderLabel);
    placeholderLayout->addStretch();
    editorStack->addWidget(placeholderWidget);  // Index 2

    // Start with placeholder
    editorStack->setCurrentIndex(4);


    // QGroupBox* descGroup = new QGroupBox("Description", this);
    // QVBoxLayout* descLayout = new QVBoxLayout();
    descriptionTextEdit = new QTextEdit(this);
    descriptionTextEdit->setReadOnly(true);
    // descLayout->addWidget(descriptionTextEdit);
    // descGroup->setLayout(descLayout);

    // Layout with splitter
    QSplitter* splitter = new QSplitter(Qt::Horizontal, this);

    QWidget* leftWidget = new QWidget();
    QVBoxLayout* leftLayout = new QVBoxLayout(leftWidget);
    leftLayout->addWidget(tabWidget);

    QWidget* rightWidget = new QWidget();
    QVBoxLayout* rightLayout = new QVBoxLayout(rightWidget);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->addWidget(editorStack);

    rightWidget->setMinimumWidth(450);

    splitter->addWidget(leftWidget);
    splitter->addWidget(rightWidget);
    splitter->setStretchFactor(0, 2);
    splitter->setStretchFactor(1, 1);

    mainLayout->addWidget(splitter);

    // === CONNECT SIGNALS ===

    // Movie signals (your existing connections, kept the same)
    connect(movieListWidget, &QListWidget::currentItemChanged,
            this, &MainWindow::onMovieSelected);
    connect(searchLineEdit, &QLineEdit::textChanged,
            this, &MainWindow::onSearchTextChanged);
    connect(addMovieButton, &QPushButton::clicked,
            this, &MainWindow::onAddMovieClicked);

    // Serie signals (new)
    connect(serieTree, &QTreeWidget::currentItemChanged,
            this, &MainWindow::onSerieSelected);
    connect(serieTree, &QTreeWidget::itemDoubleClicked,
            this, &MainWindow::onEpisodeDoubleClicked);
    connect(serieSearchBox, &QLineEdit::textChanged,
            this, &MainWindow::onSerieSearchTextChanged);
    connect(addSerieButton, &QPushButton::clicked,
            this, &MainWindow::onAddSerieClicked);

    // Serie editor -
    connect(serieEditor, &SerieInlineEditor::deleteRequested,
            this, &MainWindow::onDeleteSerieClicked);

    // Season editor -
    connect(seasonEditor, &SeasonInlineEditor::deleteRequested,
            this, &MainWindow::onDeleteSeasonClicked);

    // Episode editor
    connect(episodeEditor, &EpisodeInlineEditor::deleteRequested,
            this, &MainWindow::onDeleteEpisodeClicked);

    // Connect signals (add serie auto-save)
    connect(mediaManager->getMovieManager(), &MovieManager::dataChanged,
            this, &MainWindow::refreshMovieList);
    connect(mediaManager->getSerieManager(), &SerieManager::dataChanged,
            this, &MainWindow::refreshSerieTree);

    // Auto-save on changes
    connect(mediaManager->getMovieManager(), &MovieManager::dataChanged,
            this, &MainWindow::saveToJson);
    connect(mediaManager->getSerieManager(), &SerieManager::dataChanged,
            this, &MainWindow::saveToJson);


    // === PHASE 2: Connect inline editor signals ===
    connect(movieEditor, &MovieInlineEditor::saveRequested,
            this, &MainWindow::onMovieEditorSaved);
    connect(movieEditor, &MovieInlineEditor::dataChanged,
            this, &MainWindow::refreshMovieList);

    //
    connect(serieEditor, &SerieInlineEditor::saveRequested,
            this, &MainWindow::onSerieEditorSaved);
    connect(serieEditor, &SerieInlineEditor::dataChanged,
            this, &MainWindow::refreshSerieTree);

    connect(seasonEditor, &SeasonInlineEditor::saveRequested,
            this, &MainWindow::onSeasonEditorSaved);
    connect(seasonEditor, &SeasonInlineEditor::dataChanged,
            this, &MainWindow::refreshSerieTree);

    connect(episodeEditor, &EpisodeInlineEditor::saveRequested,
            this, &MainWindow::onEpisodeEditorSaved);
    connect(episodeEditor, &EpisodeInlineEditor::dataChanged,
            this, &MainWindow::refreshSerieTree);

    connect(movieEditor, &MovieInlineEditor::deleteRequested,
            this, &MainWindow::onDeleteMovieClicked);


    qDebug() << "Phase 2: All InlineEditors integrated (Movie/Serie/Season/Episode)";


    // Create menu bar
    QMenuBar *menuBar = new QMenuBar(this);
    setMenuBar(menuBar);

    // File menu
    QMenu *fileMenu = menuBar->addMenu("&File");

    QAction *exportMoviesAction = fileMenu->addAction("Export Movies...");
    QAction *exportSeriesAction = fileMenu->addAction("Export Series...");
    QAction *exportAllAction = fileMenu->addAction("Export All (Backup)...");
    fileMenu->addSeparator();
    QAction *importMoviesAction = fileMenu->addAction("Import Movies...");
    QAction *importSeriesAction = fileMenu->addAction("Import Series...");
    fileMenu->addSeparator();
    QAction *exitAction = fileMenu->addAction("E&xit");

    // Help menu
    QMenu *helpMenu = menuBar->addMenu("&Help");
    QAction *aboutAction = helpMenu->addAction("About");

    // Connect file menu actions
    connect(exportMoviesAction, &QAction::triggered, this, &MainWindow::onExportMoviesClicked);
    connect(exportSeriesAction, &QAction::triggered, this, &MainWindow::onExportSeriesClicked);
    connect(exportAllAction, &QAction::triggered, this, &MainWindow::onExportAllClicked);
    connect(importMoviesAction, &QAction::triggered, this, &MainWindow::onImportMoviesClicked);
    connect(importSeriesAction, &QAction::triggered, this, &MainWindow::onImportSeriesClicked);
    connect(exitAction, &QAction::triggered, this, &QMainWindow::close);
    connect(aboutAction, &QAction::triggered, this, [this]() {
        QMessageBox::about(this, "About Media Manager",
                           "Media Library Manager v2.0\n\n"
                           "A comprehensive tool for managing your movies and TV series collection.\n\n"
                           "Features:\n"
                           "• Movie and series tracking\n"
                           "• Episode-level management\n"
                           "• Ratings and comments\n"
                           "• JSON import/export\n"
                           "• Search and filtering"
                           "Shortcuts:\n"
                           "  Ctrl+S - Save\n"
                           "  Ctrl+Q - Quit\n"
                           "  Ctrl+F - Search\n"
                           "  Ctrl+N - New Item\n"
                           "  Delete - Delete Item\n"
                           "  Esc - Cancel Editing"
                           "Authors: Vergel, Yahaya");
    });

    setupKeyboardShortcuts();
}


void MainWindow::createSampleData() {
    using namespace std::chrono;

    // Only create data if both collections are empty
    if (mediaManager->getMovieManager()->getMovieCount() > 0 ||
        mediaManager->getSerieManager()->getSerieCount() > 0) {
        return;
    }

    // Create persons
    auto nolan = std::make_shared<Person>("Christopher", "Nolan");
    auto dicaprio = std::make_shared<Person>("Leonardo", "DiCaprio");
    auto vince = std::make_shared<Person>("Vince", "Gilligan");
    auto bryan = std::make_shared<Person>("Bryan", "Cranston");
    auto aaron = std::make_shared<Person>("Aaron", "Paul");

    // === ADD SAMPLE MOVIES ===
    auto inception = std::make_shared<Movie>("Inception", year(2010) / July / 16);
    inception->setDescription("A thief who steals corporate secrets through dream-sharing technology is given the inverse task of planting an idea.");
    inception->addGenre(Genre::SCIFI);
    inception->addGenre(Genre::THRILLER);
    inception->setRating(9);
    inception->setViewState(ViewState::WATCHED);
    inception->addDirector(nolan);
    inception->addActor(dicaprio);

    auto darkKnight = std::make_shared<Movie>("The Dark Knight", year(2008) / July / 18);
    darkKnight->setDescription("Batman faces the Joker in an epic battle for Gotham's soul.");
    darkKnight->addGenre(Genre::ACTION);
    darkKnight->addGenre(Genre::THRILLER);
    darkKnight->setRating(10);
    darkKnight->setViewState(ViewState::WATCHED);

    mediaManager->getMovieManager()->addMovie(inception);
    mediaManager->getMovieManager()->addMovie(darkKnight);

    // === ADD SAMPLE SERIES ===
    auto breakingBad = std::make_shared<Serie>("Breaking Bad", year(2008) / January / 20);
    breakingBad->setDescription("A chemistry teacher diagnosed with cancer turns to cooking meth to secure his family's future.");
    breakingBad->addGenre(Genre::DRAMA);
    breakingBad->addGenre(Genre::CRIME);
    breakingBad->addGenre(Genre::THRILLER);
    breakingBad->setRating(10);
    breakingBad->setComment("One of the best shows ever made!");

    // Season 1
    Season s1(1, "Season 1", year(2008) / January / 20);
    s1.setDescription("Walter White's transformation begins");

    Episode ep1(1, "Pilot", year(2008) / January / 20);
    ep1.setDescription("Walter learns he has cancer and makes a life-changing decision");
    ep1.setViewState(ViewState::WATCHED);
    ep1.setRating(9);
    ep1.addDirector(vince);
    ep1.addActor(bryan);
    ep1.addActor(aaron);
    s1.addEpisode(ep1);

    Episode ep2(2, "Cat's in the Bag...", year(2008) / January / 27);
    ep2.setDescription("Walter and Jesse try to dispose of the evidence");
    ep2.setViewState(ViewState::WATCHED);
    ep2.setRating(8);
    s1.addEpisode(ep2);

    Episode ep3(3, "...And the Bag's in the River", year(2008) / February / 10);
    ep3.setDescription("Walter faces a difficult moral choice");
    ep3.setViewState(ViewState:: TO_WATCH);
    s1.addEpisode(ep3);

    breakingBad->addSeason(s1);

    // Season 2
    Season s2(2, "Season 2", year(2009) / March / 8);
    Episode ep4(1, "Seven Thirty-Seven", year(2009) / March / 8);
    ep4.setViewState(ViewState::WATCHED);
    s2.addEpisode(ep4);

    Episode ep5(2, "Grilled", year(2009) / March / 15);
    ep5.setViewState(ViewState:: TO_WATCH);
    s2.addEpisode(ep5);

    breakingBad->addSeason(s2);

    mediaManager->getSerieManager()->addSerie(breakingBad);

    // Add Stranger Things
    auto stranger = std::make_shared<Serie>("Stranger Things", year(2016) / July / 15);
    stranger->setDescription("A group of kids uncover supernatural mysteries in their small town");
    stranger->addGenre(Genre::SCIFI);
    stranger->addGenre(Genre::HORROR);
    stranger->addGenre(Genre::THRILLER);
    stranger->setRating(8);

    mediaManager->getSerieManager()->addSerie(stranger);
}


// === MOVIE METHODS (Updated to use MediaManager) ===

void MainWindow::refreshMovieList() {
    movieListWidget->clear();

    QString searchText = searchLineEdit->text().trimmed();
    std::vector<std::shared_ptr<Movie>> movies;

    if (searchText.isEmpty()) {
        movies = mediaManager->getMovieManager()->getAllMovies();  // CHANGED
    } else {
        movies = mediaManager->getMovieManager()->searchByTitle(searchText);  // CHANGED
    }

    for (const auto& movie : movies) {
        QString icon = getViewStateIcon(movie->getViewState());
        QString name = QString::fromStdString(movie->getName());
        QString rating = movie->getRating().has_value()
                             ? QString(" ⭐%1").arg(movie->getRating().value())
                             : "";

        QString displayText = QString("%1 %2%3").arg(icon, name, rating);

        QListWidgetItem* item = new QListWidgetItem(displayText);
        QVariant movieVariant;
        movieVariant.setValue(movie);
        item->setData(Qt::UserRole, movieVariant);
        movieListWidget->addItem(item);
    }

    setWindowTitle(QString("Media Library - %1 movies").arg(movies.size()));
}

void MainWindow::onMovieSelected(QListWidgetItem *current, QListWidgetItem *previous)
{
    Q_UNUSED(previous);

    if (!current) {
        // No selection - show placeholder
        editorStack->setCurrentIndex(4);
        return;
    }

    auto movie = getSelectedMovie();
    if (movie) {
        // Update current media tracking
        currentMovie = movie;
        currentSerie.reset();
        currentSeason = nullptr;
        currentEpisode = nullptr;
        currentEditorType = MOVIE_EDITOR;

        // Load movie into inline editor
        movieEditor->setMovie(movie);
        editorStack->setCurrentIndex(0);  // Show movie editor

        // Update window title
        updateWindowTitle();

    } else {
        editorStack->setCurrentIndex(4);
    }
}


void MainWindow::onSearchTextChanged(const QString &text) {
    Q_UNUSED(text);
    refreshMovieList();
}

void MainWindow::onAddMovieClicked()
{
    // Create a new movie with default values
    auto newMovie = std::make_shared<Movie>(
        "New Movie",  // Default name - user will rename immediately
        std::chrono::year_month_day{
            std::chrono::year{2025},
            std::chrono::January,
            std::chrono::day{1}
        }
        );

    // Set some sensible defaults
    newMovie->setViewState(ViewState::TO_WATCH);

    // Add to manager
    mediaManager->getMovieManager()->addMovie(newMovie);

    // Refresh list
    refreshMovieList();

    // Find and select the new movie in the list
    for (int i = 0; i < movieListWidget->count(); ++i) {
        QListWidgetItem* item = movieListWidget->item(i);
        auto movie = item->data(Qt::UserRole).value<std::shared_ptr<Movie>>();
        if (movie == newMovie) {
            movieListWidget->setCurrentItem(item);
            break;
        }
    }

    // The selection will trigger onMovieSelected, which loads it into the editor
    // Now put the editor in edit mode immediately
    if (currentMovie == newMovie) {
        movieEditor->setReadOnly(false);  // Enter edit mode
        movieEditor->focusPrimaryField();  // Focus the title field

        statusBar()->showMessage("Enter movie details and click Save", 5000);
    }
}


void MainWindow::onEditMovieClicked()
{
    // Trigger edit mode in inline editor
    if (currentEditorType == MOVIE_EDITOR && movieEditor->getMovie()) {
        movieEditor->setReadOnly(false);
        movieEditor->focusPrimaryField();
    }
}


void MainWindow::onDeleteMovieClicked() {
    auto movie = getSelectedMovie();
    if (!movie) return;

    QString name = QString::fromStdString(movie->getName());
    auto reply = QMessageBox::question(this, "Delete Movie",
                                       QString("Delete '%1'?").arg(name),
                                       QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        int index = movieListWidget->currentRow();
        if (mediaManager->getMovieManager()->removeMovie(index)) {
            clearDetailsPanel();
            saveToJson();
            QMessageBox::information(this, "Success", "Movie deleted!");
        }
    }
}



std::shared_ptr<Movie> MainWindow::getSelectedMovie() const {
    QListWidgetItem* item = movieListWidget->currentItem();
    if (!item) return nullptr;

    return item->data(Qt::UserRole).value<std::shared_ptr<Movie>>();
}



QString MainWindow::getSaveFilePath() const
{
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(dataPath);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    return dataPath + "/movies.json";
}




// === SERIE METHODS (New Implementation) ===

void MainWindow::refreshSerieTree() {
    serieTree->clear();

    QString searchText = serieSearchBox->text().trimmed();
    std::vector<std::shared_ptr<Serie>> series;

    if (searchText.isEmpty()) {
        series = mediaManager->getSerieManager()->getAllSeries();
    } else {
        series = mediaManager->getSerieManager()->searchByTitle(searchText);
    }

    for (const auto& serie : series) {
        QString icon = getViewStateIcon(serie->getViewState());
        QString name = QString::fromStdString(serie->getName());
        QString rating = serie->getRating().has_value()
                             ? QString(" ⭐%1").arg(serie->getRating().value())
                             : "";

        QTreeWidgetItem* serieItem = new QTreeWidgetItem();
        serieItem->setText(0, QString("%1 %2%3").arg(icon, name, rating));
        serieItem->setText(1, QString("%1 episodes").arg(serie->getTotalEpisodeCount()));
        serieItem->setText(2, QString("%1%").arg(static_cast<int>(serie->getOverallProgress() * 100)));

        QVariant serieVariant;
        serieVariant.setValue(serie);
        serieItem->setData(0, Qt::UserRole, serieVariant);
        serieItem->setData(0, Qt::UserRole + 1, "SERIE");

        // Add seasons
        for (const auto& season : serie->getSeasons()) {
            QTreeWidgetItem* seasonItem = new QTreeWidgetItem(serieItem);
            seasonItem->setText(0, QString("📁 Season %1: %2")
                                       .arg(season.getNumber())
                                       .arg(QString::fromStdString(season.getName())));
            seasonItem->setText(1, QString("%1 episodes").arg(season.getEpisodeCount()));
            seasonItem->setText(2, QString("%1%").arg(static_cast<int>(season.getProgress() * 100)));

            seasonItem->setData(0, Qt::UserRole + 1, "SEASON");
            seasonItem->setData(0, Qt::UserRole + 2, season.getNumber());

            // Add episodes
            for (const auto& episode : season.getEpisodes()) {
                QTreeWidgetItem* epItem = new QTreeWidgetItem(seasonItem);
                QString epIcon = (episode.getViewState() == ViewState::WATCHED) ? "✅" : "⬜";
                epItem->setText(0, QString("%1 E%2: %3")
                                       .arg(epIcon)
                                       .arg(episode.getNumber(), 2, 10, QChar('0'))
                                       .arg(QString::fromStdString(episode.getName())));

                if (episode.getRating().has_value()) {
                    epItem->setText(1, QString("⭐ %1/10").arg(episode.getRating().value()));
                }

                epItem->setText(2, getViewStateText(episode.getViewState()));

                epItem->setData(0, Qt::UserRole + 1, "EPISODE");
                epItem->setData(0, Qt::UserRole + 2, season.getNumber());
                epItem->setData(0, Qt::UserRole + 3, episode.getNumber());
            }
        }

        serieTree->addTopLevelItem(serieItem);
        serieItem->setExpanded(true);
    }
}

void MainWindow::onSerieSelected()
{
    QTreeWidgetItem* item = serieTree->currentItem();

    if (!item) {
        editorStack->setCurrentIndex(4);  // Placeholder
        return;
    }

    QString type = item->data(0, Qt::UserRole + 1).toString();
    auto serie = getSelectedSerie();

    if (!serie) {
        editorStack->setCurrentIndex(4);
        return;
    }

    // Update current media tracking
    currentMovie.reset();
    currentSerie = serie;
    currentSeason = nullptr;
    currentEpisode = nullptr;

    if (type == "SERIE") {
        currentEditorType = SERIE_EDITOR;

        serieEditor->setSerie(serie);
        editorStack->setCurrentIndex(1);  // Serie editor

    } else if (type == "SEASON") {
        currentEditorType = SEASON_EDITOR;

        int seasonNum = item->data(0, Qt::UserRole + 2).toInt();
        Season* season = serie->getSeason(seasonNum);
        currentSeason = season;

        if (season) {
            seasonEditor->setSeason(serie, season);
            editorStack->setCurrentIndex(2);  // Season editor
        } else {
            editorStack->setCurrentIndex(4);
        }

    } else if (type == "EPISODE") {
        currentEditorType = EPISODE_EDITOR;

        int seasonNum = item->data(0, Qt::UserRole + 2).toInt();
        int epNum = item->data(0, Qt::UserRole + 3).toInt();
        Season* season = serie->getSeason(seasonNum);

        if (season) {
            Episode* episode = season->getEpisode(epNum);
            currentEpisode = episode;

            if (episode) {
                // Load episode into inline editor
                episodeEditor->setEpisode(serie, season, episode);
                editorStack->setCurrentIndex(3);  // Episode editor
            } else {
                editorStack->setCurrentIndex(4);
            }
        } else {
            editorStack->setCurrentIndex(4);
        }

    }

    updateWindowTitle();
}


void MainWindow::onSerieSearchTextChanged() {
    refreshSerieTree();
}

void MainWindow::onAddSerieClicked()
{
    // Create a new series with default values
    auto newSerie = std::make_shared<Serie>(
        "New Series",
        std::chrono::year_month_day{
            std::chrono::year{2025},
            std::chrono::January,
            std::chrono::day{1}
        }
        );

    newSerie->setViewState(ViewState::TO_WATCH);

    // Add to manager
    mediaManager->getSerieManager()->addSerie(newSerie);

    // Refresh tree
    refreshSerieTree();

    // Find and select the new series in tree
    for (int i = 0; i < serieTree->topLevelItemCount(); ++i) {
        QTreeWidgetItem* item = serieTree->topLevelItem(i);
        auto serie = item->data(0, Qt::UserRole).value<std::shared_ptr<Serie>>();
        if (serie == newSerie) {
            serieTree->setCurrentItem(item);
            break;
        }
    }

    // Put editor in edit mode immediately
    if (currentSerie == newSerie) {
        serieEditor->setReadOnly(false);
        serieEditor->focusPrimaryField();
        statusBar()->showMessage("Enter series details and click Save", 5000);
    }
}


void MainWindow::onEditSerieClicked()
{
    // Trigger edit mode in inline editor
    if (currentEditorType == SERIE_EDITOR && serieEditor->getSerie()) {
        serieEditor->setReadOnly(false);
        serieEditor->focusPrimaryField();
    }
}




void MainWindow::onDeleteSerieClicked()
{
    auto serie = getSelectedSerie();
    if (!serie) return;

    QString name = QString::fromStdString(serie->getName());

    auto reply = QMessageBox::question(
        this,
        "Delete Series",
        QString("Delete \"%1\" and all its seasons/episodes?").arg(name),
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        // Find the index of this serie
        auto allSeries = mediaManager->getSerieManager()->getAllSeries();
        for (size_t i = 0; i < allSeries.size(); ++i) {
            if (allSeries[i] == serie) {
                // Clear current selection
                currentSerie.reset();
                currentSeason = nullptr;
                currentEpisode = nullptr;
                currentEditorType = NO_EDITOR;

                // Show placeholder
                editorStack->setCurrentIndex(1);

                // Remove from manager
                if (mediaManager->getSerieManager()->removeSerie(static_cast<int>(i))) {
                    refreshSerieTree();
                    saveToJson();
                    updateWindowTitle();
                    QMessageBox::information(this, "Success", "Series deleted!");
                    return;
                }
            }
        }
    }
}

void MainWindow::onEpisodeDoubleClicked(QTreeWidgetItem* item, int column) {
    Q_UNUSED(column);

    QString type = item->data(0, Qt::UserRole + 1).toString();
    if (type != "EPISODE") return;

    auto serie = getSelectedSerie();
    if (!serie) return;

    int seasonNum = item->data(0, Qt::UserRole + 2).toInt();
    int epNum = item->data(0, Qt::UserRole + 3).toInt();

    Season* season = serie->getSeason(seasonNum);
    if (!season) return;

    Episode* episode = season->getEpisode(epNum);
    if (!episode) return;

    // Toggle watched status
    if (episode->getViewState() == ViewState::WATCHED) {
        episode->setViewState(ViewState:: TO_WATCH);
    } else {
        episode->setViewState(ViewState::WATCHED);
    }

    refreshSerieTree();
    saveToJson();
}

std::shared_ptr<Serie> MainWindow::getSelectedSerie() const {
    QTreeWidgetItem* item = serieTree->currentItem();
    if (!item) return nullptr;

    // Walk up to find the top-level serie item
    while (item->parent()) {
        item = item->parent();
    }

    return item->data(0, Qt::UserRole).value<std::shared_ptr<Serie>>();
}


// === SHARED METHODS ===

void MainWindow::clearDetailsPanel()
{
    // Show placeholder when nothing is selected
    editorStack->setCurrentIndex(1);

    // Clear current media tracking
    currentMovie.reset();
    currentSerie.reset();
    currentSeason = nullptr;
    currentEpisode = nullptr;
    currentEditorType = NO_EDITOR;

    updateWindowTitle();
}


QString MainWindow::getViewStateIcon(ViewState state) const {
    switch (state) {
    case ViewState::WATCHED: return "✅";
    case ViewState::WATCHING: return "▶️";
    case ViewState:: TO_WATCH: return "📌";
    case ViewState:: TO_REWATCH: return "🔄";
    case ViewState::PAUSED: return "⏸️";
    case ViewState::UPCOMING: return "🔜";
    default: return "⬜";
    }
}

QString MainWindow::getViewStateText(ViewState state) const {
    switch (state) {
    case ViewState::WATCHED: return "✅ Watched";
    case ViewState::WATCHING: return "▶️ Watching";
    case ViewState:: TO_WATCH: return "📌 To Watch";
    case ViewState:: TO_REWATCH: return "🔄 To Rewatch";
    case ViewState::PAUSED: return "⏸️ Paused";
    case ViewState::UPCOMING: return "🔜 Upcoming";
    default: return "⬜ None";
    }
}

QString MainWindow::getSeriesSaveFilePath() const {
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(path);
    if (!dir.exists()) {
        dir.mkpath(path);
    }
    return path + "/series.json";  // Separate file for series
}

void MainWindow::saveToJson() {
    // Save movies
    QString moviePath = getSaveFilePath();
    JsonSerializer::saveMovies(
        mediaManager->getMovieManager()->getAllMovies(),
        moviePath
        );

    // Save series
    QString seriePath = getSeriesSaveFilePath();
    JsonSerializer::saveSeries(
        mediaManager->getSerieManager()->getAllSeries(),
        seriePath
        );

    statusBar()->showMessage("Saved", 1000);
}

void MainWindow::loadFromJson() {
    // Disconnect auto-save during load
    disconnect(mediaManager->getMovieManager(), &MovieManager::dataChanged,
               this, &MainWindow::saveToJson);
    disconnect(mediaManager->getSerieManager(), &SerieManager::dataChanged,
               this, &MainWindow::saveToJson);

    // Load movies
    QString moviePath = getSaveFilePath();
    QFile movieFile(moviePath);
    if (movieFile.exists()) {
        auto movies = JsonSerializer::loadMovies(moviePath);
        for (const auto& movie : movies) {
            mediaManager->getMovieManager()->addMovie(movie);
        }
        qDebug() << "Loaded" << movies.size() << "movies from" << moviePath;
    }

    // Load series
    QString seriePath = getSeriesSaveFilePath();
    QFile serieFile(seriePath);
    if (serieFile.exists()) {
        auto series = JsonSerializer::loadSeries(seriePath);
        for (const auto& serie : series) {
            mediaManager->getSerieManager()->addSerie(serie);
        }
        qDebug() << "Loaded" << series.size() << "series from" << seriePath;
    }

    // Reconnect auto-save
    connect(mediaManager->getMovieManager(), &MovieManager::dataChanged,
            this, &MainWindow::saveToJson);
    connect(mediaManager->getSerieManager(), &SerieManager::dataChanged,
            this, &MainWindow::saveToJson);
}

// ===== IMPORT/EXPORT METHODS =====

QString MainWindow::getExportFilePath(const QString& defaultName) const
{
    QString defaultPath = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    defaultPath += "/" + defaultName;

    QString filePath = QFileDialog::getSaveFileName(
        const_cast<MainWindow*>(this),
        "Export to JSON",
        defaultPath,
        "JSON Files (*.json);;All Files (*)"
        );

    return filePath;
}

QString MainWindow::getImportFilePath() const
{
    QString defaultPath = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);

    QString filePath = QFileDialog::getOpenFileName(
        const_cast<MainWindow*>(this),
        "Import from JSON",
        defaultPath,
        "JSON Files (*.json);;All Files (*)"
        );

    return filePath;
}

bool MainWindow::confirmImport(const QString& type, int count) const
{
    auto reply = QMessageBox::question(
        const_cast<MainWindow*>(this),
        "Confirm Import",
        QString("Import %1 %2?\n\n"
                "Choose:\n"
                "• Yes - Merge with existing collection (keep both)\n"
                "• No - Replace existing collection (delete current)")
            .arg(count)
            .arg(type),
        QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel
        );

    return reply != QMessageBox::Cancel;
}

void MainWindow::onExportMoviesClicked()
{
    QString filePath = getExportFilePath("my_movies.json");
    if (filePath.isEmpty()) return;

    try {
        JsonSerializer::saveMoviesToFile(mediaManager->getMovieManager()->getMovies(), filePath);

        QMessageBox::information(this, "Export Successful",
                                 QString("Exported %1 movies to:\n%2")
                                     .arg(mediaManager->getMovieManager()->getMovieCount())
                                     .arg(filePath));
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Export Failed",
                              QString("Failed to export movies:\n%1").arg(e.what()));
    }
}

void MainWindow::onExportSeriesClicked()
{
    QString filePath = getExportFilePath("my_series.json");
    if (filePath.isEmpty()) return;

    try {
        JsonSerializer::saveSeriesToFile(mediaManager->getSerieManager()->getSeries(), filePath);

        QMessageBox::information(this, "Export Successful",
                                 QString("Exported %1 series to:\n%2")
                                     .arg(mediaManager->getSerieManager()->getSerieCount())
                                     .arg(filePath));
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Export Failed",
                              QString("Failed to export series:\n%1").arg(e.what()));
    }
}

void MainWindow::onImportMoviesClicked()
{
    QString filePath = getImportFilePath();
    if (filePath.isEmpty()) return;

    try {
        // Load movies from file
        auto importedMovies = JsonSerializer::loadMoviesFromFile(filePath);

        if (importedMovies.empty()) {
            QMessageBox::warning(this, "Import Warning", "No movies found in the selected file.");
            return;
        }

        // Ask user: merge or replace
        auto reply = QMessageBox::question(this, "Import Mode",
                                           QString("Found %1 movies in file.\n\n"
                                                   "How do you want to import?\n\n"
                                                   "• Yes - Merge (add to existing collection)\n"
                                                   "• No - Replace (delete current movies)")
                                               .arg(importedMovies.size()),
                                           QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);

        if (reply == QMessageBox::Cancel) return;

        if (reply == QMessageBox::No) {
            // Replace mode - clear existing movies
            auto confirm = QMessageBox::warning(this, "Confirm Replace",
                                                QString("This will DELETE all %1 existing movies!\n\n"
                                                        "Are you sure?")
                                                    .arg(mediaManager->getMovieManager()->getMovieCount()),
                                                QMessageBox::Yes | QMessageBox::No);

            if (confirm != QMessageBox::Yes) return;

            // Clear existing
            auto& movies = mediaManager->getMovieManager()->getMovies();
            while (!movies.empty()) {
                mediaManager->getMovieManager()->removeMovie(0);  // Remove by index
            }
        }

        // Add imported movies
        int addedCount = 0;
        for (const auto& movie : importedMovies) {
            mediaManager->getMovieManager()->addMovie(movie);
            addedCount++;
        }

        refreshMovieList();
        saveToJson();

        QMessageBox::information(this, "Import Successful",
                                 QString("Successfully imported %1 movies from:\n%2")
                                     .arg(addedCount)
                                     .arg(filePath));
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Import Failed",
                              QString("Failed to import movies:\n%1").arg(e.what()));
    }
}

void MainWindow::onImportSeriesClicked()
{
    QString filePath = getImportFilePath();
    if (filePath.isEmpty()) return;

    try {
        // Load series from file
        auto importedSeries = JsonSerializer::loadSeriesFromFile(filePath);

        if (importedSeries.empty()) {
            QMessageBox::warning(this, "Import Warning", "No series found in the selected file.");
            return;
        }

        // Ask user: merge or replace
        auto reply = QMessageBox::question(this, "Import Mode",
                                           QString("Found %1 series in file.\n\n"
                                                   "How do you want to import?\n\n"
                                                   "• Yes - Merge (add to existing collection)\n"
                                                   "• No - Replace (delete current series)")
                                               .arg(importedSeries.size()),
                                           QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);

        if (reply == QMessageBox::Cancel) return;

        if (reply == QMessageBox::No) {
            // Replace mode - clear existing series
            auto confirm = QMessageBox::warning(this, "Confirm Replace",
                                                QString("This will DELETE all %1 existing series!\n\n"
                                                        "Are you sure?")
                                                    .arg(mediaManager->getSerieManager()->getSerieCount()),
                                                QMessageBox::Yes | QMessageBox::No);

            if (confirm != QMessageBox::Yes) return;

            // Clear existing
            auto& series = mediaManager->getSerieManager()->getSeries();
            while (!series.empty()) {
                mediaManager->getSerieManager()->removeSerie(0);  // Remove by index
            }
        }

        // Add imported series
        int addedCount = 0;
        for (const auto& serie : importedSeries) {
            mediaManager->getSerieManager()->addSerie(serie);
            addedCount++;
        }

        refreshSerieTree();
        saveToJson();

        QMessageBox::information(this, "Import Successful",
                                 QString("Successfully imported %1 series from:\n%2")
                                     .arg(addedCount)
                                     .arg(filePath));
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Import Failed",
                              QString("Failed to import series:\n%1").arg(e.what()));
    }
}

void MainWindow::onExportAllClicked()
{
    QString dirPath = QFileDialog::getExistingDirectory(
        this,
        "Choose Export Folder",
        QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)
        );

    if (dirPath.isEmpty()) return;

    try {
        QString moviesPath = dirPath + "/movies_backup.json";
        QString seriesPath = dirPath + "/series_backup.json";

        JsonSerializer::saveMoviesToFile(mediaManager->getMovieManager()->getMovies(), moviesPath);
        JsonSerializer::saveSeriesToFile(mediaManager->getSerieManager()->getSeries(), seriesPath);

        QMessageBox::information(this, "Export Successful",
                                 QString("Backup created successfully!\n\n"
                                         "Movies: %1\n"
                                         "Series: %2\n\n"
                                         "Location: %3")
                                     .arg(mediaManager->getMovieManager()->getMovieCount())
                                     .arg(mediaManager->getSerieManager()->getSerieCount())
                                     .arg(dirPath));
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Export Failed",
                              QString("Failed to create backup:\n%1").arg(e.what()));
    }
}


// ============================================================================
// PHASE 1: Edit State Management Methods
// ============================================================================

void MainWindow::clearCurrentMedia()
{
    currentMovie.reset();
    currentSerie.reset();
    currentSeason = nullptr;
    currentEpisode = nullptr;
    currentEditorType = NO_EDITOR;
}

bool MainWindow::checkUnsavedChanges()
{
    if (!currentEditState || currentEditState->getState() != EditState::DIRTY) {
        return true;  // No unsaved changes, proceed
    }

    auto reply = QMessageBox::question(
        this,
        "Unsaved Changes",
        "You have unsaved changes. What would you like to do?",
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel,
        QMessageBox::Save  // Default button
        );

    if (reply == QMessageBox::Save) {
        // User wants to save - trigger save based on current editor type
        // Note: Actual save implementation will come in Phase 2
        // For now, just mark clean
        currentEditState->markClean();
        statusBar()->showMessage("Changes saved", 2000);
        return true;  // Proceed with navigation

    } else if (reply == QMessageBox::Discard) {
        // User wants to discard changes
        currentEditState->clearHistory();
        statusBar()->showMessage("Changes discarded", 2000);
        return true;  // Proceed with navigation

    } else {  // Cancel
        return false;  // Block navigation, stay on current item
    }
}

void MainWindow::switchEditor(EditorType type)
{
    // Check unsaved changes before switching
    if (!checkUnsavedChanges()) {
        return;  // User cancelled, don't switch
    }

    currentEditorType = type;

    // Phase 2 will implement actual editor switching
    // For now, just update window title
    updateWindowTitle();
}

void MainWindow::updateWindowTitle()
{
    QString title = "Media Library Manager";

    // Add current media name if any
    if (currentMovie) {
        title += QString(" - %1").arg(
            QString::fromStdString(currentMovie->getName())
            );
    } else if (currentSerie) {
        title += QString(" - %1").arg(
            QString::fromStdString(currentSerie->getName())
            );
    } else if (currentSeason) {
        title += QString(" - %1").arg(
            QString::fromStdString(currentSeason->getName())
            );
    } else if (currentEpisode) {
        title += QString(" - %1").arg(
            QString::fromStdString(currentEpisode->getName())
            );
    }

    // Add dirty indicator
    if (currentEditState && currentEditState->getState() == EditState::DIRTY) {
        title += " *";
    }

    setWindowTitle(title);
}


void MainWindow::onEditStateChanged(EditState::State newState)
{
    updateWindowTitle();

    // Show status message
    switch (newState) {
    case EditState::CLEAN:
        // Don't show message for clean state (happens often)
        break;
    case EditState::DIRTY:
        statusBar()->showMessage("Unsaved changes", 3000);
        break;
    case EditState::SAVING:
        statusBar()->showMessage("Saving...", 1000);
        break;
    }
}

// ============================================================================
// PHASE 2: Inline Editor Integration
// ============================================================================

void MainWindow::onMovieEditorSaved()
{
    // Save to JSON after inline edit
    saveToJson();

    // Update window title (remove dirty indicator)
    updateWindowTitle();

    statusBar()->showMessage("Movie saved successfully", 3000);
}

void MainWindow::onSerieEditorSaved()
{
    saveToJson();
    updateWindowTitle();
    statusBar()->showMessage("Series saved successfully", 3000);
}

void MainWindow::onSeasonEditorSaved()
{
    saveToJson();
    updateWindowTitle();
    statusBar()->showMessage("Season saved successfully", 3000);
}

void MainWindow::onEpisodeEditorSaved()
{
    saveToJson();
    updateWindowTitle();
    statusBar()->showMessage("Episode saved successfully", 3000);
}

void MainWindow::onDeleteSeasonClicked()
{
    if (!currentSerie || !currentSeason) return;

    int seasonNum = currentSeason->getNumber();

    // Remove from serie
    currentSerie->removeSeason(seasonNum);

    // Clear selection
    currentSeason = nullptr;
    editorStack->setCurrentIndex(4);  // Placeholder

    refreshSerieTree();
    saveToJson();
    updateWindowTitle();

    statusBar()->showMessage("Season deleted successfully", 3000);
}

void MainWindow::onDeleteEpisodeClicked()
{
    if (!currentSerie || !currentSeason || !currentEpisode) return;

    int episodeNum = currentEpisode->getNumber();

    // Remove from season
    currentSeason->removeEpisode(episodeNum);

    // Clear selection
    currentEpisode = nullptr;
    editorStack->setCurrentIndex(4);  // Placeholder

    refreshSerieTree();
    saveToJson();
    updateWindowTitle();

    statusBar()->showMessage("Episode deleted successfully", 3000);
}


void MainWindow::setupKeyboardShortcuts()
{
    // Ctrl+S - Save current editor
    saveShortcut = new QShortcut(QKeySequence::Save, this);
    connect(saveShortcut, &QShortcut::activated, this, [this]() {
        if (currentEditorType == MOVIE_EDITOR && movieEditor->getSaveButton() &&
            movieEditor->getSaveButton()->isVisible()) {
            movieEditor->saveMedia();
        } else if (currentEditorType == SERIE_EDITOR && serieEditor->getSaveButton() &&
                   serieEditor->getSaveButton()->isVisible()) {
            serieEditor->saveMedia();
        } else if (currentEditorType == SEASON_EDITOR && seasonEditor->getSaveButton() &&
                   seasonEditor->getSaveButton()->isVisible()) {
            seasonEditor->saveMedia();
        } else if (currentEditorType == EPISODE_EDITOR && episodeEditor->getSaveButton() &&
                   episodeEditor->getSaveButton()->isVisible()) {
            episodeEditor->saveMedia();
        }
        statusBar()->showMessage("Ctrl+S - Save", 1000);
    });

    // Ctrl+Q - Quit
    quitShortcut = new QShortcut(QKeySequence::Quit, this);
    connect(quitShortcut, &QShortcut::activated, this, &MainWindow::close);

    // // Ctrl+F - Focus search
    // searchShortcut = new QShortcut(QKeySequence::Find, this);
    // connect(searchShortcut, &QShortcut::activated, this, [this]() {
    //     if (tabWidget->currentIndex() == 0) {
    //         movieSearchBox->setFocus();
    //         movieSearchBox->selectAll();
    //     } else {
    //         serieSearchBox->setFocus();
    //         serieSearchBox->selectAll();
    //     }
    //     statusBar()->showMessage("Ctrl+F - Search", 1000);
    // });

    // Ctrl+N - New item
    newItemShortcut = new QShortcut(QKeySequence::New, this);
    connect(newItemShortcut, &QShortcut::activated, this, [this]() {
        if (tabWidget->currentIndex() == 0) {
            onAddMovieClicked();
        } else {
            onAddSerieClicked();
        }
    });

    // Delete - Delete selected item
    deleteShortcut = new QShortcut(QKeySequence::Delete, this);
    connect(deleteShortcut, &QShortcut::activated, this, [this]() {
        if (tabWidget->currentIndex() == 0 && currentMovie) {
            onDeleteMovieClicked();
        } else if (currentEditorType == SERIE_EDITOR && currentSerie) {
            onDeleteSerieClicked();
        } else if (currentEditorType == SEASON_EDITOR && currentSeason) {
            onDeleteSeasonClicked();
        } else if (currentEditorType == EPISODE_EDITOR && currentEpisode) {
            onDeleteEpisodeClicked();
        }
    });

    // Escape - Cancel editing
    cancelShortcut = new QShortcut(QKeySequence(Qt::Key_Escape), this);
    connect(cancelShortcut, &QShortcut::activated, this, [this]() {
        if (currentEditorType == MOVIE_EDITOR) {
            movieEditor->cancelEdit();
        } else if (currentEditorType == SERIE_EDITOR) {
            serieEditor->cancelEdit();
        } else if (currentEditorType == SEASON_EDITOR) {
            seasonEditor->cancelEdit();
        } else if (currentEditorType == EPISODE_EDITOR) {
            episodeEditor->cancelEdit();
        }
    });

    qDebug() << "Phase 3: Keyboard shortcuts enabled";
    qDebug() << "  Ctrl+S: Save | Ctrl+Q: Quit | Ctrl+F: Search";
    qDebug() << "  Ctrl+N: New | Delete: Delete | Esc: Cancel";
}
