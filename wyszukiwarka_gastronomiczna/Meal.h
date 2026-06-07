#ifndef DISH_H
#define DISH_H

#include <iostream>

class Meal
{
protected:
    std::string name;
    float price;

public:
    Meal(std::string name, float price);
    virtual void operator()() = 0;
    virtual std::string Description() = 0;
    virtual std::string GetType() = 0;
    float GetPrice();
    std::string GetName();

protected:
    void PrintInfo();
};


#endif

