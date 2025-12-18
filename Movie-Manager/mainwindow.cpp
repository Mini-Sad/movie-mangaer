#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QSplitter>
#include <QGroupBox>
#include <QFormLayout>
#include <QMessageBox>
#include <QDebug>
#include <QDir>
#include <QStandardPaths>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , movieManager(new MovieManager(this))
{
    ui->setupUi(this);
    setWindowTitle("Movie Manager - Qt Application");
    resize(1000, 600);

    // CONNECT SIGNALS FIRST (before loading data)
    connect(movieManager, &MovieManager::movieAdded,
            this, &MainWindow::refreshMovieList);
    connect(movieManager, &MovieManager::movieRemoved,
            this, &MainWindow::refreshMovieList);
    connect(movieManager, &MovieManager::dataChanged,
            this, &MainWindow::refreshMovieList);
    connect(movieManager, &MovieManager::dataChanged,
            this, &MainWindow::saveToJson);

    setupUI();
    loadFromJson();
    refreshMovieList();
}


MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupUI()
{
    // Create central widget
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // Main horizontal layout
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

    // ===== LEFT PANEL: Movie List =====
    QVBoxLayout *leftLayout = new QVBoxLayout();

    // Toolbar
    QHBoxLayout *toolbarLayout = new QHBoxLayout();
    addMovieButton = new QPushButton("+ Add Movie", this);
    addMovieButton->setStyleSheet("font-weight: bold; padding: 5px;");
    searchLineEdit = new QLineEdit(this);
    searchLineEdit->setPlaceholderText("Search movies...");

    toolbarLayout->addWidget(addMovieButton);
    toolbarLayout->addWidget(searchLineEdit);
    leftLayout->addLayout(toolbarLayout);

    // Movie list
    movieListWidget = new QListWidget(this);
    movieListWidget->setAlternatingRowColors(true);
    leftLayout->addWidget(movieListWidget);

    // ===== RIGHT PANEL: Details =====
    QVBoxLayout *rightLayout = new QVBoxLayout();

    // Details group
    QGroupBox *detailsGroup = new QGroupBox("Movie Details", this);
    QFormLayout *formLayout = new QFormLayout();

    titleLabel = new QLabel("(No movie selected)", this);
    titleLabel->setStyleSheet("font-size: 16pt; font-weight: bold;");

    releaseDateLabel = new QLabel("-", this);
    ratingLabel = new QLabel("-", this);
    viewStateLabel = new QLabel("-", this);
    genresLabel = new QLabel("-", this);
    genresLabel->setWordWrap(true);

    // for genres fix
    commentLabel = new QLabel("-", this);  // 'this' should match other labels
    commentLabel->setWordWrap(true);
    commentLabel->setStyleSheet("font-style: italic; color: #888888;");

    actorsLabel = new QLabel("-", this);
    actorsLabel->setWordWrap(true);

    directorsLabel = new QLabel("-", this);
    directorsLabel->setWordWrap(true);

    formLayout->addRow("Title:", titleLabel);
    formLayout->addRow("Release Date:", releaseDateLabel);
    formLayout->addRow("Rating:", ratingLabel);
    formLayout->addRow("View State:", viewStateLabel);
    formLayout->addRow("Genres:", genresLabel);
    formLayout->addRow("My Comment:", commentLabel);
    formLayout->addRow("Actors:", actorsLabel);
    formLayout->addRow("Directors:", directorsLabel);

    detailsGroup->setLayout(formLayout);
    rightLayout->addWidget(detailsGroup);

    // Description
    QGroupBox *descGroup = new QGroupBox("Description", this);
    QVBoxLayout *descLayout = new QVBoxLayout();
    descriptionTextEdit = new QTextEdit(this);
    descriptionTextEdit->setReadOnly(true);
    descLayout->addWidget(descriptionTextEdit);
    descGroup->setLayout(descLayout);
    rightLayout->addWidget(descGroup);

    // Action buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    editButton = new QPushButton("Edit Movie", this);
    editButton->setStyleSheet("background-color: #1976d2; color: white; padding: 8px;");
    editButton->setEnabled(false);

    deleteButton = new QPushButton("Delete Movie", this);
    deleteButton->setStyleSheet("background-color: #d32f2f; color: white; padding: 8px;");
    deleteButton->setEnabled(false);

    buttonLayout->addStretch();
    buttonLayout->addWidget(editButton);
    buttonLayout->addWidget(deleteButton);
    rightLayout->addLayout(buttonLayout);

    // ===== Combine panels with splitter =====
    QSplitter *splitter = new QSplitter(Qt::Horizontal, this);

    QWidget *leftWidget = new QWidget();
    leftWidget->setLayout(leftLayout);

    QWidget *rightWidget = new QWidget();
    rightWidget->setLayout(rightLayout);

    splitter->addWidget(leftWidget);
    splitter->addWidget(rightWidget);
    splitter->setStretchFactor(0, 1); // Left panel: 1 part
    splitter->setStretchFactor(1, 2); // Right panel: 2 parts

    mainLayout->addWidget(splitter);

    // ===== Connect signals =====
    connect(movieListWidget, &QListWidget::currentItemChanged,
            this, &MainWindow::onMovieSelected);

    connect(searchLineEdit, &QLineEdit::textChanged,
            this, &MainWindow::onSearchTextChanged);

    connect(addMovieButton, &QPushButton::clicked,
            this, &MainWindow::onAddMovieClicked);

    connect(deleteButton, &QPushButton::clicked,
            this, &MainWindow::onDeleteMovieClicked);

    connect(editButton, &QPushButton::clicked,
            this, &MainWindow::onEditMovieClicked);
}

void MainWindow::createSampleData()
{
    using namespace std::chrono;

    // Create persons
    auto nolan = std::make_shared<Person>("Christopher", "Nolan");
    auto dicaprio = std::make_shared<Person>("Leonardo", "DiCaprio");
    auto bale = std::make_shared<Person>("Christian", "Bale");
    auto hardy = std::make_shared<Person>("Tom", "Hardy");
    auto caine = std::make_shared<Person>("Michael", "Caine");

    // Movie 1: Inception
    auto inception = std::make_shared<Movie>("Inception", year{2010}/July/16);
    inception->setDescription("A skilled thief is given a chance at redemption if he can successfully perform inception: planting an idea in someone's mind.");
    inception->addGenre(Genre::SCIFI);
    inception->addGenre(Genre::THRILLER);
    inception->addGenre(Genre::ACTION);
    inception->setRating(9);
    inception->setViewState(ViewState::WATCHED);
    inception->addDirector(nolan);
    inception->addActor(dicaprio);
    inception->addActor(caine);
    inception->addActor(hardy);

    // Movie 2: The Dark Knight
    auto darkKnight = std::make_shared<Movie>("The Dark Knight", year{2008}/July/18);
    darkKnight->setDescription("When the menace known as the Joker wreaks havoc on Gotham, Batman must accept one of the greatest psychological tests.");
    darkKnight->addGenre(Genre::ACTION);
    darkKnight->addGenre(Genre::CRIME);
    darkKnight->addGenre(Genre::THRILLER);
    darkKnight->setRating(10);
    darkKnight->setViewState(ViewState::WATCHED);
    darkKnight->addDirector(nolan);
    darkKnight->addActor(bale);
    darkKnight->addActor(caine);

    // Movie 3: Dunkirk
    auto dunkirk = std::make_shared<Movie>("Dunkirk", year{2017}/July/21);
    dunkirk->setDescription("Allied soldiers from Belgium, the British Commonwealth and Empire, and France are surrounded by the German Army during WWII.");
    dunkirk->addGenre(Genre::WAR);
    dunkirk->addGenre(Genre::HISTORY);
    dunkirk->addGenre(Genre::THRILLER);
    dunkirk->setRating(8);
    dunkirk->setViewState(ViewState::TO_WATCH);
    dunkirk->addDirector(nolan);
    dunkirk->addActor(hardy);

    // Movie 4: Interstellar
    auto interstellar = std::make_shared<Movie>("Interstellar", year{2014}/November/7);
    interstellar->setDescription("A team of explorers travel through a wormhole in space in an attempt to ensure humanity's survival.");
    interstellar->addGenre(Genre::SCIFI);
    interstellar->addGenre(Genre::ADVENTURE);
    interstellar->addGenre(Genre::DRAMA);
    interstellar->setRating(9);
    interstellar->setViewState(ViewState::WATCHED);
    interstellar->addDirector(nolan);
    interstellar->addActor(caine);

    // Add to manager
    movieManager->addMovie(inception);
    movieManager->addMovie(darkKnight);
    movieManager->addMovie(dunkirk);
    movieManager->addMovie(interstellar);
}

void MainWindow::refreshMovieList()
{
    movieListWidget->clear();

    QString searchQuery = searchLineEdit->text();
    std::vector<std::shared_ptr<Movie>> moviesToDisplay;

    if (searchQuery.isEmpty()) {
        moviesToDisplay = movieManager->getAllMovies();
    } else {
        moviesToDisplay = movieManager->searchByTitle(searchQuery);
    }

    for (const auto& movie : moviesToDisplay) {
        QString displayText = QString::fromStdString(movie->getName());

        // Add rating indicator
        if (movie->getRating().has_value()) {
            displayText += QString(" ⭐ %1/10").arg(movie->getRating().value());
        }

        QListWidgetItem *item = new QListWidgetItem(displayText);
        item->setData(Qt::UserRole, QVariant::fromValue(
                                        reinterpret_cast<quintptr>(movie.get()))); // Store raw pointer as ID
        movieListWidget->addItem(item);
    }

    // Show count
    setWindowTitle(QString("Movie Manager - %1 movies").arg(moviesToDisplay.size()));
}

void MainWindow::onMovieSelected(QListWidgetItem *current, QListWidgetItem *previous)
{
    Q_UNUSED(previous);

    if (!current) {
        clearDetailsPanel();
        return;
    }

    auto movie = getSelectedMovie();
    if (movie) {
        displayMovieDetails(movie);
        deleteButton->setEnabled(true);
        editButton->setEnabled(true);
    } else {
        clearDetailsPanel();
    }
}


void MainWindow::onSearchTextChanged(const QString &text)
{
    Q_UNUSED(text);
    refreshMovieList();
}

void MainWindow::onAddMovieClicked()
{
    MovieEditDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        auto movie = dialog.getMovie();
        movieManager->addMovie(movie);
        QMessageBox::information(this, "Success", "Movie added successfully!");
    }
}


void MainWindow::onDeleteMovieClicked()
{
    auto movie = getSelectedMovie();
    if (!movie) {
        return;
    }

    // Confirm deletion
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Delete Movie",
                                  QString("Are you sure you want to delete '%1'?")
                                      .arg(QString::fromStdString(movie->getName())),
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        // Find index
        int index = movieListWidget->currentRow();
        if (movieManager->removeMovie(index)) {
            QMessageBox::information(this, "Success", "Movie deleted!");
            clearDetailsPanel();
        }
    }
}

void MainWindow::displayMovieDetails(std::shared_ptr<Movie> movie)
{
    if (!movie) {
        clearDetailsPanel();
        return;
    }

    // Title
    titleLabel->setText(QString::fromStdString(movie->getName()));

    // Release date
    auto date = movie->getReleaseDate();
    releaseDateLabel->setText(QString("%1-%2-%3")
                                  .arg(static_cast<int>(date.year()))
                                  .arg(static_cast<unsigned>(date.month()), 2, 10, QChar('0'))
                                  .arg(static_cast<unsigned>(date.day()), 2, 10, QChar('0')));

    // Rating
    if (movie->getRating().has_value()) {
        int rating = movie->getRating().value();
        QString stars = QString("⭐").repeated(rating / 2);
        ratingLabel->setText(QString("%1 %2/10").arg(stars).arg(rating));
    } else {
        ratingLabel->setText("Not rated");
    }

    // View state
    switch (movie->getViewState()) {
    case ViewState::WATCHED:
        viewStateLabel->setText("✅ Watched");
        break;
    case ViewState::TO_WATCH:
        viewStateLabel->setText("📋 To Watch");
        break;
    case ViewState::WATCHING:
        viewStateLabel->setText("▶️ Watching");
        break;
    default:
        viewStateLabel->setText("None");
    }

    // Genres - COMPLETE MAP
    QStringList genreNames;
    QMap<Genre, QString> genreMap;
    genreMap[Genre::ACTION] = "Action";
    genreMap[Genre::ADVENTURE] = "Adventure";
    genreMap[Genre::ANIMATION] = "Animation";
    genreMap[Genre::COMEDY] = "Comedy";
    genreMap[Genre::CRIME] = "Crime";
    genreMap[Genre::DOCUMENTARY] = "Documentary";
    genreMap[Genre::DRAMA] = "Drama";
    genreMap[Genre::FAMILY] = "Family";
    genreMap[Genre::FANTASY] = "Fantasy";
    genreMap[Genre::HISTORY] = "History";
    genreMap[Genre::HORROR] = "Horror";
    genreMap[Genre::MUSICAL] = "Musical";
    genreMap[Genre::MYSTERY] = "Mystery";
    genreMap[Genre::ROMANCE] = "Romance";
    genreMap[Genre::SCIFI] = "Sci-Fi";
    genreMap[Genre::TV_MOVIE] = "TV Movie";
    genreMap[Genre::THRILLER] = "Thriller";
    genreMap[Genre::WAR] = "War";
    genreMap[Genre::WESTERN] = "Western";

    for (auto genre : movie->getGenres()) {
        if (genreMap.contains(genre)) {
            genreNames << genreMap[genre];
        }
    }
    genresLabel->setText(genreNames.join(", "));

    // Personal comment
    QString comment = QString::fromStdString(movie->getComment());
    if (comment.isEmpty()) {
        commentLabel->setText("(No comment)");
        commentLabel->setStyleSheet("font-style: italic; color: #666666;");
    } else {
        commentLabel->setText(comment);
        commentLabel->setStyleSheet("font-style: italic; color: #aaaaaa;");
    }

    // Actors
    QStringList actorNames;
    for (const auto& actor : movie->getActors()) {
        actorNames << QString::fromStdString(actor->getFullName());
    }
    actorsLabel->setText(actorNames.isEmpty() ? "None" : actorNames.join(", "));

    // Directors
    QStringList directorNames;
    for (const auto& director : movie->getDirectors()) {
        directorNames << QString::fromStdString(director->getFullName());
    }
    directorsLabel->setText(directorNames.isEmpty() ? "None" : directorNames.join(", "));

    // Description
    descriptionTextEdit->setText(QString::fromStdString(movie->getDescription()));
}

void MainWindow::clearDetailsPanel()
{
    titleLabel->setText("(No movie selected)");
    releaseDateLabel->setText("-");
    ratingLabel->setText("-");
    viewStateLabel->setText("-");
    genresLabel->setText("-");
    actorsLabel->setText("-");
    directorsLabel->setText("-");
    descriptionTextEdit->clear();
    deleteButton->setEnabled(false);
    editButton->setEnabled(false);
}

std::shared_ptr<Movie> MainWindow::getSelectedMovie() const
{
    QListWidgetItem *current = movieListWidget->currentItem();
    if (!current) {
        return nullptr;
    }

    // Get raw pointer stored in item data
    quintptr ptr = current->data(Qt::UserRole).value<quintptr>();
    Movie* rawPtr = reinterpret_cast<Movie*>(ptr);

    // Find in manager (safer than using raw pointer directly)
    for (const auto& movie : movieManager->getAllMovies()) {
        if (movie.get() == rawPtr) {
            return movie;
        }
    }

    return nullptr;
}

void MainWindow::onEditMovieClicked()
{
    auto movie = getSelectedMovie();
    if (!movie) return;

    MovieEditDialog dialog(movie, this);
    if (dialog.exec() == QDialog::Accepted) {
        auto updatedMovie = dialog.getMovie();

        // Update basic properties
        movie->setName(updatedMovie->getName());
        movie->setReleaseDate(updatedMovie->getReleaseDate());
        movie->setDescription(updatedMovie->getDescription());
        movie->setComment(updatedMovie->getComment());
        movie->setViewState(updatedMovie->getViewState());

        // Update rating
        if (updatedMovie->getRating().has_value()) {
            movie->setRating(updatedMovie->getRating().value());
        } else {
            movie->removeRating();
        }

        // Clear genres properly
        std::vector<Genre> oldGenres(movie->getGenres().begin(), movie->getGenres().end());
        for (auto genre : oldGenres) {
            movie->removeGenre(genre);
        }

        // Add new genres
        for (auto genre : updatedMovie->getGenres()) {
            movie->addGenre(genre);
        }

        // Trigger UI update and save
        displayMovieDetails(movie);
        refreshMovieList();
        saveToJson();  // Direct call - no emit needed

        QMessageBox::information(this, "Success", "Movie updated!");
    }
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

void MainWindow::saveToJson()
{
    QString filePath = getSaveFilePath();
    bool success = JsonSerializer::saveMovies(movieManager->getAllMovies(), filePath);

    if (success) {
        statusBar()->showMessage("Movies saved", 2000);
    } else {
        statusBar()->showMessage("Failed to save movies", 3000);
    }
}

void MainWindow::loadFromJson()
{
    QString filePath = getSaveFilePath();
    auto movies = JsonSerializer::loadMovies(filePath);

    // CRITICAL: Disconnect auto-save during bulk load to avoid spam
    disconnect(movieManager, &MovieManager::dataChanged,
               this, &MainWindow::saveToJson);

    if (movies.empty()) {
        // qDebug() << "No save file found, creating sample data";
        createSampleData();
        saveToJson(); // Only save once after creating all samples
    } else {
        // Load all movies without triggering saves
        for (const auto& movie : movies) {
            movieManager->addMovie(movie);
        }
        statusBar()->showMessage(QString("Loaded %1 movies").arg(movies.size()), 3000);
    }

    // Reconnect auto-save AFTER load completes
    connect(movieManager, &MovieManager::dataChanged,
            this, &MainWindow::saveToJson);
}

