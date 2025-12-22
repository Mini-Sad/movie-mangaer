#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "movieeditdialog.h"
#include "serieeditdialog.h"
#include "jsonserializer.h"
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

    // Movie buttons (your existing buttons)
    QHBoxLayout* movieButtonLayout = new QHBoxLayout();
    editButton = new QPushButton("✏️ Edit", this);
    deleteButton = new QPushButton("🗑️ Delete", this);
    editButton->setStyleSheet("background-color: #1976d2; color: white; padding: 8px;");
    deleteButton->setStyleSheet("background-color: #d32f2f; color: white; padding: 8px;");
    editButton->setEnabled(false);
    deleteButton->setEnabled(false);
    movieButtonLayout->addStretch();
    movieButtonLayout->addWidget(editButton);
    movieButtonLayout->addWidget(deleteButton);
    movieLayout->addLayout(movieButtonLayout);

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
    editSerieButton = new QPushButton("✏️ Edit", this);
    deleteSerieButton = new QPushButton("🗑️ Delete", this);
    editSerieButton->setStyleSheet("background-color: #1976d2; color: white; padding: 8px;");
    deleteSerieButton->setStyleSheet("background-color: #d32f2f; color: white; padding: 8px;");
    editSerieButton->setEnabled(false);
    deleteSerieButton->setEnabled(false);
    serieButtonLayout->addStretch();
    serieButtonLayout->addWidget(editSerieButton);
    serieButtonLayout->addWidget(deleteSerieButton);
    serieLayout->addLayout(serieButtonLayout);

    tabWidget->addTab(serieTab, "📺 Series");

    // === DETAILS PANEL (shared between movies and series) ===
    QVBoxLayout* detailsLayout = new QVBoxLayout();

    QGroupBox* detailsGroup = new QGroupBox("Details", this);
    QFormLayout* formLayout = new QFormLayout();

    titleLabel = new QLabel("No selection", this);
    titleLabel->setStyleSheet("font-size: 16pt; font-weight: bold;");
    titleLabel->setWordWrap(true);
    titleLabel->setMaximumHeight(80);
    releaseDateLabel = new QLabel("-", this);
    ratingLabel = new QLabel("-", this);
    viewStateLabel = new QLabel("-", this);
    genresLabel = new QLabel("-", this);
    genresLabel->setWordWrap(true);
    commentLabel = new QLabel("-", this);
    commentLabel->setWordWrap(true);
    commentLabel->setStyleSheet("font-style: italic; color: #888;");
    actorsLabel = new QLabel("-", this);
    actorsLabel->setWordWrap(true);
    directorsLabel = new QLabel("-", this);
    directorsLabel->setWordWrap(true);

    formLayout->addRow("Title:", titleLabel);
    formLayout->addRow("Release:", releaseDateLabel);
    formLayout->addRow("Rating:", ratingLabel);
    formLayout->addRow("Status:", viewStateLabel);
    formLayout->addRow("Genres:", genresLabel);
    formLayout->addRow("Comment:", commentLabel);
    formLayout->addRow("Actors:", actorsLabel);
    formLayout->addRow("Directors:", directorsLabel);

    detailsGroup->setLayout(formLayout);
    detailsLayout->addWidget(detailsGroup);

    QGroupBox* descGroup = new QGroupBox("Description", this);
    QVBoxLayout* descLayout = new QVBoxLayout();
    descriptionTextEdit = new QTextEdit(this);
    descriptionTextEdit->setReadOnly(true);
    descLayout->addWidget(descriptionTextEdit);
    descGroup->setLayout(descLayout);
    detailsLayout->addWidget(descGroup);

    // Layout with splitter
    QSplitter* splitter = new QSplitter(Qt::Horizontal, this);

    QWidget* leftWidget = new QWidget();
    QVBoxLayout* leftLayout = new QVBoxLayout(leftWidget);
    leftLayout->addWidget(tabWidget);

    QWidget* rightWidget = new QWidget();
    rightWidget->setLayout(detailsLayout);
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
    connect(editButton, &QPushButton::clicked,
            this, &MainWindow::onEditMovieClicked);
    connect(deleteButton, &QPushButton::clicked,
            this, &MainWindow::onDeleteMovieClicked);

    // Serie signals (new)
    connect(serieTree, &QTreeWidget::currentItemChanged,
            this, &MainWindow::onSerieSelected);
    connect(serieTree, &QTreeWidget::itemDoubleClicked,
            this, &MainWindow::onEpisodeDoubleClicked);
    connect(serieSearchBox, &QLineEdit::textChanged,
            this, &MainWindow::onSerieSearchTextChanged);
    connect(addSerieButton, &QPushButton::clicked,
            this, &MainWindow::onAddSerieClicked);
    connect(editSerieButton, &QPushButton::clicked,
            this, &MainWindow::onEditSerieClicked);
    connect(deleteSerieButton, &QPushButton::clicked,
            this, &MainWindow::onDeleteSerieClicked);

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
                           "• Search and filtering");
    });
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

void MainWindow::onMovieSelected(QListWidgetItem *current, QListWidgetItem *previous) {
    Q_UNUSED(previous);

    if (!current) {
        clearDetailsPanel();
        editButton->setEnabled(false);
        deleteButton->setEnabled(false);
        return;
    }

    auto movie = getSelectedMovie();
    if (movie) {
        displayMovieDetails(movie);
        editButton->setEnabled(true);
        deleteButton->setEnabled(true);
    } else {
        clearDetailsPanel();
    }
}

void MainWindow::onSearchTextChanged(const QString &text) {
    Q_UNUSED(text);
    refreshMovieList();
}

void MainWindow::onAddMovieClicked() {
    MovieEditDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        auto movie = dialog.getMovie();
        mediaManager->getMovieManager()->addMovie(movie);
        QMessageBox::information(this, "Success", "Movie added successfully!");
    }
}

void MainWindow::onEditMovieClicked() {
    auto movie = getSelectedMovie();
    if (!movie) return;

    MovieEditDialog dialog(movie, this);
    if (dialog.exec() == QDialog::Accepted) {
        auto updatedMovie = dialog.getMovie();

        // Update all properties
        movie->setName(updatedMovie->getName());
        movie->setReleaseDate(updatedMovie->getReleaseDate());
        movie->setDescription(updatedMovie->getDescription());
        movie->setComment(updatedMovie->getComment());
        movie->setViewState(updatedMovie->getViewState());

        if (updatedMovie->getRating().has_value()) {
            movie->setRating(updatedMovie->getRating().value());
        } else {
            movie->removeRating();
        }

        // Update genres
        std::vector<Genre> oldGenres(movie->getGenres().begin(), movie->getGenres().end());
        for (auto genre : oldGenres) {
            movie->removeGenre(genre);
        }
        for (auto genre : updatedMovie->getGenres()) {
            movie->addGenre(genre);
        }

        emit mediaManager->getMovieManager()->dataChanged();
        displayMovieDetails(movie);
        refreshMovieList();
        saveToJson();

        QMessageBox::information(this, "Success", "Movie updated!");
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


void MainWindow::displayMovieDetails(std::shared_ptr<Movie> movie) {
    if (!movie) return;

    titleLabel->setText(QString::fromStdString(movie->getName()));

    auto date = movie->getReleaseDate();
    releaseDateLabel->setText(QString("%1-%2-%3")
                                  .arg(static_cast<int>(date.year()))
                                  .arg(static_cast<unsigned>(date.month()), 2, 10, QChar('0'))
                                  .arg(static_cast<unsigned>(date.day()), 2, 10, QChar('0')));

    if (movie->getRating().has_value()) {
        int rating = movie->getRating().value();
        ratingLabel->setText(QString("⭐ %1/10").arg(rating));
    } else {
        ratingLabel->setText("Not rated");
    }


    viewStateLabel->setText(getViewStateText(movie->getViewState()));

    // Complete genre map
    QStringList genreNames;
    QMap<Genre, QString> genreMap = {
        {Genre::ACTION, "Action"}, {Genre::ADVENTURE, "Adventure"},
        {Genre::ANIMATION, "Animation"}, {Genre::COMEDY, "Comedy"},
        {Genre::CRIME, "Crime"}, {Genre::DOCUMENTARY, "Documentary"},
        {Genre::DRAMA, "Drama"}, {Genre::FAMILY, "Family"},
        {Genre::FANTASY, "Fantasy"}, {Genre::HISTORY, "History"},
        {Genre::HORROR, "Horror"}, {Genre::MUSICAL, "Musical"},
        {Genre::MYSTERY, "Mystery"}, {Genre::ROMANCE, "Romance"},
        {Genre::SCIFI, "Sci-Fi"}, {Genre::TV_MOVIE, "TV Movie"},
        {Genre::THRILLER, "Thriller"}, {Genre::WAR, "War"},
        {Genre::WESTERN, "Western"}
    };

    for (auto genre : movie->getGenres()) {
        if (genreMap.contains(genre)) {
            genreNames << genreMap[genre];
        }
    }
    genresLabel->setText(genreNames.join(", "));

    commentLabel->setText(QString::fromStdString(movie->getComment()));

    QStringList actors;
    for (const auto& actor : movie->getActors()) {
        actors << QString::fromStdString(actor->getFullName());
    }
    actorsLabel->setText(actors.isEmpty() ? "None" : actors.join(", "));

    QStringList directors;
    for (const auto& director : movie->getDirectors()) {
        directors << QString::fromStdString(director->getFullName());
    }
    directorsLabel->setText(directors.isEmpty() ? "None" : directors.join(", "));

    descriptionTextEdit->setText(QString::fromStdString(movie->getDescription()));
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

void MainWindow::onSerieSelected() {
    QTreeWidgetItem* item = serieTree->currentItem();
    if (!item) {
        clearDetailsPanel();
        editSerieButton->setEnabled(false);
        deleteSerieButton->setEnabled(false);
        return;
    }

    QString type = item->data(0, Qt::UserRole + 1).toString();
    auto serie = getSelectedSerie();

    if (!serie) return;

    if (type == "SERIE") {
        displaySerieDetails(serie);
        editSerieButton->setEnabled(true);
        deleteSerieButton->setEnabled(true);
    } else if (type == "SEASON") {
        int seasonNum = item->data(0, Qt::UserRole + 2).toInt();
        Season* season = serie->getSeason(seasonNum);
        if (season) {
            displaySeasonDetails(serie, season);
        }
        editSerieButton->setEnabled(false);
        deleteSerieButton->setEnabled(false);
    } else if (type == "EPISODE") {
        int seasonNum = item->data(0, Qt::UserRole + 2).toInt();
        int epNum = item->data(0, Qt::UserRole + 3).toInt();
        Season* season = serie->getSeason(seasonNum);
        if (season) {
            Episode* episode = season->getEpisode(epNum);
            if (episode) {
                displayEpisodeDetails(serie, season, episode);
            }
        }
        editSerieButton->setEnabled(false);
        deleteSerieButton->setEnabled(false);
    }
}

void MainWindow::onSerieSearchTextChanged() {
    refreshSerieTree();
}

void MainWindow::onAddSerieClicked() {
    SerieEditDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        auto newSerie = dialog.getSerie();
        mediaManager->getSerieManager()->addSerie(newSerie);
        refreshSerieTree();
        QMessageBox::information(this, "Success", "Series added successfully!");
    }
}

void MainWindow::onEditSerieClicked()
{
    auto serie = getSelectedSerie();
    if (!serie) return;

    SerieEditDialog dialog(serie, this);

    if (dialog.exec() == QDialog::Accepted) {
        auto modifiedSerie = dialog.getSerie();

        // Copy all modified data back to original serie
        serie->setName(modifiedSerie->getName());
        serie->setReleaseDate(modifiedSerie->getReleaseDate());
        serie->setDescription(modifiedSerie->getDescription());
        serie->setComment(modifiedSerie->getComment());
        serie->setViewState(modifiedSerie->getViewState());

        if (modifiedSerie->getRating().has_value()) {
            serie->setRating(modifiedSerie->getRating().value());
        } else {
            serie->removeRating();
        }

        // Update genres
        for (auto genre : serie->getGenres()) {
            serie->removeGenre(genre);
        }
        for (auto genre : modifiedSerie->getGenres()) {
            serie->addGenre(genre);
        }

        // Update seasons - remove all and add modified ones
        while (!serie->getSeasons().empty()) {
            serie->removeSeason(serie->getSeasons()[0].getNumber());
        }
        for (const auto& season : modifiedSerie->getSeasons()) {
            serie->addSeason(season);
        }

        refreshSerieTree();
        displaySerieDetails(serie);
        saveToJson();

        QMessageBox::information(this, "Success", "Series updated!");
    }
}




void MainWindow::onDeleteSerieClicked() {
    auto serie = getSelectedSerie();
    if (!serie) return;

    QString name = QString::fromStdString(serie->getName());
    auto reply = QMessageBox::question(this, "Delete Series",
                                       QString("Delete '%1' and all its seasons/episodes?").arg(name),
                                       QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        auto allSeries = mediaManager->getSerieManager()->getAllSeries();
        for (size_t i = 0; i < allSeries.size(); ++i) {
            if (allSeries[i] == serie) {
                if (mediaManager->getSerieManager()->removeSerie(static_cast<int>(i))) {
                    clearDetailsPanel();
                    QMessageBox::information(this, "Success", "Series deleted!");
                }
                return;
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

void MainWindow::displaySerieDetails(std::shared_ptr<Serie> serie) {
    if (!serie) return;

    titleLabel->setText(QString::fromStdString(serie->getName()));

    auto date = serie->getReleaseDate();
    releaseDateLabel->setText(QString("%1-%2-%3")
                                  .arg(static_cast<int>(date.year()))
                                  .arg(static_cast<unsigned>(date.month()), 2, 10, QChar('0'))
                                  .arg(static_cast<unsigned>(date.day()), 2, 10, QChar('0')));

    if (serie->getRating().has_value()) {
        ratingLabel->setText(QString("⭐ %1/10").arg(serie->getRating().value()));
    } else {
        ratingLabel->setText("Not rated");
    }

    int watched = serie->getTotalWatchedEpisodes();
    int total = serie->getTotalEpisodeCount();
    int percent = static_cast<int>(serie->getOverallProgress() * 100);
    viewStateLabel->setText(QString("%1 (%2 seasons) - %3/%4 episodes watched (%5%)")
                                .arg(getViewStateText(serie->getViewState()))
                                .arg(serie->getSeasonCount())
                                .arg(watched)
                                .arg(total)
                                .arg(percent));

    // Genres (complete map - same as movies)
    QStringList genreNames;
    QMap<Genre, QString> genreMap = {
        {Genre::ACTION, "Action"}, {Genre::ADVENTURE, "Adventure"},
        {Genre::ANIMATION, "Animation"}, {Genre::COMEDY, "Comedy"},
        {Genre::CRIME, "Crime"}, {Genre::DOCUMENTARY, "Documentary"},
        {Genre::DRAMA, "Drama"}, {Genre::FAMILY, "Family"},
        {Genre::FANTASY, "Fantasy"}, {Genre::HISTORY, "History"},
        {Genre::HORROR, "Horror"}, {Genre::MUSICAL, "Musical"},
        {Genre::MYSTERY, "Mystery"}, {Genre::ROMANCE, "Romance"},
        {Genre::SCIFI, "Sci-Fi"}, {Genre::TV_MOVIE, "TV Movie"},
        {Genre::THRILLER, "Thriller"}, {Genre::WAR, "War"},
        {Genre::WESTERN, "Western"}
    };

    for (auto genre : serie->getGenres()) {
        if (genreMap.contains(genre)) {
            genreNames << genreMap[genre];
        }
    }
    genresLabel->setText(genreNames.join(", "));

    commentLabel->setText(QString::fromStdString(serie->getComment()));

    QStringList actors;
    for (const auto& actor : serie->getAllActors()) {
        actors << QString::fromStdString(actor->getFullName());
    }
    actorsLabel->setText(actors.isEmpty() ? "None" : actors.join(", "));

    QStringList directors;
    for (const auto& director : serie->getAllDirectors()) {
        directors << QString::fromStdString(director->getFullName());
    }
    directorsLabel->setText(directors.isEmpty() ? "None" : directors.join(", "));

    descriptionTextEdit->setText(QString::fromStdString(serie->getDescription()));
}

void MainWindow::displaySeasonDetails(std::shared_ptr<Serie> serie, Season* season) {
    if (!serie || !season) return;

    titleLabel->setText(QString("%1 - Season %2")
                            .arg(QString::fromStdString(serie->getName()))
                            .arg(season->getNumber()));

    auto date = season->getReleaseDate();
    releaseDateLabel->setText(QString("%1-%2-%3")
                                  .arg(static_cast<int>(date.year()))
                                  .arg(static_cast<unsigned>(date.month()), 2, 10, QChar('0'))
                                  .arg(static_cast<unsigned>(date.day()), 2, 10, QChar('0')));

    if (season->getRating().has_value()) {
        ratingLabel->setText(QString("⭐ %1/10").arg(season->getRating().value()));
    } else {
        ratingLabel->setText("Not rated");
    }

    // CHANGED: Show progress in status
    int watched = season->getWatchedCount();
    int total = season->getEpisodeCount();
    int percent = static_cast<int>(season->getProgress() * 100);

    viewStateLabel->setText(QString("%1 episodes - %2/%3 watched (%4%)")
                                .arg(total)
                                .arg(watched)
                                .arg(total)
                                .arg(percent));

    genresLabel->setText("-");
    commentLabel->setText(QString::fromStdString(season->getComment()));
    actorsLabel->setText("-");
    directorsLabel->setText("-");
    descriptionTextEdit->setText(QString::fromStdString(season->getDescription()));
}

void MainWindow::displayEpisodeDetails(std::shared_ptr<Serie> serie, Season* season, Episode* episode) {
    if (!serie || !season || !episode) return;

    titleLabel->setText(QString("%1 - S%2E%3: %4")
                            .arg(QString::fromStdString(serie->getName()))
                            .arg(season->getNumber(), 2, 10, QChar('0'))
                            .arg(episode->getNumber(), 2, 10, QChar('0'))
                            .arg(QString::fromStdString(episode->getName())));

    auto date = episode->getReleaseDate();
    releaseDateLabel->setText(QString("%1-%2-%3")
                                  .arg(static_cast<int>(date.year()))
                                  .arg(static_cast<unsigned>(date.month()), 2, 10, QChar('0'))
                                  .arg(static_cast<unsigned>(date.day()), 2, 10, QChar('0')));

    if (episode->getRating().has_value()) {
        ratingLabel->setText(QString("⭐ %1/10").arg(episode->getRating().value()));
    } else {
        ratingLabel->setText("Not rated");
    }

    viewStateLabel->setText(getViewStateText(episode->getViewState()));
    genresLabel->setText("-");
    commentLabel->setText(QString::fromStdString(episode->getComment()));

    QStringList actors;
    for (const auto& actor : episode->getActors()) {
        actors << QString::fromStdString(actor->getFullName());
    }
    actorsLabel->setText(actors.isEmpty() ? "None" : actors.join(", "));

    QStringList directors;
    for (const auto& director : episode->getDirectors()) {
        directors << QString::fromStdString(director->getFullName());
    }
    directorsLabel->setText(directors.isEmpty() ? "None" : directors.join(", "));

    descriptionTextEdit->setText(QString::fromStdString(episode->getDescription()));
}


// === SHARED METHODS ===

void MainWindow::clearDetailsPanel() {
    titleLabel->setText("No selection");
    releaseDateLabel->setText("-");
    ratingLabel->setText("-");
    viewStateLabel->setText("-");
    genresLabel->setText("-");
    commentLabel->setText("-");
    actorsLabel->setText("-");
    directorsLabel->setText("-");
    descriptionTextEdit->clear();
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
