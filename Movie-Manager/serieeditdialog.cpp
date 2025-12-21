#include "serieeditdialog.h"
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
    resize(600, 650);
    setupUI();
}

SerieEditDialog::SerieEditDialog(std::shared_ptr<Serie> serie, QWidget *parent)
    : QDialog(parent), editMode(true), originalSerie(serie)
{
    setWindowTitle("Edit Series");
    resize(600, 650);
    setupUI();
    loadSerieData();
}

void SerieEditDialog::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // ===== Basic Information =====
    QGroupBox *basicGroup = new QGroupBox("Basic Information", this);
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

    // ===== Note about Seasons/Episodes =====
    if (editMode) {
        QLabel *noteLabel = new QLabel(
            "<i>Note: To manage seasons and episodes, this feature is coming in v2.0. "
            "For now, you can only edit series-level information.</i>", this);
        noteLabel->setWordWrap(true);
        noteLabel->setStyleSheet("color: #888; padding: 10px; background: #333; border-radius: 5px;");
        mainLayout->addWidget(noteLabel);
    }

    // ===== Description & Comment =====
    QGroupBox *textGroup = new QGroupBox("Description & Notes", this);
    QVBoxLayout *textLayout = new QVBoxLayout();

    textLayout->addWidget(new QLabel("Description:"));
    descriptionEdit = new QTextEdit(this);
    descriptionEdit->setMaximumHeight(100);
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
    connect(buttonBox, &QDialogButtonBox::accepted, this, &SerieEditDialog::onAccepted);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void SerieEditDialog::loadSerieData()
{
    if (!originalSerie) return;

    // Basic info
    titleEdit->setText(QString::fromStdString(originalSerie->getName()));

    auto date = originalSerie->getReleaseDate();
    dateEdit->setDate(QDate(static_cast<int>(date.year()),
                            static_cast<unsigned>(date.month()),
                            static_cast<unsigned>(date.day())));

    if (originalSerie->getRating().has_value()) {
        ratingSpinBox->setValue(originalSerie->getRating().value());
    } else {
        ratingSpinBox->setValue(0);
    }

    viewStateCombo->setCurrentIndex(
        viewStateCombo->findData(static_cast<int>(originalSerie->getViewState())));

    descriptionEdit->setText(QString::fromStdString(originalSerie->getDescription()));
    commentEdit->setText(QString::fromStdString(originalSerie->getComment()));

    // Genres
    for (auto genre : originalSerie->getGenres()) {
        if (genreCheckboxes.count(genre)) {
            genreCheckboxes[genre]->setChecked(true);
        }
    }
}

void SerieEditDialog::onAccepted()
{
    if (validateInput()) {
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
    using namespace std::chrono;

    // Create date
    QDate qdate = dateEdit->date();
    year_month_day date = year{qdate.year()} / month{static_cast<unsigned>(qdate.month())} /
                          day{static_cast<unsigned>(qdate.day())};

    // Create serie
    auto serie = std::make_shared<Serie>(titleEdit->text().toStdString(), date);

    // Set basic info
    serie->setDescription(descriptionEdit->toPlainText().toStdString());
    serie->setComment(commentEdit->text().toStdString());

    if (ratingSpinBox->value() > 0) {
        serie->setRating(ratingSpinBox->value());
    }

    ViewState state = static_cast<ViewState>(
        viewStateCombo->currentData().toInt());
    serie->setViewState(state);

    // Add genres
    for (const auto& [genre, checkbox] : genreCheckboxes) {
        if (checkbox->isChecked()) {
            serie->addGenre(genre);
        }
    }

    // If editing, preserve existing seasons
    if (editMode && originalSerie) {
        for (const auto& season : originalSerie->getSeasons()) {
            serie->addSeason(season);
        }
    }

    return serie;
}
