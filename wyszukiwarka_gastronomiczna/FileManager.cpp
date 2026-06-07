#include "FileManager.h"

#include <sstream>
#include <string>

#include "Dessert.h"
#include "Drink.h"
#include "MainDish.h"
#include "Restaurant.h"

MyList<std::shared_ptr<Restaurant> > FileManager::LoadFromFile(std::string fileName)
{
    std::cout << "Wczytuje dane z pliku" << std::endl;
    MyList<std::shared_ptr<Restaurant> > restaurants;
    std::ifstream file(fileName);

    if (!file.is_open())
    {
        std::cout << "Nie mozna otworzyc pliku do odczytu!" << std::endl;
        return restaurants;
    }

    std::string line;

    bool isDiet = false;
    bool isMeal = false;
    bool isReview = false;
    bool newRestaurant = false;
    bool isComboMeal = false;
    std::shared_ptr<Restaurant> restaurant;
    while (std::getline(file, line))
    {
        if (line == "Restauracja")
        {
            newRestaurant = true;
        }
        else if (newRestaurant)
        {
            newRestaurant = false;
            std::string name;
            std::string localization;
            std::string kitchenType;
            std::string deliveryStr;
            bool delivery = false;

            std::stringstream ss(line);
            ss >> name >> localization >> kitchenType >> deliveryStr;
            if (deliveryStr == "1")
                delivery = true;
            restaurant = std::make_shared<Restaurant>(name, localization, kitchenType, delivery);
        }
        else if (line == "Diety")
        {
            isDiet = true;
        }
        else if (isDiet)
        {
            if (line == "Koniec")
            {
                isDiet = false;
                continue;
            }
            restaurant->AddDiet(line);
        }
        else if (line == "Posilki")
        {
            isMeal = true;
        }
        else if (isMeal)
        {
            if (line == "Koniec")
            {
                isMeal = false;
                continue;
            }

            std::string type;
            std::string name;
            float price;
            std::string tmp;
            std::stringstream ss(line);
            ss >> type >> tmp >> name >> tmp >> price;
            type.pop_back();
            std::shared_ptr<Meal> meal;
            if (type == "DanieGlowne")
            {
                meal = std::make_shared<MainDish>(name, price);
            }
            else if (type == "Deser")
            {
                meal = std::make_shared<Dessert>(name, price);
            }
            else if (type == "Napoj")
            {
                meal = std::make_shared<Drink>(name, price);
            }
            restaurant->AddMeal(meal);
        }
        else if (line == "Opinie")
        {
            isReview = true;
        }
        else if (isReview)
        {
            if (line == "Koniec")
            {
                isReview = false;
                continue;
            }

            std::string tmp;
            std::string comment;
            int rating;
            std::stringstream ss(line);
            ss >> tmp >> rating >> tmp >> comment;
            restaurant->AddReview(rating, comment);
        }
        else if (line == "Zestawy")
        {
            isComboMeal = true;
        }
        else if (isComboMeal)
        {
            if (line == "Koniec")
            {
                isComboMeal = false;
                restaurants.PushBack(restaurant);
                continue;
            }
            std::stringstream ss(line);
            std::string tmp;
            std::string mealName;
            ss >> tmp;
            std::shared_ptr<ComboMeal> comboMeal = std::make_shared<ComboMeal>();
            while (ss >> mealName)
            {
                for (int i = 0; i < restaurant->GetMeals().GetSize(); i++)
                {
                    if (restaurant->GetMeals()[i]->GetName() == mealName)
                    {
                        comboMeal->AddMeal(restaurant->GetMeals()[i]);
                        break;
                    }
                }
            }
            restaurant->AddComboMeal(comboMeal);
        }
    }

    file.close();
    return restaurants;
}

void FileManager::SaveToFile(MyList<std::shared_ptr<Restaurant> >& restaurants, std::string fileName)
{
    std::cout << "Zapisuje dane do pliku" << std::endl;
    std::ofstream file(fileName);

    if (!file.is_open())
    {
        std::cout << "Nie mozna otworzyc pliku do zapisu!" << std::endl;
        return;
    }

    for (int i = 0; i < restaurants.GetSize(); i++)
    {
        file << "Restauracja" << std::endl;
        file << restaurants[i]->GetName() << " " << restaurants[i]->GetLocalization() << " " << restaurants[i]->GetKitchenType() <<
            " " << (
                restaurants[i]->GetDelivery() ? "1" : "0") << std::endl;

        // Zapisz diety
        auto diets = restaurants[i]->GetAvailableDiets();
        file << "Diety" << std::endl;
        for (int i = 0; i < diets.GetSize(); i++)
        {
            file << diets[i] << std::endl;
        }
        file << "Koniec" << std::endl;

        // Zapisz posi ki
        auto meals = restaurants[i]->GetMeals();
        file << "Posilki" << std::endl;
        for (int j = 0; j < meals.GetSize(); j++)
        {
            file << meals[j]->Description() << std::endl;
        }
        file << "Koniec" << std::endl;

        // Zapisz opinie
        auto reviews = restaurants[i]->GetReviews();
        file << "Opinie" << std::endl;
        for (int j = 0; j < reviews.GetSize(); j++)
        {
            file << "Ocena: " << reviews[j]->GetRating() << " - " << reviews[j]->GetComment() << std::endl;
        }
        file << "Koniec" << std::endl;

        //Zapisz zestawy
        auto comboMeals = restaurants[i]->GetComboMeals();
        file << "Zestawy" << std::endl;
        for (int j = 0; j < comboMeals.GetSize(); j++)
        {
            file << "Zestaw: ";
            for (int k = 0; k < comboMeals[j]->GetMeals().GetSize(); k++)
            {
                file << comboMeals[j]->GetMeals()[k]->GetName() << " ";
            }
            file << std::endl;
        }
        file << "Koniec" << std::endl;
    }

    file.close();
}
