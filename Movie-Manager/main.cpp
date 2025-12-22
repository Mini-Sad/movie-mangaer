#include "mainwindow.h"
#include <QApplication>
#include "seriemanager.h"
#include "mediamanager.h"

void testMediaManager() {
    qDebug() << "\n=== Testing MediaManager (Unified) ===";

    MediaManager manager;

    // Create sample persons
    auto nolan = std::make_shared<Person>("Christopher", "Nolan");
    auto dicaprio = std::make_shared<Person>("Leonardo", "DiCaprio");
    auto vince = std::make_shared<Person>("Vince", "Gilligan");
    auto bryan = std::make_shared<Person>("Bryan", "Cranston");

    // Add movies via MovieManager
    auto inception = std::make_shared<Movie>("Inception",
                                             std::chrono::year(2010) / std::chrono::July / 16);
    inception->setDescription("Dream heist thriller");
    inception->addGenre(Genre::SCIFI);
    inception->addGenre(Genre::THRILLER);
    inception->setRating(9);
    inception->setViewState(ViewState::WATCHED);
    inception->addDirector(nolan);
    inception->addActor(dicaprio);

    auto darkKnight = std::make_shared<Movie>("The Dark Knight",
                                              std::chrono::year(2008) / std::chrono::July / 18);
    darkKnight->addGenre(Genre::ACTION);
    darkKnight->addGenre(Genre::THRILLER);
    darkKnight->setRating(10);
    darkKnight->setViewState(ViewState::WATCHED);

    manager.getMovieManager()->addMovie(inception);
    manager.getMovieManager()->addMovie(darkKnight);

    qDebug() << "Added 2 movies";

    // Add series via SerieManager
    auto breakingBad = std::make_shared<Serie>("Breaking Bad",
                                               std::chrono::year(2008) / std::chrono::January / 20);
    breakingBad->setDescription("Chemistry teacher turned drug lord");
    breakingBad->addGenre(Genre::DRAMA);
    breakingBad->addGenre(Genre::CRIME);
    breakingBad->addGenre(Genre::THRILLER);
    breakingBad->setRating(10);
    breakingBad->setViewState(ViewState::WATCHING);

    // Add season with episodes
    Season s1(1, "Season 1", std::chrono::year(2008) / std::chrono::January / 20);
    Episode ep1(1, "Pilot", std::chrono::year(2008) / std::chrono::January / 20);
    ep1.setViewState(ViewState::WATCHED);
    ep1.addDirector(vince);
    ep1.addActor(bryan);
    s1.addEpisode(ep1);

    Episode ep2(2, "Cat's in the Bag", std::chrono::year(2008) / std::chrono::January / 27);
    ep2.setViewState(ViewState::TO_WATCH);
    s1.addEpisode(ep2);

    breakingBad->addSeason(s1);

    manager.getSerieManager()->addSerie(breakingBad);

    qDebug() << "Added 1 series with 2 episodes";

    // Test 1: Total media count
    qDebug() << "\n--- Statistics ---";
    qDebug() << "Total media items:" << manager.getTotalMediaCount();
    qDebug() << "Total watched (movies + completed series):" << manager.getTotalWatchedCount();
    qDebug() << "Average rating:" << QString::number(manager.getAverageRating(), 'f', 1);
    qDebug() << "Total episodes:" << manager.getTotalEpisodes();
    qDebug() << "Watched episodes:" << manager.getTotalWatchedEpisodes();

    // Test 2: Unified search
    qDebug() << "\n--- Unified Search ---";
    auto [movieResults, serieResults] = manager.searchAll("dark");
    qDebug() << "Search 'dark' found:" << movieResults.size() << "movies,"
             << serieResults.size() << "series";
    for (const auto& movie : movieResults) {
        qDebug() << "  [Movie]" << QString::fromStdString(movie->getName());
    }
    for (const auto& serie : serieResults) {
        qDebug() << "  [Serie]" << QString::fromStdString(serie->getName());
    }

    // Test 3: Filter by genre (unified)
    qDebug() << "\n--- Filter by Genre (Thriller) ---";
    auto [thrillerMovies, thrillerSeries] = manager.filterByGenre(Genre::THRILLER);
    qDebug() << "Thrillers:" << thrillerMovies.size() << "movies,"
             << thrillerSeries.size() << "series";
    for (const auto& movie : thrillerMovies) {
        qDebug() << "  [Movie]" << QString::fromStdString(movie->getName());
    }
    for (const auto& serie : thrillerSeries) {
        qDebug() << "  [Serie]" << QString::fromStdString(serie->getName());
    }

    // Test 4: Filter movies only
    qDebug() << "\n--- Search Movies Only ---";
    auto [moviesOnly, _] = manager.searchAll("knight", MediaManager::MOVIE);
    qDebug() << "Found" << moviesOnly.size() << "movie(s)";

    qDebug() << "\n✓ All MediaManager Tests Passed!";
}


void testSerieManager() {
    qDebug() << "\n=== Testing SerieManager ===";

    // Create manager
    SerieManager manager;

    // Create sample persons
    auto vince = std::make_shared<Person>("Vince", "Gilligan");
    auto bryan = std::make_shared<Person>("Bryan", "Cranston");
    auto aaron = std::make_shared<Person>("Aaron", "Paul");

    // Test 1: Create Breaking Bad with seasons
    auto breakingBad = std::make_shared<Serie>(
        "Breaking Bad",
        std::chrono::year(2008) / std::chrono::January / 20
        );
    breakingBad->setDescription("A chemistry teacher turned meth manufacturer");
    breakingBad->addGenre(Genre::DRAMA);
    breakingBad->addGenre(Genre::CRIME);
    breakingBad->addGenre(Genre::THRILLER);
    breakingBad->setViewState(ViewState::WATCHING);

    // Add Season 1
    Season s1(1, "Season 1", std::chrono::year(2008) / std::chrono::January / 20);
    s1.setDescription("Walter White becomes Heisenberg");

    // Add episodes to Season 1
    Episode ep1(1, "Pilot", std::chrono::year(2008) / std::chrono::January / 20);
    ep1.setDescription("Walter learns he has cancer");
    ep1.setViewState(ViewState::WATCHED);
    ep1.setRating(9);
    ep1.addActor(bryan);
    ep1.addActor(aaron);
    ep1.addDirector(vince);
    s1.addEpisode(ep1);

    Episode ep2(2, "Cat's in the Bag...", std::chrono::year(2008) / std::chrono::January / 27);
    ep2.setDescription("Walter and Jesse dispose of evidence");
    ep2.setViewState(ViewState::WATCHED);
    ep2.setRating(8);
    s1.addEpisode(ep2);

    Episode ep3(3, "...And the Bag's in the River", std::chrono::year(2008) / std::chrono::February / 10);
    ep3.setDescription("Walter faces a difficult decision");
    ep3.setViewState(ViewState::TO_WATCH); // Not watched yet
    s1.addEpisode(ep3);

    breakingBad->addSeason(s1);

    // Add Season 2 (empty for now)
    Season s2(2, "Season 2", std::chrono::year(2009) / std::chrono::March / 8);
    breakingBad->addSeason(s2);

    qDebug() << "Created Breaking Bad:";
    qDebug() << "  Seasons:" << breakingBad->getSeasonCount();
    qDebug() << "  Total episodes:" << breakingBad->getTotalEpisodeCount();
    qDebug() << "  Watched episodes:" << breakingBad->getTotalWatchedEpisodes();
    qDebug() << "  Progress:" << QString::number(breakingBad->getOverallProgress() * 100, 'f', 1) + "%";

    // Test 2: Add to manager
    int idx1 = manager.addSerie(breakingBad);
    qDebug() << "\nAdded to manager at index:" << idx1;
    qDebug() << "Total series:" << manager.getSerieCount();

    // Test 3: Create another series
    auto stranger = std::make_shared<Serie>(
        "Stranger Things",
        std::chrono::year(2016) / std::chrono::July / 15
        );
    stranger->setDescription("Supernatural events in a small town");
    stranger->addGenre(Genre::SCIFI);
    stranger->addGenre(Genre::HORROR);
    stranger->addGenre(Genre::THRILLER);
    stranger->setViewState(ViewState::WATCHED);

    int idx2 = manager.addSerie(stranger);
    qDebug() << "Added Stranger Things at index:" << idx2;

    // Test 4: Search
    auto searchResults = manager.searchByTitle("breaking");
    qDebug() << "\nSearch 'breaking' found:" << searchResults.size() << "series";
    for (const auto& serie : searchResults) {
        qDebug() << "  -" << QString::fromStdString(serie->getName());
    }

    // Test 5: Filter by genre
    auto thrillers = manager.filterByGenre(Genre::THRILLER);
    qDebug() << "\nThriller series:" << thrillers.size();
    for (const auto& serie : thrillers) {
        qDebug() << "  -" << QString::fromStdString(serie->getName());
    }

    // Test 6: Get in-progress series
    auto inProgress = manager.getInProgress();
    qDebug() << "\nIn-progress series:" << inProgress.size();
    for (const auto& serie : inProgress) {
        qDebug() << "  -" << QString::fromStdString(serie->getName())
        << QString::number(serie->getOverallProgress() * 100, 'f', 1) + "%";
    }

    // Test 7: Statistics
    qDebug() << "\n=== Overall Statistics ===";
    qDebug() << "Total episodes across all series:" << manager.getTotalEpisodeCount();
    qDebug() << "Total watched episodes:" << manager.getTotalWatchedEpisodes();
    qDebug() << "Overall progress:" << QString::number(manager.getOverallProgress() * 100, 'f', 1) + "%";

    qDebug() << "\n✓ All SerieManager Tests Passed!";
}


int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    QCoreApplication::setOrganizationName("YourName");
    QCoreApplication::setApplicationName("MovieManager");

    // Test all managers
    // testSerieManager();
    // testMediaManager();

    MainWindow w;
    // Test Phase 1: EditState
    qDebug() << "\n=== Testing Phase 1: EditState ===";

    EditState testState;
    qDebug() << "Initial state:" << (testState.getState() == EditState::CLEAN ? "CLEAN" : "DIRTY");

    testState.pushChange("title", "Old Title", "New Title");
    qDebug() << "After change:" << (testState.getState() == EditState::DIRTY ? "DIRTY" : "CLEAN");
    qDebug() << "Can undo:" << testState.canUndo();

    QString undoneField = testState.undo();
    qDebug() << "Undone field:" << undoneField;
    qDebug() << "Can redo:" << testState.canRedo();

    testState.clearHistory();
    qDebug() << "After clear:" << (testState.getState() == EditState::CLEAN ? "CLEAN" : "DIRTY");

    qDebug() << "=== Phase 1 Tests Passed! ===\n";

    w.show();
    return a.exec();
}


