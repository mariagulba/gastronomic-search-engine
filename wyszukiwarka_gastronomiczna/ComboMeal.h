#ifndef COMBOMEAL_H
#define COMBOMEAL_H
#include <list>
#include <memory>

#include "Meal.h"
#include "MyList.h"


class ComboMeal
{
private:
    MyList<std::shared_ptr<Meal> > meals;
public:
    void AddMeal(std::shared_ptr<Meal> meal);
    MyList<std::shared_ptr<Meal>> GetMeals();
    float GetPriceForComboMeal();

};


#endif

