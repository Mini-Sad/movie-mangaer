#include "seasoneditdialog.h"
#include "episodeeditdialog.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QLabel>

// Add mode constructor
SeasonEditDialog::SeasonEditDialog(Serie* parentSerie, QWidget *parent)
    : QDialog(parent), editMode(false), originalSeason(nullptr),
    workingSeason(parentSerie->getNextSeasonNumber(), "New Season", std::chrono::year_month_day{}),
    parentSerie(parentSerie)
{
    setWindowTitle("Add New Season");
    resize(700, 600);
    setupUI();
}

// Edit mode constructor
SeasonEditDialog::SeasonEditDialog(Season* season, Serie* parentSerie, QWidget *parent)
    : QDialog(parent), editMode(true), originalSeason(season),
    workingSeason(*season),  // Copy constructor
    parentSerie(parentSerie)
{
    setWindowTitle("Edit Season");
    resize(700, 600);
    setupUI();
    loadSeasonData();
}

void SeasonEditDialog::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // === Season Info ===
    QGroupBox *infoGroup = new QGroupBox("Season Information", this);
    QFormLayout *infoForm = new QFormLayout();

    numberSpin = new QSpinBox(this);
    numberSpin->setRange(1, 100);
    if (editMode) numberSpin->setReadOnly(true);  // Can't change number in edit mode

    nameEdit = new QLineEdit(this);
    nameEdit->setPlaceholderText("e.g., Season 1");

    dateEdit = new QDateEdit(QDate::currentDate(), this);
    dateEdit->setCalendarPopup(true);
    dateEdit->setDisplayFormat("yyyy-MM-dd");

    ratingSpin = new QSpinBox(this);
    ratingSpin->setRange(0, 10);
    ratingSpin->setSpecialValueText("Not rated");
    ratingSpin->setSuffix(" / 10");

    infoForm->addRow("Season Number:", numberSpin);
    infoForm->addRow("Name:", nameEdit);
    infoForm->addRow("Release Date:", dateEdit);
    infoForm->addRow("Rating:", ratingSpin);

    infoGroup->setLayout(infoForm);
    mainLayout->addWidget(infoGroup);

    // === Episodes ===
    QGroupBox *episodeGroup = new QGroupBox("Episodes", this);
    QVBoxLayout *episodeLayout = new QVBoxLayout();

    episodeList = new QListWidget(this);
    episodeList->setMinimumHeight(150);
    episodeLayout->addWidget(episodeList);

    QHBoxLayout *episodeButtons = new QHBoxLayout();
    addEpisodeBtn = new QPushButton("+ Add Episode", this);
    editEpisodeBtn = new QPushButton("✏️ Edit Episode", this);
    deleteEpisodeBtn = new QPushButton("🗑️ Delete Episode", this);

    episodeButtons->addWidget(addEpisodeBtn);
    episodeButtons->addWidget(editEpisodeBtn);
    episodeButtons->addWidget(deleteEpisodeBtn);
    episodeLayout->addLayout(episodeButtons);

    episodeGroup->setLayout(episodeLayout);
    mainLayout->addWidget(episodeGroup);

    // === Description & Comment ===
    QGroupBox *textGroup = new QGroupBox("Description & Notes", this);
    QVBoxLayout *textLayout = new QVBoxLayout();

    textLayout->addWidget(new QLabel("Description:"));
    descriptionEdit = new QTextEdit(this);
    descriptionEdit->setMaximumHeight(60);
    textLayout->addWidget(descriptionEdit);

    textLayout->addWidget(new QLabel("Comment:"));
    commentEdit = new QLineEdit(this);
    textLayout->addWidget(commentEdit);

    textGroup->setLayout(textLayout);
    mainLayout->addWidget(textGroup);

    // === Dialog Buttons ===
    QDialogButtonBox *buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    mainLayout->addWidget(buttonBox);

    // Connections
    connect(addEpisodeBtn, &QPushButton::clicked, this, &SeasonEditDialog::onAddEpisodeClicked);
    connect(editEpisodeBtn, &QPushButton::clicked, this, &SeasonEditDialog::onEditEpisodeClicked);
    connect(deleteEpisodeBtn, &QPushButton::clicked, this, &SeasonEditDialog::onDeleteEpisodeClicked);
    connect(episodeList, &QListWidget::itemDoubleClicked, this, &SeasonEditDialog::onEpisodeDoubleClicked);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &SeasonEditDialog::onAccepted);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void SeasonEditDialog::refreshEpisodeList()
{
    episodeList->clear();

    for (const auto& episode : workingSeason.getEpisodes()) {
        QString icon = (episode.getViewState() == ViewState::WATCHED) ? "✅" : "⬜";
        QString text = QString("%1 E%2: %3")
                           .arg(icon)
                           .arg(episode.getNumber(), 2, 10, QChar('0'))
                           .arg(QString::fromStdString(episode.getName()));

        QListWidgetItem* item = new QListWidgetItem(text);
        item->setData(Qt::UserRole, episode.getNumber());
        episodeList->addItem(item);
    }
}

Episode* SeasonEditDialog::getSelectedEpisode()
{
    QListWidgetItem* item = episodeList->currentItem();
    if (!item) return nullptr;

    int epNum = item->data(Qt::UserRole).toInt();
    return workingSeason.getEpisode(epNum);
}

void SeasonEditDialog::onDeleteEpisodeClicked()
{
    Episode* episode = getSelectedEpisode();
    if (!episode) return;

    int epNum = episode->getNumber();

    auto reply = QMessageBox::question(this, "Delete Episode",
                                       QString("Delete E%1: %2?")
                                           .arg(epNum, 2, 10, QChar('0'))
                                           .arg(QString::fromStdString(episode->getName())),
                                       QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        workingSeason.removeEpisode(epNum);
        refreshEpisodeList();
    }
}

Season SeasonEditDialog::getSeason() const
{
    return workingSeason;  // Return modified copy
}

void SeasonEditDialog::loadSeasonData()
{
    if (editMode && originalSeason) {
        // Load from working season (which is a copy of originalSeason)
        numberSpin->setValue(workingSeason.getNumber());
        nameEdit->setText(QString::fromStdString(workingSeason.getName()));

        auto date = workingSeason.getReleaseDate();
        dateEdit->setDate(QDate(static_cast<int>(date.year()),
                                static_cast<unsigned>(date.month()),
                                static_cast<unsigned>(date.day())));

        if (workingSeason.getRating().has_value()) {
            ratingSpin->setValue(workingSeason.getRating().value());
        } else {
            ratingSpin->setValue(0);
        }

        descriptionEdit->setText(QString::fromStdString(workingSeason.getDescription()));
        commentEdit->setText(QString::fromStdString(workingSeason.getComment()));

        // Load episodes
        refreshEpisodeList();
    } else {
        // Add mode - set suggested season number
        numberSpin->setValue(parentSerie->getNextSeasonNumber());
    }
}

void SeasonEditDialog::onAccepted()
{
    if (validateInput()) {
        // Update working season with form data
        workingSeason.setName(nameEdit->text().toStdString());

        QDate qdate = dateEdit->date();
        using namespace std::chrono;
        year_month_day date = year{qdate.year()} / month{static_cast<unsigned>(qdate.month())} /
                              day{static_cast<unsigned>(qdate.day())};
        workingSeason.setReleaseDate(date);  // NOW THIS WORKS

        if (ratingSpin->value() > 0) {
            workingSeason.setRating(ratingSpin->value());
        }

        workingSeason.setDescription(descriptionEdit->toPlainText().toStdString());
        workingSeason.setComment(commentEdit->text().toStdString());

        accept();
    }
}


bool SeasonEditDialog::validateInput()
{
    // Check title not empty
    if (nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Season name cannot be empty.");
        nameEdit->setFocus();
        return false;
    }

    // Check season number uniqueness (only in add mode)
    if (!editMode) {
        int newNumber = numberSpin->value();
        if (parentSerie->hasSeason(newNumber)) {
            QMessageBox::warning(this, "Validation Error",
                                 QString("Season %1 already exists. Please choose a different number.").arg(newNumber));
            numberSpin->setFocus();
            return false;
        }
    }

    return true;
}

void SeasonEditDialog::onAddEpisodeClicked()
{
    EpisodeEditDialog dialog(&workingSeason, this);

    if (dialog.exec() == QDialog::Accepted) {
        Episode newEpisode = dialog.getEpisode();
        workingSeason.addEpisode(newEpisode);
        refreshEpisodeList();
    }
}

void SeasonEditDialog::onEditEpisodeClicked()
{
    Episode* episode = getSelectedEpisode();
    if (!episode) {
        QMessageBox::warning(this, "No Selection", "Please select an episode to edit");
        return;
    }

    EpisodeEditDialog dialog(episode, &workingSeason, this);

    if (dialog.exec() == QDialog::Accepted) {
        Episode modifiedEpisode = dialog.getEpisode();

        // Replace episode in working season
        int epNum = episode->getNumber();
        workingSeason.removeEpisode(epNum);
        workingSeason.addEpisode(modifiedEpisode);
        refreshEpisodeList();
    }
}

void SeasonEditDialog::onEpisodeDoubleClicked(QListWidgetItem* item)
{
    Q_UNUSED(item);
    onEditEpisodeClicked();
}
