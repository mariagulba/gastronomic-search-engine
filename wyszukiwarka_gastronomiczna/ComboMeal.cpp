#include "ComboMeal.h"

void ComboMeal::AddMeal(std::shared_ptr<Meal> meal)
{
    meals.PushBack(meal);
}

MyList<std::shared_ptr<Meal>> ComboMeal::GetMeals()
{
    return meals;
}

float ComboMeal::GetPriceForComboMeal()
{
    float sum = 0;
    for (int i = 0; i < meals.GetSize(); i++)
    {
        sum += meals[i]->GetPrice();
    }
    return sum;
}
