#include "movieeditdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QGridLayout>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QInputDialog>
#include <QLabel>

MovieEditDialog::MovieEditDialog(QWidget *parent)
    : QDialog(parent), editMode(false), originalMovie(nullptr)
{
    setWindowTitle("Add New Movie");
    resize(600, 700);
    setupUI();
}

MovieEditDialog::MovieEditDialog(std::shared_ptr<Movie> movie, QWidget *parent)
    : QDialog(parent), editMode(true), originalMovie(movie)
{
    setWindowTitle("Edit Movie");
    resize(600, 700);
    setupUI();
    loadMovieData();
}

void MovieEditDialog::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // ===== Basic Information =====
    QGroupBox *basicGroup = new QGroupBox("Basic Information", this);
    QFormLayout *basicForm = new QFormLayout();
    
    titleEdit = new QLineEdit(this);
    titleEdit->setPlaceholderText("Enter movie title...");
    
    dateEdit = new QDateEdit(QDate::currentDate(), this);
    dateEdit->setCalendarPopup(true);
    dateEdit->setDisplayFormat("yyyy-MM-dd");
    
    ratingSpinBox = new QSpinBox(this);
    ratingSpinBox->setRange(0, 10);
    ratingSpinBox->setSpecialValueText("Not rated");
    ratingSpinBox->setSuffix(" / 10");
    
    viewStateCombo = new QComboBox(this);
    viewStateCombo->addItem("None", static_cast<int>(ViewState::NONE));
    viewStateCombo->addItem("To Watch", static_cast<int>(ViewState::TO_WATCH));
    viewStateCombo->addItem("Watching", static_cast<int>(ViewState::WATCHING));
    viewStateCombo->addItem("Watched", static_cast<int>(ViewState::WATCHED));
    viewStateCombo->addItem("To Rewatch", static_cast<int>(ViewState::TO_REWATCH));
    viewStateCombo->addItem("Paused", static_cast<int>(ViewState::PAUSED));
    
    basicForm->addRow("Title:", titleEdit);
    basicForm->addRow("Release Date:", dateEdit);
    basicForm->addRow("Rating:", ratingSpinBox);
    basicForm->addRow("View State:", viewStateCombo);
    
    basicGroup->setLayout(basicForm);
    mainLayout->addWidget(basicGroup);
    
    // ===== Genres =====
    QGroupBox *genreGroup = new QGroupBox("Genres", this);
    QGridLayout *genreGrid = new QGridLayout();
    
    // Create checkboxes for all genres
    int row = 0, col = 0;
    auto genres = std::vector<std::pair<Genre, QString>>{
        {Genre::ACTION, "Action"}, {Genre::ADVENTURE, "Adventure"},
        {Genre::ANIMATION, "Animation"}, {Genre::COMEDY, "Comedy"},
        {Genre::CRIME, "Crime"}, {Genre::DOCUMENTARY, "Documentary"},
        {Genre::DRAMA, "Drama"}, {Genre::FAMILY, "Family"},
        {Genre::FANTASY, "Fantasy"}, {Genre::HISTORY, "History"},
        {Genre::HORROR, "Horror"}, {Genre::MUSICAL, "Musical"},
        {Genre::MYSTERY, "Mystery"}, {Genre::ROMANCE, "Romance"},
        {Genre::SCIFI, "Sci-Fi"}, {Genre::THRILLER, "Thriller"},
        {Genre::WAR, "War"}, {Genre::WESTERN, "Western"}
    };
    
    for (const auto& [genre, name] : genres) {
        QCheckBox *cb = new QCheckBox(name, this);
        genreCheckboxes[genre] = cb;
        genreGrid->addWidget(cb, row, col);
        
        col++;
        if (col >= 3) { // 3 columns
            col = 0;
            row++;
        }
    }
    
    genreGroup->setLayout(genreGrid);
    mainLayout->addWidget(genreGroup);
    
    // ===== Cast & Crew =====
    QHBoxLayout *castLayout = new QHBoxLayout();
    
    // Actors
    QGroupBox *actorsGroup = new QGroupBox("Actors", this);
    QVBoxLayout *actorsLayout = new QVBoxLayout();
    actorsList = new QListWidget(this);
    actorsList->setMaximumHeight(100);
    
    QHBoxLayout *actorButtons = new QHBoxLayout();
    QPushButton *addActorBtn = new QPushButton("+ Add", this);
    QPushButton *removeActorBtn = new QPushButton("- Remove", this);
    actorButtons->addWidget(addActorBtn);
    actorButtons->addWidget(removeActorBtn);
    
    actorsLayout->addWidget(actorsList);
    actorsLayout->addLayout(actorButtons);
    actorsGroup->setLayout(actorsLayout);
    
    // Directors
    QGroupBox *directorsGroup = new QGroupBox("Directors", this);
    QVBoxLayout *directorsLayout = new QVBoxLayout();
    directorsList = new QListWidget(this);
    directorsList->setMaximumHeight(100);
    
    QHBoxLayout *directorButtons = new QHBoxLayout();
    QPushButton *addDirectorBtn = new QPushButton("+ Add", this);
    QPushButton *removeDirectorBtn = new QPushButton("- Remove", this);
    directorButtons->addWidget(addDirectorBtn);
    directorButtons->addWidget(removeDirectorBtn);
    
    directorsLayout->addWidget(directorsList);
    directorsLayout->addLayout(directorButtons);
    directorsGroup->setLayout(directorsLayout);
    
    castLayout->addWidget(actorsGroup);
    castLayout->addWidget(directorsGroup);
    mainLayout->addLayout(castLayout);
    
    // ===== Description & Comment =====
    QGroupBox *textGroup = new QGroupBox("Description & Notes", this);
    QVBoxLayout *textLayout = new QVBoxLayout();
    
    textLayout->addWidget(new QLabel("Description:"));
    descriptionEdit = new QTextEdit(this);
    descriptionEdit->setMaximumHeight(80);
    descriptionEdit->setPlaceholderText("Enter movie description...");
    textLayout->addWidget(descriptionEdit);
    
    textLayout->addWidget(new QLabel("Personal Comment:"));
    commentEdit = new QLineEdit(this);
    commentEdit->setPlaceholderText("Your personal notes...");
    textLayout->addWidget(commentEdit);
    
    textGroup->setLayout(textLayout);
    mainLayout->addWidget(textGroup);
    
    // ===== Dialog Buttons =====
    QDialogButtonBox *buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    mainLayout->addWidget(buttonBox);
    
    // ===== Connect Signals =====
    connect(addActorBtn, &QPushButton::clicked, this, &MovieEditDialog::onAddActorClicked);
    connect(removeActorBtn, &QPushButton::clicked, this, &MovieEditDialog::onRemoveActorClicked);
    connect(addDirectorBtn, &QPushButton::clicked, this, &MovieEditDialog::onAddDirectorClicked);
    connect(removeDirectorBtn, &QPushButton::clicked, this, &MovieEditDialog::onRemoveDirectorClicked);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &MovieEditDialog::onAccepted);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void MovieEditDialog::loadMovieData()
{
    if (!originalMovie) return;
    
    // Basic info
    titleEdit->setText(QString::fromStdString(originalMovie->getName()));
    
    auto date = originalMovie->getReleaseDate();
    dateEdit->setDate(QDate(static_cast<int>(date.year()),
                            static_cast<unsigned>(date.month()),
                            static_cast<unsigned>(date.day())));
    
    if (originalMovie->getRating().has_value()) {
        ratingSpinBox->setValue(originalMovie->getRating().value());
    } else {
        ratingSpinBox->setValue(0);
    }
    
    viewStateCombo->setCurrentIndex(
        viewStateCombo->findData(static_cast<int>(originalMovie->getViewState())));
    
    descriptionEdit->setText(QString::fromStdString(originalMovie->getDescription()));
    commentEdit->setText(QString::fromStdString(originalMovie->getComment()));
    
    // Genres
    for (auto genre : originalMovie->getGenres()) {
        if (genreCheckboxes.count(genre)) {
            genreCheckboxes[genre]->setChecked(true);
        }
    }
    
    // Actors
    actors = originalMovie->getActors();
    for (const auto& actor : actors) {
        actorsList->addItem(QString::fromStdString(actor->getFullName()));
    }
    
    // Directors
    directors = originalMovie->getDirectors();
    for (const auto& director : directors) {
        directorsList->addItem(QString::fromStdString(director->getFullName()));
    }
}

void MovieEditDialog::onAddActorClicked()
{
    QString fullName = QInputDialog::getText(this, "Add Actor", "Enter actor name:");
    if (fullName.isEmpty()) return;
    
    // Simple parsing: "FirstName LastName"
    QStringList parts = fullName.split(" ", Qt::SkipEmptyParts);
    if (parts.size() < 2) {
        QMessageBox::warning(this, "Invalid Name", "Please enter both first and last name.");
        return;
    }
    
    QString firstName = parts.first();
    QString lastName = parts.mid(1).join(" ");
    
    auto person = std::make_shared<Person>(firstName.toStdString(), lastName.toStdString());
    actors.push_back(person);
    actorsList->addItem(fullName);
}

void MovieEditDialog::onRemoveActorClicked()
{
    int row = actorsList->currentRow();
    if (row >= 0 && row < static_cast<int>(actors.size())) {
        actors.erase(actors.begin() + row);
        delete actorsList->takeItem(row);
    }
}

void MovieEditDialog::onAddDirectorClicked()
{
    QString fullName = QInputDialog::getText(this, "Add Director", "Enter director name:");
    if (fullName.isEmpty()) return;
    
    QStringList parts = fullName.split(" ", Qt::SkipEmptyParts);
    if (parts.size() < 2) {
        QMessageBox::warning(this, "Invalid Name", "Please enter both first and last name.");
        return;
    }
    
    QString firstName = parts.first();
    QString lastName = parts.mid(1).join(" ");
    
    auto person = std::make_shared<Person>(firstName.toStdString(), lastName.toStdString());
    directors.push_back(person);
    directorsList->addItem(fullName);
}

void MovieEditDialog::onRemoveDirectorClicked()
{
    int row = directorsList->currentRow();
    if (row >= 0 && row < static_cast<int>(directors.size())) {
        directors.erase(directors.begin() + row);
        delete directorsList->takeItem(row);
    }
}

void MovieEditDialog::onAccepted()
{
    if (validateInput()) {
        accept();
    }
}

bool MovieEditDialog::validateInput()
{
    if (titleEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Movie title cannot be empty.");
        titleEdit->setFocus();
        return false;
    }
    
    return true;
}

std::shared_ptr<Movie> MovieEditDialog::getMovie() const
{
    using namespace std::chrono;
    
    // Create date
    QDate qdate = dateEdit->date();
    year_month_day date = year{qdate.year()} / month{static_cast<unsigned>(qdate.month())} / 
                          day{static_cast<unsigned>(qdate.day())};
    
    // Create movie
    auto movie = std::make_shared<Movie>(titleEdit->text().toStdString(), date);
    
    // Set basic info
    movie->setDescription(descriptionEdit->toPlainText().toStdString());
    movie->setComment(commentEdit->text().toStdString());
    
    if (ratingSpinBox->value() > 0) {
        movie->setRating(ratingSpinBox->value());
    }
    
    ViewState state = static_cast<ViewState>(
        viewStateCombo->currentData().toInt());
    movie->setViewState(state);
    
    // Add genres
    for (const auto& [genre, checkbox] : genreCheckboxes) {
        if (checkbox->isChecked()) {
            movie->addGenre(genre);
        }
    }
    
    // Add actors
    for (const auto& actor : actors) {
        movie->addActor(actor);
    }
    
    // Add directors
    for (const auto& director : directors) {
        movie->addDirector(director);
    }
    
    return movie;
}
