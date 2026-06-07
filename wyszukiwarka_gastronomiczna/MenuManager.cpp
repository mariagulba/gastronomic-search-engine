#include "MenuManager.h"

#include <sstream>

#include "ComboMeal.h"
#include "Dessert.h"
#include "Drink.h"
#include "MainDish.h"

MenuManager::MenuManager()
{
    fileManager = FileManager();
}


void MenuManager::Start()
{
    restaurants = fileManager.LoadFromFile("restauracje.txt");
    MainMenu();
    fileManager.SaveToFile(restaurants, "restauracje.txt");
}


void MenuManager::MainMenu()
{
    while (true)
    {
        std::string choice;
        std::cout << "Witaj w Wyszukiwarce Gastronomicznej!" << std::endl;
        std::cout << "Wybierz opcje:" << std::endl;
        std::cout << "1. Przegladaj restauracje" << std::endl;
        std::cout << "2. Dodaj nowa restauracje" << std::endl;
        std::cout << "3. Znajdz zestaw w restauracji" << std::endl;
        std::cout << "4. Wyjdz z programu" << std::endl;
        std::cout << "wpisz liczbe od 1 do 4: ";

        std::cin >> choice;

        if (choice == "1")
        {
            LookForRestaurantsMenu();
        }
        else if (choice == "2")
        {
            AddRestaurant();
        }
        else if (choice == "3")
        {
            FindComboMeal();
        }
        else if (choice == "4")
        {
            std::cout << "Opuszczasz program" << std::endl;
            return;
        }
        else
        {
            std::cout << "Nie ma takiej opcji" << std::endl;
        }
    }
}

void MenuManager::LookForRestaurantsMenu()
{
    filteredRestaurants = restaurants;
    while (true)
    {
        std::string choice;
        std::cout << "Wybierz opcje przegladania:" << std::endl;
        std::cout << "1. Przegladaj wszystkie restauracje" << std::endl;
        std::cout << "2. Filtruj restauracje" << std::endl;
        std::cout << "3. Wroc do menu glownego" << std::endl;
        std::cout << "wpisz liczbe od 1 do 3: ";

        std::cin >> choice;

        if (choice == "1")
        {
            AllRestaurants();
        }
        else if (choice == "2")
        {
            FilterRestaurants();
        }
        else if (choice == "3")
        {
            return;
        }
        else
        {
            std::cout << "Nie ma takiej opcji" << std::endl;
        }
    }
}


void MenuManager::AllRestaurants()
{
    while (true)
    {
        std::cout << "Oto wszystkie filtrowane restauracje" << std::endl;
        std::cout << "Wpisz numer restauracji, aby wyswietlic szczegoly lub 0 by wrocic" << std::endl;
        int i = 1;
        for (int j = 0; j < filteredRestaurants.GetSize(); j++)
        {
            std::cout << i << ". ";
            (*filteredRestaurants[j])();
            i++;
        }
        int input = 0;
        std::string choosen;
        std::cin >> choosen;
        std::stringstream ss(choosen);
        ss >> input;
        if (input == 0)
            return;
        else if (input < 0 || input > filteredRestaurants.GetSize())
        {
            std::cout << "Nie ma takiej restauracji" << std::endl;
            return;
        }
        else
        {
            i = 1;
            for (int j = 0; j < filteredRestaurants.GetSize(); j++)
            {
                if (i == input)
                {
                    filteredRestaurants[j]->PrintDetails();
                    break;
                }
                i++;
            }
        }
    }
}

void MenuManager::FilterRestaurants()
{
    std::string name, location, kitchenType, mealType, dietType;
    bool delivery = false;
    float minRating = -1;

    std::cout << "Prosze podac kryteria wyszukiwania, w przypadku braku wpisz koniec:" << std::endl;

    std::cout << "Nazwa restauracji (opcjonalnie): ";
    std::cin >> name;

    std::cout << "Lokalizacja (opcjonalnie): ";
    std::cin >> location;

    std::cout << "Rodzaj kuchni (opcjonalnie): ";
    std::cin >> kitchenType;

    std::cout << "Typ dania (opcjonalnie): ";
    std::cin >> mealType;

    std::cout << "Dostepnosc dostawy (tak/nie, opcjonalnie): ";
    std::string deliveryInput;
    std::cin >> deliveryInput;
    if (deliveryInput == "tak")
    {
        delivery = true;
    }
    else if (deliveryInput == "nie")
    {
        delivery = false;
    }

    std::cout << "Rodzaj diety (opcjonalnie): ";
    std::cin >> dietType;

    std::cout << "Ocena minimalna (opcjonalnie): ";
    std::string ratingInput;
    std::cin >> ratingInput;
    std::cout << ratingInput << std::endl;
    if (ratingInput != "koniec")
    {
        minRating = std::stof(ratingInput);
    }

    MyList<std::shared_ptr<Restaurant> > copyRestaurants;


    for (int i = 0; i < filteredRestaurants.GetSize(); i++)
    {
        if (name != "koniec" && filteredRestaurants[i]->GetName() != name) continue;
        if (location != "koniec" && filteredRestaurants[i]->GetLocalization() != location) continue;
        if (kitchenType != "koniec" && filteredRestaurants[i]->GetKitchenType() != kitchenType) continue;
        if (mealType != "koniec")
        {
            bool foundMeal = false;
            for (int j = 0; j < filteredRestaurants[i]->GetMeals().GetSize(); j++)
            {
                if (filteredRestaurants[i]->GetMeals()[j]->GetType() == mealType)
                {
                    foundMeal = true;
                    break;
                }
            }
            if (!foundMeal) continue;
        }
        if (deliveryInput != "koniec" && filteredRestaurants[i]->GetDelivery() != delivery) continue;
        if (dietType != "koniec")
        {
            bool foundDiet = false;
            MyList<std::string> diets = filteredRestaurants[i]->GetAvailableDiets();
            for (int i = 0; i < diets.GetSize(); i++)
            {
                if (dietType == diets[i])
                {
                    foundDiet = true;
                    break;
                }
            }
            if (!foundDiet) continue;
        }
        if (minRating != -1 && filteredRestaurants[i]->AvgRating() < minRating) continue;

        copyRestaurants.PushBack(filteredRestaurants[i]);
    }
    filteredRestaurants = copyRestaurants;
}

void MenuManager::AddRestaurant()
{
    std::string name, location, kitchenType;
    bool delivery;

    std::cout << "Dodawanie nowej restauracji:" << std::endl;
    std::cout << "Prosze podac nastêpujace informacje:" << std::endl;
    // Nazwa
    std::cout << "Nazwa restauracji: ";
    std::cin >> name;
    // Lokalizacja
    std::cout << "Lokalizacja: ";
    std::cin >> location;
    // Rodzaj kuchni
    std::cout << "Rodzaj kuchni: ";
    std::cin >> kitchenType;
    // Opcja dostawy
    std::cout << "Opcje dostawy (tak lub nie): ";
    std::string choice;
    std::cin >> choice;
    if (choice == "tak")
    {
        delivery = true;
    }
    else if (choice == "nie")
    {
        delivery = false;
    }
    else
    {
        std::cout << "Nie ma takiego wyboru" << std::endl;
        std::cout << "Anulowanie dodawania restauracji" << std::endl;
        return;
    }

    auto restaurant = std::make_shared<Restaurant>(name, location, kitchenType, delivery);

    // Dostêpne diety
    while (true)
    {
        std::cout << "Wpisz koniec by zakonczyc wpisywanie diet" << std::endl;
        std::cout << "Podaj diete:";
        std::string diet;
        std::cin >> diet;
        if (diet == "koniec")
        {
            break;
        }
        restaurant->AddDiet(diet);
    }
    // Menu
    while (true)
    {
        std::cout << "Wpisz koniec by zakonczyc wpisywanie pozycji menu" << std::endl;
        std::cout << "Podaj nazwe dania:";
        std::string name;
        std::cin >> name;
        if (name == "koniec")
        {
            break;
        }
        float price;
        std::cout << "Podaj cene:";
        if (!(std::cin >> price))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Niepoprawna cena zostala podana" << std::endl;
            continue;
        }
        std::string type;
        std::cout << "Podaj typ dania:" << std::endl;
        std::cout << "1. Danie glowne" << std::endl;
        std::cout << "2. Deser" << std::endl;
        std::cout << "3. Napoj" << std::endl;
        std::cin >> type;
        std::shared_ptr<Meal> meal;
        if (type == "1")
        {
            meal = std::make_shared<MainDish>(name, price);
        }
        else if (type == "2")
        {
            meal = std::make_shared<Dessert>(name, price);
        }
        else if (type == "3")
        {
            meal = std::make_shared<Drink>(name, price);
        }
        else
        {
            std::cout << "Nie ma takiego typu dania" << std::endl;
            continue;
        }

        std::cout << "Dodano nowy posilek" << std::endl;
        restaurant->AddMeal(meal);
    }
    // Opinie klientów
    while (true)
    {
        std::cout << "Wpisz koniec by zakonczyc wpisywanie recenzji" << std::endl;
        std::cout << "Podaj komentarz recenzji: ";
        std::string comment;
        std::cin >> comment;
        if (comment == "koniec")
        {
            break;
        }
        int rating;
        std::cout << "Podaj ocene: ";
        if (!(std::cin >> rating))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Niepoprawna ocena zostala podana" << std::endl;
            continue;
        }

        std::cout << "Dodano nowa recenzje" << std::endl;
        restaurant->AddReview(rating, comment);
    }
    // Dostepne zestawy
    std::shared_ptr<ComboMeal> comboMeal = std::make_shared<ComboMeal>();
    while (true)
    {
        std::cout << "Wpisz 0 by zakonczyc dodawanie zestawow" << std::endl;
        std::cout << "Podaj numer pozycji, by dodac do zestawu: " << std::endl;
        int i = 1;
        for (int j = 0; j < restaurant->GetMeals().GetSize(); j++)
        {
            std::cout << i << ". " << restaurant->GetMeals()[j]->GetName() << std::endl;
            i++;
        }
        std::string input;
        std::cin >> input;
        if (input == "0")
        {
            if (comboMeal->GetMeals().GetSize() > 0)
                restaurant->AddComboMeal(comboMeal);

            break;
        }
        i = 1;

        for (int j = 0; j < restaurant->GetMeals().GetSize(); j++)
        {
            if (std::to_string(i) == input)
            {
                comboMeal->AddMeal(restaurant->GetMeals()[j]);
                break;
            }
            i++;
        }
    }

    // Zatwierdzenie
    std::cout << "Wpisz tak by potwierdzic dodanie restauracji" << std::endl;
    std::cout << "Inny znak spowoduje anulowanie dodawania" << std::endl;
    std::string confirmation;
    std::cin >> confirmation;
    if (confirmation == "tak")
    {
        restaurants.PushBack(restaurant);
        std::cout << "Pomyslnie dodano restauracje" << std::endl;
    }
    else
    {
        std::cout << "Anulowano dodawanie restauracji" << std::endl;
    }
}

void MenuManager::FindComboMeal()
{
    std::string mealType, kitchenType;
    float minPrice = 0;
    float maxPrice = 0;
    std::string min, max;

    std::cout << "Prosz podac kryteria wyszukiwania zestawu, w przypadku braku wpisz koniec:" << std::endl;

    std::cout << "Typ dan (opcjonalnie): ";
    std::cin >> mealType;

    std::cout << "Rodzaj diety (opcjonalnie): ";
    std::cin >> kitchenType;

    std::cout << "Maksymalna cena (opcjonalnie): ";
    std::cin >> max;

    std::cout << "Minimalna cena (opcjonalnie): ";
    std::cin >> min;

    if (min != "koniec")
        minPrice = std::stof(min);
    if (max != "koniec")
        maxPrice = std::stof(max);

    std::cout << "Oto znaleznione zestawy, wpisz 0 aby wrocic" << std::endl;

    for (int i = 0; i < restaurants.GetSize(); i++)
    {
        for (int j = 0; j < restaurants[i]->GetComboMeals().GetSize(); j++)
        {
            float price = restaurants[i]->GetComboMeals()[j]->GetPriceForComboMeal();
            if (minPrice != 0)
            {
                if (minPrice > price)
                    continue;
            }
            if (maxPrice != 0)
            {
                if (maxPrice < price)
                    continue;
            }
            bool toPrint = false;
            if (mealType == "koniec")
                toPrint = true;
            else if (mealType != "koniec")
                for (int k = 0; k < restaurants[i]->GetComboMeals()[j]->GetMeals().GetSize(); k++)
                {
                    if (mealType == restaurants[i]->GetComboMeals()[j]->GetMeals()[k]->GetType())
                    {
                        toPrint = true;
                        break;
                    }
                }
            if (toPrint)
            {
                std::cout << "Zestaw: ";
                for (int k = 0; k < restaurants[i]->GetComboMeals()[j]->GetMeals().GetSize(); k++)
                {
                    std::cout << restaurants[i]->GetComboMeals()[j]->GetMeals()[k]->GetName() << " ";
                }
                std::cout << " - " << restaurants[i]->GetComboMeals()[j]->GetPriceForComboMeal() << std::endl;
            }
        }
    }
}
