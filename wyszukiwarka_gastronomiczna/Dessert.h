#ifndef DESSERT_H
#define DESSERT_H
#include "Meal.h"


class Dessert : public Meal
{
public:
    Dessert(std::string name, float price);

    void operator()() override;

    std::string Description() override;

    std::string GetType() override;
};


#endif
