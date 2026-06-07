#ifndef DRINK_H
#define DRINK_H
#include "Meal.h"


class Drink : public Meal
{
public:
    Drink(std::string name, float price);

    void operator()() override;

    std::string Description() override;
    std::string GetType() override;
};


#endif
