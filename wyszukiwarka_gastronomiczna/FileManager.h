#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <fstream>
#include <iostream>

#include "Restaurant.h"

class FileManager
{
public:
    MyList<std::shared_ptr<Restaurant> > LoadFromFile(std::string fileName);

    void SaveToFile(MyList<std::shared_ptr<Restaurant> >& restaurants, std::string fileName);
};


#endif
