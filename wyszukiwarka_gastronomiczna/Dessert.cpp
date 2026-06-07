#include "Dessert.h"

#include <sstream>

Dessert::Dessert(std::string name, float price) : Meal(name, price)
{
}

void Dessert::operator()()
{
    std::cout << "Danie glowne:";
    Meal::PrintInfo();
}

std::string Dessert::Description()
{
    std::ostringstream ss;
    ss << "Deser, Nazwa " << name << " ,Cena  " << price;
    return ss.str();
}

std::string Dessert::GetType()
{
    return "Deser";
}
