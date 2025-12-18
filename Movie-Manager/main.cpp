#include "mainwindow.h"
#include "moviemanager.h"
#include "movie.h"
#include "person.h"

#include <QApplication>
#include <QDebug>
#include <memory>
#include <chrono>

using namespace std::chrono;

void testMovieManager() {
    qDebug() << "\n=== Testing MovieManager ===\n";
    
    // Create manager
    MovieManager manager;
    
    // Create sample persons
    auto nolan = std::make_shared<Person>("Christopher", "Nolan");
    auto dicaprio = std::make_shared<Person>("Leonardo", "DiCaprio");
    auto bale = std::make_shared<Person>("Christian", "Bale");
    auto hardy = std::make_shared<Person>("Tom", "Hardy");
    
    // Create movies
    auto inception = std::make_shared<Movie>("Inception", year{2010}/July/16);
    inception->setDescription("A thief who steals corporate secrets");
    inception->addGenre(Genre::SCIFI);
    inception->addGenre(Genre::THRILLER);
    inception->setRating(9);
    inception->setViewState(ViewState::WATCHED);
    inception->addDirector(nolan);
    inception->addActor(dicaprio);
    
    auto darkKnight = std::make_shared<Movie>("The Dark Knight", year{2008}/July/18);
    darkKnight->setDescription("Batman faces the Joker");
    darkKnight->addGenre(Genre::ACTION);
    darkKnight->addGenre(Genre::CRIME);
    darkKnight->addGenre(Genre::THRILLER);
    darkKnight->setRating(10);
    darkKnight->setViewState(ViewState::WATCHED);
    darkKnight->addDirector(nolan);
    darkKnight->addActor(bale);
    
    auto dunkirk = std::make_shared<Movie>("Dunkirk", year{2017}/July/21);
    dunkirk->setDescription("Allied soldiers evacuate from Dunkirk");
    dunkirk->addGenre(Genre::WAR);
    dunkirk->addGenre(Genre::HISTORY);
    dunkirk->addGenre(Genre::THRILLER);
    dunkirk->setRating(8);
    dunkirk->setViewState(ViewState::TO_WATCH);
    dunkirk->addDirector(nolan);
    dunkirk->addActor(hardy);
    
    // Test 1: Add movies
    qDebug() << "✓ Test 1: Adding movies";
    int idx1 = manager.addMovie(inception);
    int idx2 = manager.addMovie(darkKnight);
    int idx3 = manager.addMovie(dunkirk);
    
    qDebug() << "  Added at indices:" << idx1 << idx2 << idx3;
    qDebug() << "  Total movies:" << manager.getMovieCount();
    Q_ASSERT(manager.getMovieCount() == 3);
    
    // Test 2: Retrieve movies
    qDebug() << "\n✓ Test 2: Retrieving movies";
    auto retrieved = manager.getMovie(1);
    qDebug() << "  Movie at index 1:" 
             << QString::fromStdString(retrieved->getName());
    Q_ASSERT(retrieved->getName() == "The Dark Knight");
    
    // Test 3: Search by title
    qDebug() << "\n✓ Test 3: Search by title";
    auto searchResults = manager.searchByTitle("dark");
    qDebug() << "  Search 'dark' found:" << searchResults.size() << "movies";
    for (const auto& movie : searchResults) {
        qDebug() << "    -" << QString::fromStdString(movie->getName());
    }
    Q_ASSERT(searchResults.size() == 1);
    
    // Test 4: Filter by genre
    qDebug() << "\n✓ Test 4: Filter by genre";
    auto thrillers = manager.filterByGenre(Genre::THRILLER);
    qDebug() << "  Thriller movies:" << thrillers.size();
    for (const auto& movie : thrillers) {
        qDebug() << "    -" << QString::fromStdString(movie->getName());
    }
    Q_ASSERT(thrillers.size() == 3); // All 3 are thrillers
    
    // Test 5: Filter by view state
    qDebug() << "\n✓ Test 5: Filter by view state";
    auto watched = manager.filterByViewState(ViewState::WATCHED);
    qDebug() << "  Watched movies:" << watched.size();
    Q_ASSERT(watched.size() == 2);
    
    auto toWatch = manager.filterByViewState(ViewState::TO_WATCH);
    qDebug() << "  To-watch movies:" << toWatch.size();
    Q_ASSERT(toWatch.size() == 1);
    
    // Test 6: Remove movie
    qDebug() << "\n✓ Test 6: Remove movie";
    bool removed = manager.removeMovie(1); // Remove Dark Knight
    qDebug() << "  Removed successfully:" << removed;
    qDebug() << "  Remaining movies:" << manager.getMovieCount();
    Q_ASSERT(manager.getMovieCount() == 2);
    
    // Test 7: Signal testing (manual check)
    qDebug() << "\n✓ Test 7: Signal connections";
    QObject::connect(&manager, &MovieManager::movieAdded, [](int index) {
        qDebug() << "  SIGNAL: Movie added at index" << index;
    });
    
    auto interstellar = std::make_shared<Movie>("Interstellar", year{2014}/November/7);
    manager.addMovie(interstellar); // Should trigger signal
    
    qDebug() << "\n=== All MovieManager Tests Passed! ===\n";
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    
    // Run tests
    testMovieManager();
    
    MainWindow w;
    w.show();
    return a.exec();
}
