#include "MainDish.h"

#include <sstream>

MainDish::MainDish(std::string name, float price) : Meal(name, price)
{
}

void MainDish::operator()()
{
    std::cout << "Danie glowne:";
    Meal::PrintInfo();
}

std::string MainDish::Description()
{
    std::ostringstream ss;
    ss << "DanieGlowne, Nazwa " << name << " ,Cena  " << price;
    return ss.str();
}

std::string MainDish::GetType()
{
    return "Danie Glowne";
}
