#ifndef USERREVIEW_H
#define USERREVIEW_H

#include <QString>
#include <optional>

class UserReview
{
public:
    UserReview();
private:
//    ViewState viewState; // TODO add enum
    std::optional<int> rating;
    QString comment;
};

#endif // USERREVIEW_H
