#include "Restaurant.h"

Restaurant::Restaurant(std::string name, std::string localization, std::string kitchenType, bool delivery)
{
    this->name = name;
    this->localization = localization;
    this->kitchenType = kitchenType;
    this->delivery = delivery;
}

void Restaurant::operator()()
{
    std::cout << "Nazwa: " << name << ", Lokalizacja: " << localization << ", Kuchnia: " << kitchenType << ", Ocena: "
        << AvgRating() << std::endl;
}

void Restaurant::PrintDetails()
{
    std::cout << "Szczegoly restauracji " << name << ":" << std::endl;
    std::cout << "- Lokalizacja: " << localization << std::endl;
    std::cout << "- Rodzaj kuchni: " << kitchenType << std::endl;
    std::cout << "- Ocena: " << AvgRating() << std::endl;
    if (delivery)
        std::cout << "- Dostepnosc dostawy: tak" << std::endl;
    else
        std::cout << "- Dostepnosc dostawy: nie" << std::endl;
    std::cout << "- Dostepne diety: " << std::endl;
    for (int i = 0; i < availableDiets.GetSize(); i++)
    {
        std::cout << "  - " << availableDiets[i] << std::endl;
    }

    std::cout << "Menu:" << std::endl;
    int i = 1;
    for (int j = 0; j < meals.GetSize(); j++)
    {
        std::cout << i << ". ";
        (*meals[j])();
        i++;
    }

    std::cout << "Opinie klientow:" << std::endl;
    i = 1;
    for (int j = 0; j < reviews.GetSize(); j++)
    {
        std::cout << i << ". ";
        reviews[j]->PrintDetail();
        i++;
    }

    std::cout << "Zestawy: " << std::endl;
    i = 1;

    for (int j = 0; j < comboMeals.GetSize(); j++)
    {
        std::cout << i << ". ";
        for (int k = 0; k < comboMeals.GetSize(); k++)
        {
            std::cout << meals[k]->GetName() << " ";
        }
        std::cout << " - " << comboMeals[j]->GetPriceForComboMeal() << std::endl;
    }

    std::cout << "Wpisz 0, aby wrocic do listy restauracji" << std::endl;
    std::string input;
    std::cin >> input;
    if (input == "0")
        return;
}

void Restaurant::AddReview(int rating, std::string comment)
{
    auto review = std::make_shared<Review>(rating, comment);
    reviews.PushBack(review);
}


void Restaurant::AddMeal(std::shared_ptr<Meal> meal)
{
    meals.PushBack(meal);
}


void Restaurant::AddDiet(std::string diet)
{
    availableDiets.PushBack(diet);
}

std::string Restaurant::GetName()
{
    return name;
}

std::string Restaurant::GetLocalization()
{
    return localization;
}

std::string Restaurant::GetKitchenType()
{
    return kitchenType;
}

MyList<std::string> Restaurant::GetAvailableDiets()
{
    return availableDiets;
}

bool Restaurant::GetDelivery()
{
    return delivery;
}


MyList<std::shared_ptr<Meal> > Restaurant::GetMeals()
{
    return meals;
}

MyList<std::shared_ptr<Review> > Restaurant::GetReviews()
{
    return reviews;
}

MyList<std::shared_ptr<ComboMeal> > Restaurant::GetComboMeals()
{
    return comboMeals;
}

void Restaurant::AddComboMeal(std::shared_ptr<ComboMeal> comboMeal)
{
    comboMeals.PushBack(comboMeal);
}


float Restaurant::AvgRating()
{
    float avgRating = 0;
    int sum = 0;
    for (int i = 0; i < reviews.GetSize(); i++)
    {
        avgRating += reviews[i]->GetRating();
        sum++;
    }
    if (sum == 0)
        return 0;
    return (avgRating / sum);
}
