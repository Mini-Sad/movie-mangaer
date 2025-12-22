#include "episodeeditdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QInputDialog>
#include <QLabel>
#include <algorithm>

// Add mode constructor
EpisodeEditDialog::EpisodeEditDialog(Season* parentSeason, QWidget *parent)
    : QDialog(parent), editMode(false), originalEpisode(nullptr),
    workingEpisode(parentSeason->getNextEpisodeNumber(), "New Episode", std::chrono::year_month_day{}),
    parentSeason(parentSeason)
{
    setWindowTitle("Add New Episode");
    resize(600, 700);
    setupUI();
}

// Edit mode constructor
EpisodeEditDialog::EpisodeEditDialog(Episode* episode, Season* parentSeason, QWidget *parent)
    : QDialog(parent), editMode(true), originalEpisode(episode),
    workingEpisode(*episode),  // Copy constructor
    parentSeason(parentSeason)
{
    setWindowTitle("Edit Episode");
    resize(600, 700);

    // Copy actors and directors
    actors = episode->getActors();
    directors = episode->getDirectors();

    setupUI();
    loadEpisodeData();
}

void EpisodeEditDialog::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // ===== Basic Information =====
    QGroupBox *basicGroup = new QGroupBox("Episode Information", this);
    QFormLayout *basicForm = new QFormLayout();

    numberSpin = new QSpinBox(this);
    numberSpin->setRange(1, 999);
    if (editMode) numberSpin->setReadOnly(true);

    titleEdit = new QLineEdit(this);
    titleEdit->setPlaceholderText("Episode title...");

    dateEdit = new QDateEdit(QDate::currentDate(), this);
    dateEdit->setCalendarPopup(true);
    dateEdit->setDisplayFormat("yyyy-MM-dd");

    ratingSpin = new QSpinBox(this);
    ratingSpin->setRange(0, 10);
    ratingSpin->setSpecialValueText("Not rated");
    ratingSpin->setSuffix(" / 10");

    viewStateCombo = new QComboBox(this);
    viewStateCombo->addItem("None", static_cast<int>(ViewState::NONE));
    viewStateCombo->addItem("To Watch", static_cast<int>(ViewState::TO_WATCH));
    viewStateCombo->addItem("Watching", static_cast<int>(ViewState::WATCHING));
    viewStateCombo->addItem("Watched", static_cast<int>(ViewState::WATCHED));
    viewStateCombo->addItem("To Rewatch", static_cast<int>(ViewState::TO_REWATCH));
    viewStateCombo->addItem("Paused", static_cast<int>(ViewState::PAUSED));

    basicForm->addRow("Episode Number:", numberSpin);
    basicForm->addRow("Title:", titleEdit);
    basicForm->addRow("Release Date:", dateEdit);
    basicForm->addRow("Rating:", ratingSpin);
    basicForm->addRow("View State:", viewStateCombo);

    basicGroup->setLayout(basicForm);
    mainLayout->addWidget(basicGroup);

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
    descriptionEdit->setPlaceholderText("Episode description...");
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

    // ===== Connections =====
    connect(addActorBtn, &QPushButton::clicked, this, &EpisodeEditDialog::onAddActorClicked);
    connect(removeActorBtn, &QPushButton::clicked, this, &EpisodeEditDialog::onRemoveActorClicked);
    connect(addDirectorBtn, &QPushButton::clicked, this, &EpisodeEditDialog::onAddDirectorClicked);
    connect(removeDirectorBtn, &QPushButton::clicked, this, &EpisodeEditDialog::onRemoveDirectorClicked);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &EpisodeEditDialog::onAccepted);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void EpisodeEditDialog::loadEpisodeData()
{
    if (!editMode) {
        numberSpin->setValue(parentSeason->getNextEpisodeNumber());
        return;
    }

    // Load from working episode
    numberSpin->setValue(workingEpisode.getNumber());
    titleEdit->setText(QString::fromStdString(workingEpisode.getName()));

    auto date = workingEpisode.getReleaseDate();
    dateEdit->setDate(QDate(static_cast<int>(date.year()),
                            static_cast<unsigned>(date.month()),
                            static_cast<unsigned>(date.day())));

    if (workingEpisode.getRating().has_value()) {
        ratingSpin->setValue(workingEpisode.getRating().value());
    } else {
        ratingSpin->setValue(0);
    }

    viewStateCombo->setCurrentIndex(
        viewStateCombo->findData(static_cast<int>(workingEpisode.getViewState())));

    descriptionEdit->setText(QString::fromStdString(workingEpisode.getDescription()));
    commentEdit->setText(QString::fromStdString(workingEpisode.getComment()));

    // Load actors
    for (const auto& actor : actors) {
        actorsList->addItem(QString::fromStdString(actor->getFullName()));
    }

    // Load directors
    for (const auto& director : directors) {
        directorsList->addItem(QString::fromStdString(director->getFullName()));
    }
}

void EpisodeEditDialog::onAddActorClicked()
{
    QString fullName = QInputDialog::getText(this, "Add Actor", "Enter actor name:");
    if (fullName.isEmpty()) return;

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

void EpisodeEditDialog::onRemoveActorClicked()
{
    int row = actorsList->currentRow();
    if (row >= 0 && row < static_cast<int>(actors.size())) {
        actors.erase(actors.begin() + row);
        delete actorsList->takeItem(row);
    }
}

void EpisodeEditDialog::onAddDirectorClicked()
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

void EpisodeEditDialog::onRemoveDirectorClicked()
{
    int row = directorsList->currentRow();
    if (row >= 0 && row < static_cast<int>(directors.size())) {
        directors.erase(directors.begin() + row);
        delete directorsList->takeItem(row);
    }
}

void EpisodeEditDialog::onAccepted()
{
    if (validateInput()) {
        // Update working episode with form data
        workingEpisode.setName(titleEdit->text().toStdString());

        QDate qdate = dateEdit->date();
        using namespace std::chrono;
        year_month_day date = year{qdate.year()} / month{static_cast<unsigned>(qdate.month())} /
                              day{static_cast<unsigned>(qdate.day())};
        // Note: Need setReleaseDate in Episode class

        workingEpisode.setDescription(descriptionEdit->toPlainText().toStdString());
        workingEpisode.setComment(commentEdit->text().toStdString());

        if (ratingSpin->value() > 0) {
            workingEpisode.setRating(ratingSpin->value());
        } else {
            workingEpisode.removeRating();
        }

        ViewState state = static_cast<ViewState>(viewStateCombo->currentData().toInt());
        workingEpisode.setViewState(state);

        // Clear and add actors/directors
        for (const auto& actor : workingEpisode.getActors()) {
            workingEpisode.removeActor(actor);
        }
        for (const auto& actor : actors) {
            workingEpisode.addActor(actor);
        }

        for (const auto& director : workingEpisode.getDirectors()) {
            workingEpisode.removeDirector(director);
        }
        for (const auto& director : directors) {
            workingEpisode.addDirector(director);
        }

        accept();
    }
}

bool EpisodeEditDialog::validateInput()
{
    if (titleEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Episode title cannot be empty.");
        titleEdit->setFocus();
        return false;
    }

    // Check episode number uniqueness (only in add mode)
    if (!editMode) {
        int newNumber = numberSpin->value();
        if (parentSeason->hasEpisode(newNumber)) {
            QMessageBox::warning(this, "Validation Error",
                                 QString("Episode %1 already exists. Please choose a different number.").arg(newNumber));
            numberSpin->setFocus();
            return false;
        }
    }

    return true;
}

Episode EpisodeEditDialog::getEpisode() const
{
    return workingEpisode;
}
