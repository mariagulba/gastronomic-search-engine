#ifndef OPINION_H
#define OPINION_H

#include <iostream>

class Review
{
private:
    int rating;
    std::string comment;

public:
    Review(int rating, std::string comment);

    int GetRating();
    std::string GetComment();

    void PrintDetail();
};


#endif

