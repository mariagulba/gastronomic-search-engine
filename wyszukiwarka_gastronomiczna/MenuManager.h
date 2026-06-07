
#ifndef MENU_H
#define MENU_H

#include <iostream>

#include "FileManager.h"
#include "Restaurant.h"

class MenuManager
{
private:
    FileManager fileManager;
    MyList<std::shared_ptr<Restaurant> > restaurants;
    MyList<std::shared_ptr<Restaurant> > filteredRestaurants;

public:
    MenuManager();

    void Start();

    void MainMenu();

    void LookForRestaurantsMenu();

    void AllRestaurants();

    void FilterRestaurants();

    void AddRestaurant();

    void FindComboMeal();
};


#endif
