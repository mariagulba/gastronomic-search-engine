#include "Review.h"


Review::Review(int rating, std::string comment)
{
    this->rating = rating;
    this->comment = comment;
}

int Review::GetRating()
{
    return rating;
}

std::string Review::GetComment()
{
    return comment;
}


void Review::PrintDetail()
{
    std::cout << "Ocena: " << rating << " - " << comment << std::endl;
}
