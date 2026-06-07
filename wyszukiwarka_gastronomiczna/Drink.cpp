#include "Drink.h"

#include <sstream>

Drink::Drink(std::string name, float price) : Meal(name, price)
{
}

void Drink::operator()()
{
    std::cout << "Napoj:";
    Meal::PrintInfo();
}

std::string Drink::Description()
{
    std::ostringstream ss;
    ss << "Napoj, Nazwa " << name << " ,Cena  " << price;
    return ss.str();
}

std::string Drink::GetType()
{
    return "Napoj";
}
