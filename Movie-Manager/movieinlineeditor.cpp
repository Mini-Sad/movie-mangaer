#include "movieinlineeditor.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QFrame>
#include <QScrollArea>
#include <QMessageBox>
#include <QInputDialog>

MovieInlineEditor::MovieInlineEditor(QWidget *parent)
    : QWidget(parent)
    , movie(nullptr)
    , editState(new EditState(this))
    , deleteButton(nullptr)
{
    setupUI();
    connectSignals();
    setReadOnly(true);  // Start in read-only mode
}

void MovieInlineEditor::setMovie(std::shared_ptr<Movie> newMovie)
{
    movie = newMovie;
    if (movie) {
        loadMedia();
    }
}

std::shared_ptr<Movie> MovieInlineEditor::getMovie() const
{
    return movie;
}

void MovieInlineEditor::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    // === ACTION BUTTONS TOOLBAR ===
    QHBoxLayout* toolbarLayout = new QHBoxLayout();

    editButton = new QPushButton("Edit", this);
    editButton->setIcon(QIcon::fromTheme("document-edit"));
    editButton->setStyleSheet("background-color: #1976D2; color: white; padding: 8px;");

    saveButton = new QPushButton("Save", this);
    saveButton->setIcon(QIcon::fromTheme("document-save"));
    saveButton->setStyleSheet("background-color: #4CAF50; color: white; padding: 8px;");
    saveButton->setVisible(false);

    cancelButton = new QPushButton("Cancel", this);
    cancelButton->setIcon(QIcon::fromTheme("dialog-cancel"));
    cancelButton->setStyleSheet("background-color: #757575; color: white; padding: 8px;");
    cancelButton->setVisible(false);

    deleteButton = new QPushButton("Delete", this);
    deleteButton->setStyleSheet("background-color: #d32f2f; color: white; padding: 8px;");

    toolbarLayout->addWidget(editButton);
    toolbarLayout->addWidget(saveButton);
    toolbarLayout->addWidget(cancelButton);
    toolbarLayout->addWidget(deleteButton);
    toolbarLayout->addStretch();

    mainLayout->addLayout(toolbarLayout);

    // Separator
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

    // === BASIC INFO GROUP ===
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

    // === GENRES GROUP ===
    QGroupBox* genreGroup = new QGroupBox("Genres", this);
    createGenreCheckboxes(genreGroup);
    contentLayout->addWidget(genreGroup);

    // === ACTORS GROUP ===
    QGroupBox* actorGroup = new QGroupBox("Actors", this);
    QVBoxLayout* actorLayout = new QVBoxLayout(actorGroup);

    actorList = new QListWidget(this);
    actorList->setMaximumHeight(120);

    QHBoxLayout* actorBtnLayout = new QHBoxLayout();
    addActorBtn = new QPushButton("Add Actor", this);
    removeActorBtn = new QPushButton("Remove Actor", this);
    actorBtnLayout->addWidget(addActorBtn);
    actorBtnLayout->addWidget(removeActorBtn);
    actorBtnLayout->addStretch();

    actorLayout->addWidget(actorList);
    actorLayout->addLayout(actorBtnLayout);
    contentLayout->addWidget(actorGroup);

    // === DIRECTORS GROUP ===
    QGroupBox* directorGroup = new QGroupBox("Directors", this);
    QVBoxLayout* directorLayout = new QVBoxLayout(directorGroup);

    directorList = new QListWidget(this);
    directorList->setMaximumHeight(120);

    QHBoxLayout* directorBtnLayout = new QHBoxLayout();
    addDirectorBtn = new QPushButton("Add Director", this);
    removeDirectorBtn = new QPushButton("Remove Director", this);
    directorBtnLayout->addWidget(addDirectorBtn);
    directorBtnLayout->addWidget(removeDirectorBtn);
    directorBtnLayout->addStretch();

    directorLayout->addWidget(directorList);
    directorLayout->addLayout(directorBtnLayout);
    contentLayout->addWidget(directorGroup);

    // === DESCRIPTION GROUP ===
    QGroupBox* descGroup = new QGroupBox("Description", this);
    QVBoxLayout* descLayout = new QVBoxLayout(descGroup);

    descriptionEdit = new QTextEdit(this);
    descriptionEdit->setMaximumHeight(100);
    descLayout->addWidget(descriptionEdit);

    contentLayout->addWidget(descGroup);

    // === COMMENT GROUP ===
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

void MovieInlineEditor::populateViewStateCombo()
{
    viewStateCombo->addItem("To Watch", static_cast<int>(ViewState::TO_WATCH));
    viewStateCombo->addItem("Watching", static_cast<int>(ViewState::WATCHING));
    viewStateCombo->addItem("Watched", static_cast<int>(ViewState::WATCHED));
    viewStateCombo->addItem("To Rewatch", static_cast<int>(ViewState::TO_REWATCH));
    viewStateCombo->addItem("Paused", static_cast<int>(ViewState::PAUSED));
    viewStateCombo->addItem("Upcoming", static_cast<int>(ViewState::UPCOMING));
}

void MovieInlineEditor::createGenreCheckboxes(QWidget* parent)
{
    QVBoxLayout* genreLayout = new QVBoxLayout(parent);

    // Create grid layout for checkboxes (3 columns)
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

void MovieInlineEditor::connectSignals()
{
    // Button signals
    connect(editButton, &QPushButton::clicked, this, &MovieInlineEditor::onEditClicked);
    connect(saveButton, &QPushButton::clicked, this, &MovieInlineEditor::onSaveClicked);
    connect(cancelButton, &QPushButton::clicked, this, &MovieInlineEditor::onCancelClicked);
    connect(deleteButton, &QPushButton::clicked, this, &MovieInlineEditor::onDeleteClicked);

    // Field change tracking
    connect(nameEdit, &QLineEdit::textChanged, this, &MovieInlineEditor::onFieldChanged);
    connect(releaseDateEdit, &QDateEdit::dateChanged, this, &MovieInlineEditor::onFieldChanged);
    connect(ratingSpinBox, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &MovieInlineEditor::onFieldChanged);
    connect(viewStateCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MovieInlineEditor::onFieldChanged);
    connect(descriptionEdit, &QTextEdit::textChanged, this, &MovieInlineEditor::onFieldChanged);
    connect(commentEdit, &QTextEdit::textChanged, this, &MovieInlineEditor::onFieldChanged);

    // Genre checkboxes
    for (auto checkbox : genreCheckboxes) {
        connect(checkbox, &QCheckBox::toggled, this, &MovieInlineEditor::onFieldChanged);
    }

    // Person list buttons
    connect(addActorBtn, &QPushButton::clicked, this, &MovieInlineEditor::onAddActorClicked);
    connect(removeActorBtn, &QPushButton::clicked, this, &MovieInlineEditor::onRemoveActorClicked);
    connect(addDirectorBtn, &QPushButton::clicked, this, &MovieInlineEditor::onAddDirectorClicked);
    connect(removeDirectorBtn, &QPushButton::clicked, this, &MovieInlineEditor::onRemoveDirectorClicked);
}

void MovieInlineEditor::loadMedia()
{
    if (!movie) {
        return;
    }

    // Block signals during loading to avoid marking as dirty
    nameEdit->blockSignals(true);
    releaseDateEdit->blockSignals(true);
    ratingSpinBox->blockSignals(true);
    viewStateCombo->blockSignals(true);
    descriptionEdit->blockSignals(true);
    commentEdit->blockSignals(true);

    // Load basic info
    nameEdit->setText(QString::fromStdString(movie->getName()));

    auto date = movie->getReleaseDate();
    releaseDateEdit->setDate(QDate(
        static_cast<int>(date.year()),
        static_cast<unsigned>(date.month()),
        static_cast<unsigned>(date.day())
        ));

    // Rating
    if (movie->getRating().has_value()) {
        ratingSpinBox->setValue(movie->getRating().value());
    } else {
        ratingSpinBox->setValue(0);  // "Not rated"
    }

    // View state
    int stateIndex = viewStateCombo->findData(static_cast<int>(movie->getViewState()));
    if (stateIndex >= 0) {
        viewStateCombo->setCurrentIndex(stateIndex);
    }

    descriptionEdit->setPlainText(QString::fromStdString(movie->getDescription()));
    commentEdit->setPlainText(QString::fromStdString(movie->getComment()));

    // Load genres
    for (auto it = genreCheckboxes.begin(); it != genreCheckboxes.end(); ++it) {
        it.value()->blockSignals(true);
        it.value()->setChecked(movie->getGenres().count(it.key()) > 0);
        it.value()->blockSignals(false);
    }

    // Load actors
    actorList->clear();
    for (const auto& actor : movie->getActors()) {
        actorList->addItem(QString::fromStdString(actor->getFullName()));
    }

    // Load directors
    directorList->clear();
    for (const auto& director : movie->getDirectors()) {
        directorList->addItem(QString::fromStdString(director->getFullName()));
    }

    // Unblock signals
    nameEdit->blockSignals(false);
    releaseDateEdit->blockSignals(false);
    ratingSpinBox->blockSignals(false);
    viewStateCombo->blockSignals(false);
    descriptionEdit->blockSignals(false);
    commentEdit->blockSignals(false);

    // Clear edit state
    editState->clearHistory();
    updateButtonStates();
}

void MovieInlineEditor::saveMedia()
{
    if (!movie || !validate()) {
        return;
    }

    editState->markSaving();

    // Save basic info
    movie->setName(nameEdit->text().toStdString());

    QDate qdate = releaseDateEdit->date();
    std::chrono::year_month_day ymd{
        std::chrono::year{qdate.year()},
        std::chrono::month{static_cast<unsigned>(qdate.month())},
        std::chrono::day{static_cast<unsigned>(qdate.day())}
    };
    movie->setReleaseDate(ymd);

    // Rating
    if (ratingSpinBox->value() > 0) {
        movie->setRating(ratingSpinBox->value());
    } else {
        movie->removeRating();
    }

    // View state
    ViewState state = static_cast<ViewState>(
        viewStateCombo->currentData().toInt()
        );
    movie->setViewState(state);

    movie->setDescription(descriptionEdit->toPlainText().toStdString());
    movie->setComment(commentEdit->toPlainText().toStdString());

    // Save genres - remove all then add checked ones
    std::vector<Genre> oldGenres(movie->getGenres().begin(), movie->getGenres().end());
    for (auto genre : oldGenres) {
        movie->removeGenre(genre);
    }

    for (auto it = genreCheckboxes.constBegin(); it != genreCheckboxes.constEnd(); ++it) {
        if (it.value()->isChecked()) {
            movie->addGenre(it.key());
        }
    }

    // Note: Actors and directors are managed through separate dialogs
    // (handled in onAddActorClicked, etc.)

    editState->clearHistory();
    setReadOnly(true);

    emit dataChanged();
    emit saveRequested();
}

void MovieInlineEditor::cancelEdit()
{
    if (isDirty()) {
        auto reply = QMessageBox::question(
            this,
            "Discard Changes?",
            "You have unsaved changes. Discard them?",
            QMessageBox::Yes | QMessageBox::No
            );

        if (reply != QMessageBox::Yes) {
            return;
        }
    }

    loadMedia();  // Reload from model
    setReadOnly(true);

    emit cancelRequested();
}

bool MovieInlineEditor::isDirty() const
{
    return editState->getState() == EditState::DIRTY;
}

bool MovieInlineEditor::validate()
{
    if (!validateName()) {
        QMessageBox::warning(
            const_cast<MovieInlineEditor*>(this),
            "Validation Error",
            "Movie title cannot be empty."
            );
        nameEdit->setFocus();
        return false;
    }

    if (!validateDate()) {
        QMessageBox::warning(
            const_cast<MovieInlineEditor*>(this),
            "Validation Error",
            "Release date is invalid."
            );
        releaseDateEdit->setFocus();
        return false;
    }

    return true;
}

bool MovieInlineEditor::validateName() const
{
    return !nameEdit->text().trimmed().isEmpty();
}

bool MovieInlineEditor::validateDate() const
{
    return releaseDateEdit->date().isValid();
}

void MovieInlineEditor::setReadOnly(bool readOnly)
{
    nameEdit->setReadOnly(readOnly);
    releaseDateEdit->setReadOnly(readOnly);
    ratingSpinBox->setReadOnly(readOnly);
    viewStateCombo->setEnabled(!readOnly);
    descriptionEdit->setReadOnly(readOnly);
    commentEdit->setReadOnly(readOnly);

    // Genre checkboxes
    for (auto checkbox : genreCheckboxes) {
        checkbox->setEnabled(!readOnly);
    }

    // Person list buttons
    addActorBtn->setEnabled(!readOnly);
    removeActorBtn->setEnabled(!readOnly);
    addDirectorBtn->setEnabled(!readOnly);
    removeDirectorBtn->setEnabled(!readOnly);

    updateButtonStates();
}

void MovieInlineEditor::focusPrimaryField()
{
    nameEdit->setFocus();
    nameEdit->selectAll();
}

void MovieInlineEditor::updateButtonStates()
{
    bool isEditing = !nameEdit->isReadOnly();
    bool dirty = isDirty();

    editButton->setVisible(!isEditing);
    saveButton->setVisible(isEditing);
    cancelButton->setVisible(isEditing);
    deleteButton->setVisible(true);

    if (deleteButton) {  // NULL CHECK
        deleteButton->setVisible(true);
    }
    // Visual feedback for dirty state
    if (dirty && isEditing) {
        saveButton->setStyleSheet("background-color: #4CAF50; color: white; padding: 8px; font-weight: bold;");
    } else {
        saveButton->setStyleSheet("background-color: #4CAF50; color: white; padding: 8px;");
    }
}

void MovieInlineEditor::onEditClicked()
{
    setReadOnly(false);
    focusPrimaryField();
    emit editRequested();
}

void MovieInlineEditor::onSaveClicked()
{
    saveMedia();
}

void MovieInlineEditor::onCancelClicked()
{
    cancelEdit();
}

void MovieInlineEditor::onFieldChanged()
{
    // Only mark dirty if we're in edit mode
    if (!nameEdit->isReadOnly()) {
        editState->markDirty();
        updateButtonStates();
    }
}

void MovieInlineEditor::onAddActorClicked()
{
    bool ok;
    QString firstName = QInputDialog::getText(
        this, "Add Actor", "First Name:", QLineEdit::Normal, "", &ok
        );

    if (!ok || firstName.isEmpty()) return;

    QString lastName = QInputDialog::getText(
        this, "Add Actor", "Last Name:", QLineEdit::Normal, "", &ok
        );

    if (!ok || lastName.isEmpty()) return;

    auto person = std::make_shared<Person>(
        firstName.toStdString(),
        lastName.toStdString()
        );

    movie->addActor(person);
    actorList->addItem(QString::fromStdString(person->getFullName()));

    onFieldChanged();  // Mark dirty
}

void MovieInlineEditor::onRemoveActorClicked()
{
    int currentRow = actorList->currentRow();
    if (currentRow < 0) return;

    // Get the actor at this index
    auto actors = movie->getActors();
    if (currentRow < static_cast<int>(actors.size())) {
        movie->removeActor(actors[currentRow]);
        delete actorList->takeItem(currentRow);
        onFieldChanged();
    }
}

void MovieInlineEditor::onAddDirectorClicked()
{
    bool ok;
    QString firstName = QInputDialog::getText(
        this, "Add Director", "First Name:", QLineEdit::Normal, "", &ok
        );

    if (!ok || firstName.isEmpty()) return;

    QString lastName = QInputDialog::getText(
        this, "Add Director", "Last Name:", QLineEdit::Normal, "", &ok
        );

    if (!ok || lastName.isEmpty()) return;

    auto person = std::make_shared<Person>(
        firstName.toStdString(),
        lastName.toStdString()
        );

    movie->addDirector(person);
    directorList->addItem(QString::fromStdString(person->getFullName()));

    onFieldChanged();
}

void MovieInlineEditor::onRemoveDirectorClicked()
{
    int currentRow = directorList->currentRow();
    if (currentRow < 0) return;

    auto directors = movie->getDirectors();
    if (currentRow < static_cast<int>(directors.size())) {
        movie->removeDirector(directors[currentRow]);
        delete directorList->takeItem(currentRow);
        onFieldChanged();
    }
}


void MovieInlineEditor::onDeleteClicked()
{
    if (!movie) return;

    QString name = QString::fromStdString(movie->getName());
    auto reply = QMessageBox::question(
        this,
        "Delete Movie?",
        QString("Are you sure you want to delete \"%1\"?").arg(name),
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        emit deleteRequested();
    }
}
