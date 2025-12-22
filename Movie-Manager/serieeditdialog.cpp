#include "serieeditdialog.h"
#include "seasoneditdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QGridLayout>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QLabel>

SerieEditDialog::SerieEditDialog(QWidget *parent)
    : QDialog(parent), editMode(false), originalSerie(nullptr)
{
    setWindowTitle("Add New Series");
    resize(800, 700);

    // Create empty working serie
    using namespace std::chrono;
    workingSerie = std::make_shared<Serie>("", year_month_day{});

    setupUI();
}

SerieEditDialog::SerieEditDialog(std::shared_ptr<Serie> serie, QWidget *parent)
    : QDialog(parent), editMode(true), originalSerie(serie)
{
    setWindowTitle("Edit Series");
    resize(800, 700);

    // Create a WORKING COPY so nested edits don't affect original until OK
    workingSerie = std::make_shared<Serie>(
        serie->getName(),
        serie->getReleaseDate()
        );

    // Copy all properties
    workingSerie->setDescription(serie->getDescription());
    workingSerie->setComment(serie->getComment());
    workingSerie->setViewState(serie->getViewState());
    if (serie->getRating().has_value()) {
        workingSerie->setRating(serie->getRating().value());
    }
    for (auto genre : serie->getGenres()) {
        workingSerie->addGenre(genre);
    }
    for (const auto& season : serie->getSeasons()) {
        workingSerie->addSeason(season);  // Deep copy seasons
    }

    setupUI();
    loadSerieData();
}

void SerieEditDialog::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // ===== Basic Information =====
    QGroupBox *basicGroup = new QGroupBox("Series Information", this);
    QFormLayout *basicForm = new QFormLayout();

    titleEdit = new QLineEdit(this);
    titleEdit->setPlaceholderText("Enter series title...");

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
    viewStateCombo->addItem("Upcoming", static_cast<int>(ViewState::UPCOMING));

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

    // ===== Seasons Section (NEW) =====
    QGroupBox *seasonGroup = new QGroupBox("Seasons", this);
    QVBoxLayout *seasonLayout = new QVBoxLayout();

    seasonList = new QListWidget(this);
    seasonList->setMinimumHeight(150);
    seasonLayout->addWidget(seasonList);

    QHBoxLayout *seasonButtons = new QHBoxLayout();
    addSeasonBtn = new QPushButton("+ Add Season", this);
    editSeasonBtn = new QPushButton("✏️ Edit Season", this);
    deleteSeasonBtn = new QPushButton("🗑️ Delete Season", this);

    seasonButtons->addWidget(addSeasonBtn);
    seasonButtons->addWidget(editSeasonBtn);
    seasonButtons->addWidget(deleteSeasonBtn);
    seasonLayout->addLayout(seasonButtons);

    seasonGroup->setLayout(seasonLayout);
    mainLayout->addWidget(seasonGroup);

    // ===== Description & Comment =====
    QGroupBox *textGroup = new QGroupBox("Description & Notes", this);
    QVBoxLayout *textLayout = new QVBoxLayout();

    textLayout->addWidget(new QLabel("Description:"));
    descriptionEdit = new QTextEdit(this);
    descriptionEdit->setMaximumHeight(80);
    descriptionEdit->setPlaceholderText("Enter series description...");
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
    connect(addSeasonBtn, &QPushButton::clicked, this, &SerieEditDialog::onAddSeasonClicked);
    connect(editSeasonBtn, &QPushButton::clicked, this, &SerieEditDialog::onEditSeasonClicked);
    connect(deleteSeasonBtn, &QPushButton::clicked, this, &SerieEditDialog::onDeleteSeasonClicked);
    connect(seasonList, &QListWidget::itemDoubleClicked, this, &SerieEditDialog::onSeasonDoubleClicked);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &SerieEditDialog::onAccepted);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void SerieEditDialog::loadSerieData()
{
    if (!workingSerie) return;

    // Basic info
    titleEdit->setText(QString::fromStdString(workingSerie->getName()));

    auto date = workingSerie->getReleaseDate();
    dateEdit->setDate(QDate(static_cast<int>(date.year()),
                            static_cast<unsigned>(date.month()),
                            static_cast<unsigned>(date.day())));

    if (workingSerie->getRating().has_value()) {
        ratingSpinBox->setValue(workingSerie->getRating().value());
    } else {
        ratingSpinBox->setValue(0);
    }

    viewStateCombo->setCurrentIndex(
        viewStateCombo->findData(static_cast<int>(workingSerie->getViewState())));

    descriptionEdit->setText(QString::fromStdString(workingSerie->getDescription()));
    commentEdit->setText(QString::fromStdString(workingSerie->getComment()));

    // Genres
    for (auto genre : workingSerie->getGenres()) {
        if (genreCheckboxes.count(genre)) {
            genreCheckboxes[genre]->setChecked(true);
        }
    }

    // Seasons (NEW)
    refreshSeasonList();
}

void SerieEditDialog::refreshSeasonList()
{
    seasonList->clear();

    for (const auto& season : workingSerie->getSeasons()) {
        QString text = QString("Season %1: %2 (%3 episodes)")
        .arg(season.getNumber())
            .arg(QString::fromStdString(season.getName()))
            .arg(season.getEpisodeCount());

        QListWidgetItem* item = new QListWidgetItem(text);
        item->setData(Qt::UserRole, season.getNumber());  // Store season number
        seasonList->addItem(item);
    }
}

Season* SerieEditDialog::getSelectedSeason()
{
    QListWidgetItem* item = seasonList->currentItem();
    if (!item) return nullptr;

    int seasonNum = item->data(Qt::UserRole).toInt();
    return workingSerie->getSeason(seasonNum);
}

void SerieEditDialog::onAddSeasonClicked()
{
    SeasonEditDialog dialog(workingSerie.get(), this);

    if (dialog.exec() == QDialog::Accepted) {
        Season newSeason = dialog.getSeason();
        workingSerie->addSeason(newSeason);
        refreshSeasonList();
    }
}

void SerieEditDialog::onEditSeasonClicked()
{
    Season* season = getSelectedSeason();
    if (!season) {
        QMessageBox::warning(this, "No Selection", "Please select a season to edit");
        return;
    }

    SeasonEditDialog dialog(season, workingSerie.get(), this);

    if (dialog.exec() == QDialog::Accepted) {
        Season modifiedSeason = dialog.getSeason();

        // Replace the season in workingSerie
        int seasonNum = season->getNumber();
        workingSerie->removeSeason(seasonNum);
        workingSerie->addSeason(modifiedSeason);
        refreshSeasonList();
    }
}


void SerieEditDialog::onDeleteSeasonClicked()
{
    Season* season = getSelectedSeason();
    if (!season) return;

    int seasonNum = season->getNumber();

    auto reply = QMessageBox::question(this, "Delete Season",
                                       QString("Delete Season %1 and all its episodes?\n\nThis cannot be undone.")
                                           .arg(seasonNum),
                                       QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        workingSerie->removeSeason(seasonNum);
        refreshSeasonList();
    }
}

void SerieEditDialog::onSeasonDoubleClicked(QListWidgetItem* item)
{
    Q_UNUSED(item);
    onEditSeasonClicked();  // Same as clicking Edit button
}

void SerieEditDialog::onAccepted()
{
    if (validateInput()) {
        // Update working serie with form data
        workingSerie->setName(titleEdit->text().toStdString());

        QDate qdate = dateEdit->date();
        using namespace std::chrono;
        year_month_day date = year{qdate.year()} / month{static_cast<unsigned>(qdate.month())} /
                              day{static_cast<unsigned>(qdate.day())};
        workingSerie->setReleaseDate(date);

        workingSerie->setDescription(descriptionEdit->toPlainText().toStdString());
        workingSerie->setComment(commentEdit->text().toStdString());

        if (ratingSpinBox->value() > 0) {
            workingSerie->setRating(ratingSpinBox->value());
        } else {
            workingSerie->removeRating();
        }

        ViewState state = static_cast<ViewState>(
            viewStateCombo->currentData().toInt());
        workingSerie->setViewState(state);

        // Clear and re-add genres
        for (auto genre : workingSerie->getGenres()) {
            workingSerie->removeGenre(genre);
        }
        for (const auto& [genre, checkbox] : genreCheckboxes) {
            if (checkbox->isChecked()) {
                workingSerie->addGenre(genre);
            }
        }

        accept();
    }
}

bool SerieEditDialog::validateInput()
{
    if (titleEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Series title cannot be empty.");
        titleEdit->setFocus();
        return false;
    }

    return true;
}

std::shared_ptr<Serie> SerieEditDialog::getSerie() const
{
    return workingSerie;
}
