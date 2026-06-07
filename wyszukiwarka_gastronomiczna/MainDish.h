#ifndef MAINDISH_H
#define MAINDISH_H
#include "Meal.h"


class MainDish : public Meal
{
public:
    MainDish(std::string name, float price);

    void operator()() override;

    std::string Description() override;
    std::string GetType() override;
};


#endif

