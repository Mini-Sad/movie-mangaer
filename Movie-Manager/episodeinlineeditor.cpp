#include "episodeinlineeditor.h"
#include "person.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QFrame>
#include <QScrollArea>
#include <QMessageBox>
#include <QInputDialog>

EpisodeInlineEditor::EpisodeInlineEditor(QWidget *parent)
    : QWidget(parent)
    , parentSerie(nullptr)
    , parentSeason(nullptr)
    , episode(nullptr)
    , editState(new EditState(this))
    , deleteButton(nullptr)
{
    setupUI();
    connectSignals();
    setReadOnly(true);
}

void EpisodeInlineEditor::setEpisode(std::shared_ptr<Serie> serie, Season* season, Episode* ep)
{
    parentSerie = serie;
    parentSeason = season;
    episode = ep;

    if (episode && parentSeason && parentSerie) {
        loadMedia();
    }
}

Episode* EpisodeInlineEditor::getEpisode() const
{
    return episode;
}

void EpisodeInlineEditor::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    // Breadcrumb label
    breadcrumbLabel = new QLabel(this);
    breadcrumbLabel->setStyleSheet("color: #666; font-size: 10pt; font-style: italic;");
    breadcrumbLabel->setWordWrap(true);
    mainLayout->addWidget(breadcrumbLabel);

    // Action buttons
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

    if (deleteButton) {  //  NULL CHECK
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

    // Scrollable content
    QScrollArea* scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    QWidget* contentWidget = new QWidget();
    QVBoxLayout* contentLayout = new QVBoxLayout(contentWidget);

    // Basic info
    QGroupBox* basicGroup = new QGroupBox("Episode Information", this);
    QFormLayout* basicForm = new QFormLayout(basicGroup);

    episodeNumberSpin = new QSpinBox(this);
    episodeNumberSpin->setRange(1, 999);

    episodeNameEdit = new QLineEdit(this);

    releaseDateEdit = new QDateEdit(this);
    releaseDateEdit->setCalendarPopup(true);
    releaseDateEdit->setDisplayFormat("yyyy-MM-dd");

    ratingSpinBox = new QSpinBox(this);
    ratingSpinBox->setRange(0, 10);
    ratingSpinBox->setSpecialValueText("Not rated");
    ratingSpinBox->setSuffix(" / 10");

    viewStateCombo = new QComboBox(this);
    populateViewStateCombo();

    basicForm->addRow("Episode Number:", episodeNumberSpin);
    basicForm->addRow("Episode Title:", episodeNameEdit);
    basicForm->addRow("Release Date:", releaseDateEdit);
    basicForm->addRow("Rating:", ratingSpinBox);
    basicForm->addRow("View State:", viewStateCombo);

    contentLayout->addWidget(basicGroup);

    // Actors
    QGroupBox* actorGroup = new QGroupBox("Actors", this);
    QVBoxLayout* actorLayout = new QVBoxLayout(actorGroup);

    actorList = new QListWidget(this);
    actorList->setMaximumHeight(100);

    QHBoxLayout* actorBtnLayout = new QHBoxLayout();
    addActorBtn = new QPushButton("Add Actor", this);
    removeActorBtn = new QPushButton("Remove Actor", this);
    actorBtnLayout->addWidget(addActorBtn);
    actorBtnLayout->addWidget(removeActorBtn);
    actorBtnLayout->addStretch();

    actorLayout->addWidget(actorList);
    actorLayout->addLayout(actorBtnLayout);
    contentLayout->addWidget(actorGroup);

    // Directors
    QGroupBox* directorGroup = new QGroupBox("Directors", this);
    QVBoxLayout* directorLayout = new QVBoxLayout(directorGroup);

    directorList = new QListWidget(this);
    directorList->setMaximumHeight(100);

    QHBoxLayout* directorBtnLayout = new QHBoxLayout();
    addDirectorBtn = new QPushButton("Add Director", this);
    removeDirectorBtn = new QPushButton("Remove Director", this);
    directorBtnLayout->addWidget(addDirectorBtn);
    directorBtnLayout->addWidget(removeDirectorBtn);
    directorBtnLayout->addStretch();

    directorLayout->addWidget(directorList);
    directorLayout->addLayout(directorBtnLayout);
    contentLayout->addWidget(directorGroup);

    // Description
    QGroupBox* descGroup = new QGroupBox("Description", this);
    QVBoxLayout* descLayout = new QVBoxLayout(descGroup);
    descriptionEdit = new QTextEdit(this);
    descriptionEdit->setMaximumHeight(80);
    descLayout->addWidget(descriptionEdit);
    contentLayout->addWidget(descGroup);

    // Comment
    QGroupBox* commentGroup = new QGroupBox("Personal Comment", this);
    QVBoxLayout* commentLayout = new QVBoxLayout(commentGroup);
    commentEdit = new QTextEdit(this);
    commentEdit->setMaximumHeight(60);
    commentEdit->setStyleSheet("font-style: italic; color: #666;");
    commentLayout->addWidget(commentEdit);
    contentLayout->addWidget(commentGroup);

    contentLayout->addStretch();
    scrollArea->setWidget(contentWidget);
    mainLayout->addWidget(scrollArea);
}

void EpisodeInlineEditor::populateViewStateCombo()
{
    viewStateCombo->addItem("To Watch", static_cast<int>(ViewState::TO_WATCH));
    viewStateCombo->addItem("Watching", static_cast<int>(ViewState::WATCHING));
    viewStateCombo->addItem("Watched", static_cast<int>(ViewState::WATCHED));
    viewStateCombo->addItem("To Rewatch", static_cast<int>(ViewState::TO_REWATCH));
    viewStateCombo->addItem("Paused", static_cast<int>(ViewState::PAUSED));
    viewStateCombo->addItem("Upcoming", static_cast<int>(ViewState::UPCOMING));
}

void EpisodeInlineEditor::connectSignals()
{
    connect(editButton, &QPushButton::clicked, this, &EpisodeInlineEditor::onEditClicked);
    connect(saveButton, &QPushButton::clicked, this, &EpisodeInlineEditor::onSaveClicked);
    connect(cancelButton, &QPushButton::clicked, this, &EpisodeInlineEditor::onCancelClicked);
    connect(deleteButton, &QPushButton::clicked, this, &EpisodeInlineEditor::onDeleteClicked);

    connect(episodeNumberSpin, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &EpisodeInlineEditor::onFieldChanged);
    connect(episodeNameEdit, &QLineEdit::textChanged, this, &EpisodeInlineEditor::onFieldChanged);
    connect(releaseDateEdit, &QDateEdit::dateChanged, this, &EpisodeInlineEditor::onFieldChanged);
    connect(ratingSpinBox, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &EpisodeInlineEditor::onFieldChanged);
    connect(viewStateCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &EpisodeInlineEditor::onFieldChanged);
    connect(descriptionEdit, &QTextEdit::textChanged, this, &EpisodeInlineEditor::onFieldChanged);
    connect(commentEdit, &QTextEdit::textChanged, this, &EpisodeInlineEditor::onFieldChanged);

    connect(addActorBtn, &QPushButton::clicked, this, &EpisodeInlineEditor::onAddActorClicked);
    connect(removeActorBtn, &QPushButton::clicked, this, &EpisodeInlineEditor::onRemoveActorClicked);
    connect(addDirectorBtn, &QPushButton::clicked, this, &EpisodeInlineEditor::onAddDirectorClicked);
    connect(removeDirectorBtn, &QPushButton::clicked, this, &EpisodeInlineEditor::onRemoveDirectorClicked);
}

void EpisodeInlineEditor::loadMedia()
{
    if (!episode || !parentSeason || !parentSerie) return;

    breadcrumbLabel->setText(QString("%1 > Season %2 > Episode %3")
                                 .arg(QString::fromStdString(parentSerie->getName()))
                                 .arg(parentSeason->getNumber())
                                 .arg(episode->getNumber()));

    episodeNumberSpin->blockSignals(true);
    episodeNameEdit->blockSignals(true);
    releaseDateEdit->blockSignals(true);
    ratingSpinBox->blockSignals(true);
    viewStateCombo->blockSignals(true);
    descriptionEdit->blockSignals(true);
    commentEdit->blockSignals(true);

    episodeNumberSpin->setValue(episode->getNumber());
    episodeNameEdit->setText(QString::fromStdString(episode->getName()));

    auto date = episode->getReleaseDate();
    releaseDateEdit->setDate(QDate(
        static_cast<int>(date.year()),
        static_cast<unsigned>(date.month()),
        static_cast<unsigned>(date.day())
        ));

    if (episode->getRating().has_value()) {
        ratingSpinBox->setValue(episode->getRating().value());
    } else {
        ratingSpinBox->setValue(0);
    }

    int stateIndex = viewStateCombo->findData(static_cast<int>(episode->getViewState()));
    if (stateIndex >= 0) {
        viewStateCombo->setCurrentIndex(stateIndex);
    }

    descriptionEdit->setPlainText(QString::fromStdString(episode->getDescription()));
    commentEdit->setPlainText(QString::fromStdString(episode->getComment()));

    // Load actors
    actorList->clear();
    for (const auto& actor : episode->getActors()) {
        actorList->addItem(QString::fromStdString(actor->getFullName()));
    }

    // Load directors
    directorList->clear();
    for (const auto& director : episode->getDirectors()) {
        directorList->addItem(QString::fromStdString(director->getFullName()));
    }

    episodeNumberSpin->blockSignals(false);
    episodeNameEdit->blockSignals(false);
    releaseDateEdit->blockSignals(false);
    ratingSpinBox->blockSignals(false);
    viewStateCombo->blockSignals(false);
    descriptionEdit->blockSignals(false);
    commentEdit->blockSignals(false);

    editState->clearHistory();
    updateButtonStates();
}

void EpisodeInlineEditor::saveMedia()
{
    if (!episode || !validate()) return;

    editState->markSaving();

    episode->setName(episodeNameEdit->text().toStdString());

    QDate qdate = releaseDateEdit->date();
    std::chrono::year_month_day ymd{
        std::chrono::year{qdate.year()},
        std::chrono::month{static_cast<unsigned>(qdate.month())},
        std::chrono::day{static_cast<unsigned>(qdate.day())}
    };
    episode->setReleaseDate(ymd);

    if (ratingSpinBox->value() > 0) {
        episode->setRating(ratingSpinBox->value());
    } else {
        episode->removeRating();
    }

    ViewState state = static_cast<ViewState>(viewStateCombo->currentData().toInt());
    episode->setViewState(state);

    episode->setDescription(descriptionEdit->toPlainText().toStdString());
    episode->setComment(commentEdit->toPlainText().toStdString());

    editState->clearHistory();
    setReadOnly(true);

    emit dataChanged();
    emit saveRequested();
}

void EpisodeInlineEditor::cancelEdit()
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

bool EpisodeInlineEditor::isDirty() const
{
    return editState->getState() == EditState::DIRTY;
}

bool EpisodeInlineEditor::validate()
{
    if (!validateName()) {
        QMessageBox::warning(const_cast<EpisodeInlineEditor*>(this),
                             "Validation Error", "Episode title cannot be empty.");
        episodeNameEdit->setFocus();
        return false;
    }
    return true;
}

bool EpisodeInlineEditor::validateName() const
{
    return !episodeNameEdit->text().trimmed().isEmpty();
}

void EpisodeInlineEditor::setReadOnly(bool readOnly)
{
    episodeNumberSpin->setReadOnly(true);  // Always read-only
    episodeNameEdit->setReadOnly(readOnly);
    releaseDateEdit->setReadOnly(readOnly);
    ratingSpinBox->setReadOnly(readOnly);
    viewStateCombo->setEnabled(!readOnly);
    descriptionEdit->setReadOnly(readOnly);
    commentEdit->setReadOnly(readOnly);

    addActorBtn->setEnabled(!readOnly);
    removeActorBtn->setEnabled(!readOnly);
    addDirectorBtn->setEnabled(!readOnly);
    removeDirectorBtn->setEnabled(!readOnly);

    updateButtonStates();
}

void EpisodeInlineEditor::focusPrimaryField()
{
    episodeNameEdit->setFocus();
    episodeNameEdit->selectAll();
}

void EpisodeInlineEditor::updateButtonStates()
{
    bool isEditing = !episodeNameEdit->isReadOnly();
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

void EpisodeInlineEditor::onEditClicked()
{
    setReadOnly(false);
    focusPrimaryField();
    emit editRequested();
}

void EpisodeInlineEditor::onSaveClicked()
{
    saveMedia();
}

void EpisodeInlineEditor::onCancelClicked()
{
    cancelEdit();
}

void EpisodeInlineEditor::onFieldChanged()
{
    if (!episodeNameEdit->isReadOnly()) {
        editState->markDirty();
        updateButtonStates();
    }
}

void EpisodeInlineEditor::onAddActorClicked()
{
    if (!episode) return;

    bool ok;
    QString firstName = QInputDialog::getText(this, "Add Actor", "First Name:",
                                              QLineEdit::Normal, "", &ok);
    if (!ok || firstName.isEmpty()) return;

    QString lastName = QInputDialog::getText(this, "Add Actor", "Last Name:",
                                             QLineEdit::Normal, "", &ok);
    if (!ok || lastName.isEmpty()) return;

    auto person = std::make_shared<Person>(firstName.toStdString(), lastName.toStdString());
    episode->addActor(person);
    actorList->addItem(QString::fromStdString(person->getFullName()));
    onFieldChanged();
}

void EpisodeInlineEditor::onRemoveActorClicked()
{
    int currentRow = actorList->currentRow();
    if (currentRow < 0 || !episode) return;

    auto actors = episode->getActors();
    if (currentRow < static_cast<int>(actors.size())) {
        episode->removeActor(actors[currentRow]);
        delete actorList->takeItem(currentRow);
        onFieldChanged();
    }
}

void EpisodeInlineEditor::onAddDirectorClicked()
{
    if (!episode) return;

    bool ok;
    QString firstName = QInputDialog::getText(this, "Add Director", "First Name:",
                                              QLineEdit::Normal, "", &ok);
    if (!ok || firstName.isEmpty()) return;

    QString lastName = QInputDialog::getText(this, "Add Director", "Last Name:",
                                             QLineEdit::Normal, "", &ok);
    if (!ok || lastName.isEmpty()) return;

    auto person = std::make_shared<Person>(firstName.toStdString(), lastName.toStdString());
    episode->addDirector(person);
    directorList->addItem(QString::fromStdString(person->getFullName()));
    onFieldChanged();
}

void EpisodeInlineEditor::onRemoveDirectorClicked()
{
    int currentRow = directorList->currentRow();
    if (currentRow < 0 || !episode) return;

    auto directors = episode->getDirectors();
    if (currentRow < static_cast<int>(directors.size())) {
        episode->removeDirector(directors[currentRow]);
        delete directorList->takeItem(currentRow);
        onFieldChanged();
    }
}

void EpisodeInlineEditor::onDeleteClicked()
{
    if (!episode || !parentSeason || !parentSerie) return;

    auto reply = QMessageBox::question(
        this,
        "Delete Episode?",
        QString("Are you sure you want to delete Episode %1?").arg(episode->getNumber()),
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        emit deleteRequested();
    }
}
