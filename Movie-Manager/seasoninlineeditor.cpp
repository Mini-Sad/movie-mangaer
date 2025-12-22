#include "seasoninlineeditor.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QFrame>
#include <QScrollArea>
#include <QMessageBox>

SeasonInlineEditor::SeasonInlineEditor(QWidget *parent)
    : QWidget(parent)
    , parentSerie(nullptr)
    , season(nullptr)
    , editState(new EditState(this))
    , deleteButton(nullptr)
{
    setupUI();
    connectSignals();
    setReadOnly(true);
}

void SeasonInlineEditor::setSeason(std::shared_ptr<Serie> serie, Season* s)
{
    parentSerie = serie;
    season = s;

    if (season && parentSerie) {
        loadMedia();
    }
}

Season* SeasonInlineEditor::getSeason() const
{
    return season;
}

std::shared_ptr<Serie> SeasonInlineEditor::getParentSerie() const
{
    return parentSerie;
}

void SeasonInlineEditor::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    // Parent serie label
    parentSerieLabel = new QLabel(this);
    parentSerieLabel->setStyleSheet("color: #666; font-size: 10pt; font-style: italic;");
    mainLayout->addWidget(parentSerieLabel);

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

    // Scrollable content
    QScrollArea* scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    QWidget* contentWidget = new QWidget();
    QVBoxLayout* contentLayout = new QVBoxLayout(contentWidget);

    // Basic info
    QGroupBox* basicGroup = new QGroupBox("Season Information", this);
    QFormLayout* basicForm = new QFormLayout(basicGroup);

    seasonNumberSpin = new QSpinBox(this);
    seasonNumberSpin->setRange(1, 100);

    seasonNameEdit = new QLineEdit(this);

    releaseDateEdit = new QDateEdit(this);
    releaseDateEdit->setCalendarPopup(true);
    releaseDateEdit->setDisplayFormat("yyyy-MM-dd");

    basicForm->addRow("Season Number:", seasonNumberSpin);
    basicForm->addRow("Season Name:", seasonNameEdit);
    basicForm->addRow("Release Date:", releaseDateEdit);

    contentLayout->addWidget(basicGroup);

    // Progress
    QGroupBox* progressGroup = new QGroupBox("Progress", this);
    QVBoxLayout* progressLayout = new QVBoxLayout(progressGroup);

    progressBar = new QProgressBar(this);
    progressBar->setTextVisible(true);

    progressLabel = new QLabel("0 of 0 episodes watched", this);
    progressLabel->setStyleSheet("color: #666; font-size: 10pt;");

    progressLayout->addWidget(progressBar);
    progressLayout->addWidget(progressLabel);
    contentLayout->addWidget(progressGroup);

    // Episodes
    QGroupBox* episodeGroup = new QGroupBox("Episodes", this);
    QVBoxLayout* episodeLayout = new QVBoxLayout(episodeGroup);

    episodeList = new QListWidget(this);
    episodeList->setMaximumHeight(200);

    QHBoxLayout* episodeBtnLayout = new QHBoxLayout();
    addEpisodeBtn = new QPushButton("Add Episode", this);
    removeEpisodeBtn = new QPushButton("Remove Episode", this);

    episodeBtnLayout->addWidget(addEpisodeBtn);
    episodeBtnLayout->addWidget(removeEpisodeBtn);
    episodeBtnLayout->addStretch();

    episodeLayout->addWidget(episodeList);
    episodeLayout->addLayout(episodeBtnLayout);
    contentLayout->addWidget(episodeGroup);

    // Description
    QGroupBox* descGroup = new QGroupBox("Description", this);
    QVBoxLayout* descLayout = new QVBoxLayout(descGroup);
    descriptionEdit = new QTextEdit(this);
    descriptionEdit->setMaximumHeight(80);
    descLayout->addWidget(descriptionEdit);
    contentLayout->addWidget(descGroup);

    // Comment
    QGroupBox* commentGroup = new QGroupBox("Comment", this);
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

void SeasonInlineEditor::connectSignals()
{
    connect(editButton, &QPushButton::clicked, this, &SeasonInlineEditor::onEditClicked);
    connect(saveButton, &QPushButton::clicked, this, &SeasonInlineEditor::onSaveClicked);
    connect(cancelButton, &QPushButton::clicked, this, &SeasonInlineEditor::onCancelClicked);
    connect(deleteButton, &QPushButton::clicked, this, &SeasonInlineEditor::onDeleteClicked);

    connect(seasonNumberSpin, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &SeasonInlineEditor::onFieldChanged);
    connect(seasonNameEdit, &QLineEdit::textChanged, this, &SeasonInlineEditor::onFieldChanged);
    connect(releaseDateEdit, &QDateEdit::dateChanged, this, &SeasonInlineEditor::onFieldChanged);
    connect(descriptionEdit, &QTextEdit::textChanged, this, &SeasonInlineEditor::onFieldChanged);
    connect(commentEdit, &QTextEdit::textChanged, this, &SeasonInlineEditor::onFieldChanged);

    connect(addEpisodeBtn, &QPushButton::clicked, this, &SeasonInlineEditor::onAddEpisodeClicked);
    connect(removeEpisodeBtn, &QPushButton::clicked, this, &SeasonInlineEditor::onRemoveEpisodeClicked);
}

void SeasonInlineEditor::loadMedia()
{
    if (!season || !parentSerie) return;

    parentSerieLabel->setText(QString("Editing season in: %1")
                                  .arg(QString::fromStdString(parentSerie->getName())));

    seasonNumberSpin->blockSignals(true);
    seasonNameEdit->blockSignals(true);
    releaseDateEdit->blockSignals(true);
    descriptionEdit->blockSignals(true);
    commentEdit->blockSignals(true);

    seasonNumberSpin->setValue(season->getNumber());
    seasonNameEdit->setText(QString::fromStdString(season->getName()));

    auto date = season->getReleaseDate();
    releaseDateEdit->setDate(QDate(
        static_cast<int>(date.year()),
        static_cast<unsigned>(date.month()),
        static_cast<unsigned>(date.day())
        ));

    descriptionEdit->setPlainText(QString::fromStdString(season->getDescription()));
    commentEdit->setPlainText(QString::fromStdString(season->getComment()));

    loadEpisodes();
    updateProgressBar();

    seasonNumberSpin->blockSignals(false);
    seasonNameEdit->blockSignals(false);
    releaseDateEdit->blockSignals(false);
    descriptionEdit->blockSignals(false);
    commentEdit->blockSignals(false);

    editState->clearHistory();
    updateButtonStates();
}

void SeasonInlineEditor::loadEpisodes()
{
    episodeList->clear();

    if (!season) return;

    for (const auto& episode : season->getEpisodes()) {
        QString icon = (episode.getViewState() == ViewState::WATCHED) ? "✓" : "⏸";
        QString text = QString("%1 E%2: %3")
                           .arg(icon)
                           .arg(episode.getNumber(), 2, 10, QChar('0'))
                           .arg(QString::fromStdString(episode.getName()));

        episodeList->addItem(text);
    }
}

void SeasonInlineEditor::updateProgressBar()
{
    if (!season) return;

    int watched = season->getWatchedCount();
    int total = season->getEpisodeCount();

    progressBar->setMaximum(total);
    progressBar->setValue(watched);

    progressLabel->setText(QString("%1 of %2 episodes watched")
                               .arg(watched).arg(total));
}

void SeasonInlineEditor::saveMedia()
{
    if (!season || !validate()) return;

    editState->markSaving();

    season->setName(seasonNameEdit->text().toStdString());

    QDate qdate = releaseDateEdit->date();
    std::chrono::year_month_day ymd{
        std::chrono::year{qdate.year()},
        std::chrono::month{static_cast<unsigned>(qdate.month())},
        std::chrono::day{static_cast<unsigned>(qdate.day())}
    };
    season->setReleaseDate(ymd);

    season->setDescription(descriptionEdit->toPlainText().toStdString());
    season->setComment(commentEdit->toPlainText().toStdString());

    editState->clearHistory();
    setReadOnly(true);

    emit dataChanged();
    emit saveRequested();
}

void SeasonInlineEditor::cancelEdit()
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

bool SeasonInlineEditor::isDirty() const
{
    return editState->getState() == EditState::DIRTY;
}

bool SeasonInlineEditor::validate()
{
    if (!validateName()) {
        QMessageBox::warning(const_cast<SeasonInlineEditor*>(this),
                             "Validation Error", "Season name cannot be empty.");
        seasonNameEdit->setFocus();
        return false;
    }
    return true;
}

bool SeasonInlineEditor::validateName() const
{
    return !seasonNameEdit->text().trimmed().isEmpty();
}

void SeasonInlineEditor::setReadOnly(bool readOnly)
{
    seasonNumberSpin->setReadOnly(true);
    seasonNameEdit->setReadOnly(readOnly);
    releaseDateEdit->setReadOnly(readOnly);
    descriptionEdit->setReadOnly(readOnly);
    commentEdit->setReadOnly(readOnly);

    addEpisodeBtn->setEnabled(!readOnly);
    removeEpisodeBtn->setEnabled(!readOnly);

    updateButtonStates();
}

void SeasonInlineEditor::focusPrimaryField()
{
    seasonNameEdit->setFocus();
    seasonNameEdit->selectAll();
}

void SeasonInlineEditor::updateButtonStates()
{
    bool isEditing = !seasonNameEdit->isReadOnly();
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

void SeasonInlineEditor::onEditClicked()
{
    setReadOnly(false);
    focusPrimaryField();
    emit editRequested();
}

void SeasonInlineEditor::onSaveClicked()
{
    saveMedia();
}

void SeasonInlineEditor::onCancelClicked()
{
    cancelEdit();
}

void SeasonInlineEditor::onFieldChanged()
{
    if (!seasonNameEdit->isReadOnly()) {
        editState->markDirty();
        updateButtonStates();
    }
}

void SeasonInlineEditor::onAddEpisodeClicked()
{
    if (!season) return;

    int nextNum = season->getEpisodes().size() + 1;
    Episode newEpisode(nextNum,
                       QString("Episode %1").arg(nextNum).toStdString(),
                       std::chrono::year_month_day{
                           std::chrono::year{2025},
                           std::chrono::January,
                           std::chrono::day{1}
                       });

    season->addEpisode(newEpisode);
    loadEpisodes();
    updateProgressBar();
    onFieldChanged();
}


void SeasonInlineEditor::onRemoveEpisodeClicked()
{
    int currentRow = episodeList->currentRow();
    if (currentRow < 0 || !season) return;

    auto episodes = season->getEpisodes();
    if (currentRow < static_cast<int>(episodes.size())) {
        int epNum = episodes[currentRow].getNumber();

        auto reply = QMessageBox::question(this, "Remove Episode",
                                           QString("Remove Episode %1?").arg(epNum),
                                           QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::Yes) {
            season->removeEpisode(epNum);
            loadEpisodes();
            updateProgressBar();
            onFieldChanged();
        }
    }
}

void SeasonInlineEditor::onDeleteClicked()
{
    if (!season || !parentSerie) return;

    auto reply = QMessageBox::question(
        this,
        "Delete Season?",
        QString("Are you sure you want to delete Season %1 and all its episodes?").arg(season->getNumber()),
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        emit deleteRequested();
    }
}
