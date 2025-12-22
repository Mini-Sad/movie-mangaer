#include "serieinlineeditor.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QFrame>
#include <QScrollArea>
#include <QMessageBox>
#include <QHeaderView>

SerieInlineEditor::SerieInlineEditor(QWidget *parent)
    : QWidget(parent)
    , serie(nullptr)
    , editState(new EditState(this))
    , deleteButton(nullptr)
{
    setupUI();
    connectSignals();
    setReadOnly(true);
}

void SerieInlineEditor::setSerie(std::shared_ptr<Serie> newSerie)
{
    serie = newSerie;
    if (serie) {
        loadMedia();
    }
}

std::shared_ptr<Serie> SerieInlineEditor::getSerie() const
{
    return serie;
}

void SerieInlineEditor::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    // === ACTION BUTTONS ===
    QHBoxLayout* toolbarLayout = new QHBoxLayout();

    editButton = new QPushButton("Edit", this);
    editButton->setStyleSheet("background-color: #1976D2; color: white; padding: 8px;");

    saveButton = new QPushButton("Save", this);
    saveButton->setStyleSheet("background-color: #4CAF50; color: white; padding: 8px;");
    saveButton->setVisible(false);

    cancelButton = new QPushButton("Cancel", this);
    cancelButton->setStyleSheet("background-color: #757575; color: white; padding: 8px;");
    cancelButton->setVisible(false);

    deleteButton = new QPushButton("Delete", this);
    deleteButton->setStyleSheet("background-color: #d32f2f; color: white; padding: 8px;");

    if (deleteButton) {  // NULL CHECK
        deleteButton->setVisible(true);
    }

    toolbarLayout->addWidget(editButton);
    toolbarLayout->addWidget(saveButton);
    toolbarLayout->addWidget(cancelButton);
    toolbarLayout->addWidget(deleteButton);
    toolbarLayout->addStretch();

    mainLayout->addLayout(toolbarLayout);

    QFrame* separator = new QFrame(this);
    separator->setFrameShape(QFrame::HLine);
    separator->setFrameShadow(QFrame::Sunken);
    mainLayout->addWidget(separator);

    // === SCROLLABLE CONTENT ===
    QScrollArea* scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    QWidget* contentWidget = new QWidget();
    QVBoxLayout* contentLayout = new QVBoxLayout(contentWidget);

    // === BASIC INFO ===
    QGroupBox* basicGroup = new QGroupBox("Basic Information", this);
    QFormLayout* basicForm = new QFormLayout(basicGroup);

    nameEdit = new QLineEdit(this);
    releaseDateEdit = new QDateEdit(this);
    releaseDateEdit->setCalendarPopup(true);
    releaseDateEdit->setDisplayFormat("yyyy-MM-dd");

    ratingSpinBox = new QSpinBox(this);
    ratingSpinBox->setRange(0, 10);
    ratingSpinBox->setSpecialValueText("Not rated");
    ratingSpinBox->setSuffix(" / 10");

    viewStateCombo = new QComboBox(this);
    populateViewStateCombo();

    basicForm->addRow("Title:", nameEdit);
    basicForm->addRow("Release Date:", releaseDateEdit);
    basicForm->addRow("Rating:", ratingSpinBox);
    basicForm->addRow("View State:", viewStateCombo);

    contentLayout->addWidget(basicGroup);

    // === PROGRESS BAR ===
    QGroupBox* progressGroup = new QGroupBox("Progress", this);
    QVBoxLayout* progressLayout = new QVBoxLayout(progressGroup);

    progressBar = new QProgressBar(this);
    progressBar->setTextVisible(true);
    progressBar->setFormat("%p% (%v/%m episodes)");

    progressLabel = new QLabel("0 of 0 episodes watched", this);
    progressLabel->setStyleSheet("color: #666; font-size: 10pt;");

    progressLayout->addWidget(progressBar);
    progressLayout->addWidget(progressLabel);

    contentLayout->addWidget(progressGroup);

    // === GENRES ===
    QGroupBox* genreGroup = new QGroupBox("Genres", this);
    createGenreCheckboxes(genreGroup);
    contentLayout->addWidget(genreGroup);

    // === SEASONS ===
    QGroupBox* seasonGroup = new QGroupBox("Seasons", this);
    QVBoxLayout* seasonLayout = new QVBoxLayout(seasonGroup);

    seasonTree = new QTreeWidget(this);
    seasonTree->setHeaderLabels({"Season", "Episodes", "Status"});
    seasonTree->setAlternatingRowColors(true);
    seasonTree->setMaximumHeight(200);
    seasonTree->setColumnWidth(0, 180);

    QHBoxLayout* seasonBtnLayout = new QHBoxLayout();
    addSeasonBtn = new QPushButton("Add Season", this);
    // editSeasonBtn = new QPushButton("Edit Season", this);
    removeSeasonBtn = new QPushButton("Remove Season", this);

    seasonBtnLayout->addWidget(addSeasonBtn);
    // seasonBtnLayout->addWidget(editSeasonBtn);
    seasonBtnLayout->addWidget(removeSeasonBtn);
    seasonBtnLayout->addStretch();

    seasonLayout->addWidget(seasonTree);
    seasonLayout->addLayout(seasonBtnLayout);
    contentLayout->addWidget(seasonGroup);

    // === DESCRIPTION ===
    QGroupBox* descGroup = new QGroupBox("Description", this);
    QVBoxLayout* descLayout = new QVBoxLayout(descGroup);

    descriptionEdit = new QTextEdit(this);
    descriptionEdit->setMaximumHeight(100);
    descLayout->addWidget(descriptionEdit);

    contentLayout->addWidget(descGroup);

    // === COMMENT ===
    QGroupBox* commentGroup = new QGroupBox("Personal Comment", this);
    QVBoxLayout* commentLayout = new QVBoxLayout(commentGroup);

    commentEdit = new QTextEdit(this);
    commentEdit->setMaximumHeight(80);
    commentEdit->setStyleSheet("font-style: italic; color: #666;");
    commentLayout->addWidget(commentEdit);

    contentLayout->addWidget(commentGroup);

    contentLayout->addStretch();
    scrollArea->setWidget(contentWidget);
    mainLayout->addWidget(scrollArea);
}

void SerieInlineEditor::populateViewStateCombo()
{
    viewStateCombo->addItem("To Watch", static_cast<int>(ViewState::TO_WATCH));
    viewStateCombo->addItem("Watching", static_cast<int>(ViewState::WATCHING));
    viewStateCombo->addItem("Watched", static_cast<int>(ViewState::WATCHED));
    viewStateCombo->addItem("To Rewatch", static_cast<int>(ViewState::TO_REWATCH));
    viewStateCombo->addItem("Paused", static_cast<int>(ViewState::PAUSED));
    viewStateCombo->addItem("Upcoming", static_cast<int>(ViewState::UPCOMING));
}

void SerieInlineEditor::createGenreCheckboxes(QWidget* parent)
{
    QVBoxLayout* genreLayout = new QVBoxLayout(parent);
    QGridLayout* gridLayout = new QGridLayout();

    QMap<Genre, QString> genreNames = {
        {Genre::ACTION, "Action"},
        {Genre::ADVENTURE, "Adventure"},
        {Genre::ANIMATION, "Animation"},
        {Genre::COMEDY, "Comedy"},
        {Genre::CRIME, "Crime"},
        {Genre::DOCUMENTARY, "Documentary"},
        {Genre::DRAMA, "Drama"},
        {Genre::FAMILY, "Family"},
        {Genre::FANTASY, "Fantasy"},
        {Genre::HISTORY, "History"},
        {Genre::HORROR, "Horror"},
        {Genre::MUSICAL, "Musical"},
        {Genre::MYSTERY, "Mystery"},
        {Genre::ROMANCE, "Romance"},
        {Genre::SCIFI, "Sci-Fi"},
        {Genre::TV_MOVIE, "TV Movie"},
        {Genre::THRILLER, "Thriller"},
        {Genre::WAR, "War"}
    };

    int row = 0, col = 0;
    for (auto it = genreNames.constBegin(); it != genreNames.constEnd(); ++it) {
        QCheckBox* checkbox = new QCheckBox(it.value(), parent);
        genreCheckboxes[it.key()] = checkbox;
        gridLayout->addWidget(checkbox, row, col);

        col++;
        if (col >= 3) {
            col = 0;
            row++;
        }
    }

    genreLayout->addLayout(gridLayout);
}

void SerieInlineEditor::connectSignals()
{
    connect(editButton, &QPushButton::clicked, this, &SerieInlineEditor::onEditClicked);
    connect(saveButton, &QPushButton::clicked, this, &SerieInlineEditor::onSaveClicked);
    connect(cancelButton, &QPushButton::clicked, this, &SerieInlineEditor::onCancelClicked);

    connect(nameEdit, &QLineEdit::textChanged, this, &SerieInlineEditor::onFieldChanged);
    connect(releaseDateEdit, &QDateEdit::dateChanged, this, &SerieInlineEditor::onFieldChanged);
    connect(ratingSpinBox, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &SerieInlineEditor::onFieldChanged);
    connect(viewStateCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SerieInlineEditor::onFieldChanged);
    connect(descriptionEdit, &QTextEdit::textChanged, this, &SerieInlineEditor::onFieldChanged);
    connect(commentEdit, &QTextEdit::textChanged, this, &SerieInlineEditor::onFieldChanged);

    for (auto checkbox : genreCheckboxes) {
        connect(checkbox, &QCheckBox::toggled, this, &SerieInlineEditor::onFieldChanged);
    }

    connect(addSeasonBtn, &QPushButton::clicked, this, &SerieInlineEditor::onAddSeasonClicked);
    connect(deleteButton, &QPushButton::clicked, this, &SerieInlineEditor::onDeleteClicked);
    connect(removeSeasonBtn, &QPushButton::clicked, this, &SerieInlineEditor::onRemoveSeasonClicked);
}

void SerieInlineEditor::loadMedia()
{
    if (!serie) return;

    nameEdit->blockSignals(true);
    releaseDateEdit->blockSignals(true);
    ratingSpinBox->blockSignals(true);
    viewStateCombo->blockSignals(true);
    descriptionEdit->blockSignals(true);
    commentEdit->blockSignals(true);

    nameEdit->setText(QString::fromStdString(serie->getName()));

    auto date = serie->getReleaseDate();
    releaseDateEdit->setDate(QDate(
        static_cast<int>(date.year()),
        static_cast<unsigned>(date.month()),
        static_cast<unsigned>(date.day())
        ));

    if (serie->getRating().has_value()) {
        ratingSpinBox->setValue(serie->getRating().value());
    } else {
        ratingSpinBox->setValue(0);
    }

    int stateIndex = viewStateCombo->findData(static_cast<int>(serie->getViewState()));
    if (stateIndex >= 0) {
        viewStateCombo->setCurrentIndex(stateIndex);
    }

    descriptionEdit->setPlainText(QString::fromStdString(serie->getDescription()));
    commentEdit->setPlainText(QString::fromStdString(serie->getComment()));

    // Load genres
    for (auto it = genreCheckboxes.begin(); it != genreCheckboxes.end(); ++it) {
        it.value()->blockSignals(true);
        it.value()->setChecked(serie->getGenres().count(it.key()) > 0);
        it.value()->blockSignals(false);
    }

    // Load seasons
    loadSeasons();

    // Update progress
    updateProgressBar();

    nameEdit->blockSignals(false);
    releaseDateEdit->blockSignals(false);
    ratingSpinBox->blockSignals(false);
    viewStateCombo->blockSignals(false);
    descriptionEdit->blockSignals(false);
    commentEdit->blockSignals(false);

    editState->clearHistory();
    updateButtonStates();
}

void SerieInlineEditor::loadSeasons()
{
    seasonTree->clear();

    if (!serie) return;

    for (const auto& season : serie->getSeasons()) {
        QTreeWidgetItem* item = new QTreeWidgetItem();
        item->setText(0, QString("Season %1").arg(season.getNumber()));
        item->setText(1, QString("%1 episodes").arg(season.getEpisodeCount()));

        int progress = static_cast<int>(season.getProgress() * 100);
        item->setText(2, QString("%1% watched").arg(progress));

        item->setData(0, Qt::UserRole, season.getNumber());

        seasonTree->addTopLevelItem(item);
    }
}

void SerieInlineEditor::updateProgressBar()
{
    if (!serie) return;

    int watched = serie->getTotalWatchedEpisodes();
    int total = serie->getTotalEpisodeCount();

    progressBar->setMaximum(total);
    progressBar->setValue(watched);

    progressLabel->setText(QString("%1 of %2 episodes watched (%3 seasons)")
                               .arg(watched)
                               .arg(total)
                               .arg(serie->getSeasonCount()));
}

void SerieInlineEditor::saveMedia()
{
    if (!serie || !validate()) return;

    editState->markSaving();

    serie->setName(nameEdit->text().toStdString());

    QDate qdate = releaseDateEdit->date();
    std::chrono::year_month_day ymd{
        std::chrono::year{qdate.year()},
        std::chrono::month{static_cast<unsigned>(qdate.month())},
        std::chrono::day{static_cast<unsigned>(qdate.day())}
    };
    serie->setReleaseDate(ymd);

    if (ratingSpinBox->value() > 0) {
        serie->setRating(ratingSpinBox->value());
    } else {
        serie->removeRating();
    }

    ViewState state = static_cast<ViewState>(viewStateCombo->currentData().toInt());
    serie->setViewState(state);

    serie->setDescription(descriptionEdit->toPlainText().toStdString());
    serie->setComment(commentEdit->toPlainText().toStdString());

    // Save genres
    std::vector<Genre> oldGenres(serie->getGenres().begin(), serie->getGenres().end());
    for (auto genre : oldGenres) {
        serie->removeGenre(genre);
    }

    for (auto it = genreCheckboxes.constBegin(); it != genreCheckboxes.constEnd(); ++it) {
        if (it.value()->isChecked()) {
            serie->addGenre(it.key());
        }
    }

    editState->clearHistory();
    setReadOnly(true);

    emit dataChanged();
    emit saveRequested();
}

void SerieInlineEditor::cancelEdit()
{
    if (isDirty()) {
        auto reply = QMessageBox::question(this, "Discard Changes?",
                                           "You have unsaved changes. Discard them?",
                                           QMessageBox::Yes | QMessageBox::No);

        if (reply != QMessageBox::Yes) return;
    }

    loadMedia();
    setReadOnly(true);
    emit cancelRequested();
}

bool SerieInlineEditor::isDirty() const
{
    return editState->getState() == EditState::DIRTY;
}

bool SerieInlineEditor::validate()
{
    if (!validateName()) {
        QMessageBox::warning(const_cast<SerieInlineEditor*>(this),
                             "Validation Error", "Series title cannot be empty.");
        nameEdit->setFocus();
        return false;
    }

    if (!validateDate()) {
        QMessageBox::warning(const_cast<SerieInlineEditor*>(this),
                             "Validation Error", "Release date is invalid.");
        releaseDateEdit->setFocus();
        return false;
    }

    return true;
}

bool SerieInlineEditor::validateName() const
{
    return !nameEdit->text().trimmed().isEmpty();
}

bool SerieInlineEditor::validateDate() const
{
    return releaseDateEdit->date().isValid();
}

void SerieInlineEditor::setReadOnly(bool readOnly)
{
    nameEdit->setReadOnly(readOnly);
    releaseDateEdit->setReadOnly(readOnly);
    ratingSpinBox->setReadOnly(readOnly);
    viewStateCombo->setEnabled(!readOnly);
    descriptionEdit->setReadOnly(readOnly);
    commentEdit->setReadOnly(readOnly);

    for (auto checkbox : genreCheckboxes) {
        checkbox->setEnabled(!readOnly);
    }

    addSeasonBtn->setEnabled(!readOnly);
    // editSeasonBtn->setEnabled(!readOnly);
    removeSeasonBtn->setEnabled(!readOnly);

    updateButtonStates();
}

void SerieInlineEditor::focusPrimaryField()
{
    nameEdit->setFocus();
    nameEdit->selectAll();
}

void SerieInlineEditor::updateButtonStates()
{
    bool isEditing = !nameEdit->isReadOnly();
    bool dirty = isDirty();

    editButton->setVisible(!isEditing);
    saveButton->setVisible(isEditing);
    cancelButton->setVisible(isEditing);

    saveButton->setEnabled(dirty);

    if (dirty && isEditing) {
        saveButton->setStyleSheet("background-color: #4CAF50; color: white; padding: 8px; font-weight: bold;");
    } else {
        saveButton->setStyleSheet("background-color: #4CAF50; color: white; padding: 8px;");
    }
}

void SerieInlineEditor::onEditClicked()
{
    setReadOnly(false);
    focusPrimaryField();
    emit editRequested();
}

void SerieInlineEditor::onSaveClicked()
{
    saveMedia();
}

void SerieInlineEditor::onCancelClicked()
{
    cancelEdit();
}

void SerieInlineEditor::onFieldChanged()
{
    if (!nameEdit->isReadOnly()) {
        editState->markDirty();
        updateButtonStates();
    }
}

void SerieInlineEditor::onAddSeasonClicked()
{
    if (!serie) return;

    int nextNum = serie->getSeasons().size() + 1;
    Season newSeason(nextNum,
                     QString("Season %1").arg(nextNum).toStdString(),
                     std::chrono::year_month_day{
                         std::chrono::year{2025},
                         std::chrono::January,
                         std::chrono::day{1}
                     });

    serie->addSeason(newSeason);
    loadSeasons();
    updateProgressBar();
    onFieldChanged();
}


void SerieInlineEditor::onRemoveSeasonClicked()
{
    QTreeWidgetItem* item = seasonTree->currentItem();
    if (!item || !serie) return;

    int seasonNum = item->data(0, Qt::UserRole).toInt();

    auto reply = QMessageBox::question(this, "Remove Season",
                                       QString("Remove Season %1 and all its episodes?").arg(seasonNum),
                                       QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        serie->removeSeason(seasonNum);
        loadSeasons();
        updateProgressBar();
        onFieldChanged();
    }
}

void SerieInlineEditor::onDeleteClicked()
{
    if (!serie) return;

    QString name = QString::fromStdString(serie->getName());
    auto reply = QMessageBox::question(
        this,
        "Delete Series?",
        QString("Are you sure you want to delete \"%1\" and all its seasons/episodes?").arg(name),
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        emit deleteRequested();
    }
}
