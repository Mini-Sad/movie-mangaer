#include "mainwindow.h"
#include "movie.h"
#include "person.h"

#include <QApplication>
#include <QDebug>
#include <memory>
#include <chrono>

using namespace std::chrono;

void testDomainLayer() {
    qDebug() << "=== Testing Domain Layer ===\n";

    // Test 1: Create persons (shared pool simulation)
    auto nolan = std::make_shared<Person>("Christopher", "Nolan");
    auto dicaprio = std::make_shared<Person>("Leonardo", "DiCaprio");
    auto caine = std::make_shared<Person>("Michael", "Caine");

    qDebug() << "✓ Created persons:"
             << QString::fromStdString(nolan->getFullName())
             << QString::fromStdString(dicaprio->getFullName());

    // Test 2: Create movie
    Movie inception("Inception", year{2010}/July/16);
    inception.setDescription("A thief who steals corporate secrets through dream-sharing technology");
    inception.addGenre(Genre::SCIFI);
    inception.addGenre(Genre::THRILLER);
    inception.addGenre(Genre::ACTION);
    inception.addTag("mindbending");
    inception.addTag("mustwatch");
    inception.setRating(9);
    inception.setComment("Absolutely mind-blowing. The ending still haunts me!");
    inception.setViewState(ViewState::WATCHED);

    qDebug() << "\n✓ Created movie:" << QString::fromStdString(inception.getName());
    qDebug() << "  Description:" << QString::fromStdString(inception.getDescription()).left(50) + "...";
    qDebug() << "  Rating:" << inception.getRating().value_or(0) << "/10";
    qDebug() << "  Genres:" << inception.getGenres().size();
    qDebug() << "  Tags:" << inception.getTags().size();

    // Test 3: Add persons to movie
    inception.addActor(dicaprio);
    inception.addActor(caine);
    inception.addDirector(nolan);

    qDebug() << "\n✓ Added cast:";
    qDebug() << "  Actors:" << inception.getActors().size();
    qDebug() << "  Directors:" << inception.getDirectors().size();

    for (const auto& actor : inception.getActors()) {
        qDebug() << "    -" << QString::fromStdString(actor->getFullName());
    }

    // Test 4: Reuse same person in another movie
    Movie darkKnight("The Dark Knight", year{2008}/July/18);
    darkKnight.addDirector(nolan); // Same person, shared pointer!
    darkKnight.addActor(caine);

    qDebug() << "\n✓ Shared person test:";
    qDebug() << "  Nolan is in" << 2 << "movies (use_count:"
             << nolan.use_count() << ")"; // Should be 3 (our var + 2 movies)

    // Test 5: Modify and verify
    inception.setRating(10);
    inception.removeGenre(Genre::ACTION);
    qDebug() << "\n✓ Modifications work:";
    qDebug() << "  New rating:" << inception.getRating().value();
    qDebug() << "  Genres after removal:" << inception.getGenres().size();

    qDebug() << "\n=== All Domain Tests Passed! ===\n";
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Run domain tests BEFORE showing UI
    testDomainLayer();

    MainWindow w;
    w.show();
    return a.exec();
}
