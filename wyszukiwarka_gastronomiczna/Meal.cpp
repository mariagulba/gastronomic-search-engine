#include "Meal.h"

Meal::Meal(std::string name, float price)
{
    this->name = name;
    this->price = price;
}

float Meal::GetPrice()
{
    return price;
}

std::string Meal::GetName()
{
    return name;
}

void Meal::PrintInfo()
{
    std::cout << "Nazwa - " << name << " ,Cena - " << price << std::endl;
}
