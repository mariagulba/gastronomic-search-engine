#ifndef RESTAURANT_H
#define RESTAURANT_H

#include <iostream>

#include "ComboMeal.h"
#include "Meal.h"
#include "MyList.h"
#include "Review.h"

class Restaurant
{
private:
    std::string name;
    std::string localization;
    std::string kitchenType;
    bool delivery;
    MyList<std::string> availableDiets;
    MyList<std::shared_ptr<Review> > reviews;
    MyList<std::shared_ptr<Meal> > meals;
    MyList<std::shared_ptr<ComboMeal> > comboMeals;

public:
    Restaurant(std::string name, std::string localization, std::string kitchenType, bool delivery);


    void operator()();

    void PrintDetails();

    void AddReview(int rating, std::string comment);

    void AddMeal(std::shared_ptr<Meal> meal);

    void AddDiet(std::string diet);

    std::string GetName();

    std::string GetLocalization();

    std::string GetKitchenType();

    MyList<std::string> GetAvailableDiets();

    bool GetDelivery();

    MyList<std::shared_ptr<Meal> > GetMeals();

    MyList<std::shared_ptr<Review> > GetReviews();

    void AddComboMeal(std::shared_ptr<ComboMeal> comboMeal);

    MyList<std::shared_ptr<ComboMeal> > GetComboMeals();

    float AvgRating();
};


#endif
