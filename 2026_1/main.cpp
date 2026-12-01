#include <algorithm>
#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <vector>


struct Item
{
    int ID=-1;
    int Appearances=0;
};

int main()
{
    std::ifstream InFile("./2026_1/Input.txt");
    std::string Input;

    std::map<std::string, int> IDMap;

    // Read and populate
    while (std::getline(InFile, Input))
    {
        if(IDMap.find(Input) == IDMap.end())
            IDMap[Input] = 0;

        ++(IDMap[Input]);
        std::cout << Input << " " << IDMap[Input] << std::endl;
    }

    // Convert to vector and sort
    std::vector<Item> IDList;
    for (auto const& item : IDMap)
    {
        Item New;
        New.ID = atoi(item.first.c_str()); 
        New.Appearances = item.second; 

        IDList.push_back(New);
    }

    auto lessAppearance = [](Item First, Item Second)
    {
        return First.Appearances > Second.Appearances;
    };

    std::cout << "===========" << std::endl;
    std::sort(IDList.begin(), IDList.end(), lessAppearance);
    for (const Item& item : IDList)
    {
        std::cout << item.ID << " " << item.Appearances << std::endl;
    }

    // Multiply top three IDs
    std::cout << IDList[0].ID * IDList[1].ID * IDList[2].ID << std::endl;

    // Get least common IDs
    std::cout << "===========" << std::endl;
    const int NItems = IDList.size();
    std::cout << IDList[NItems - 1].ID * IDList[NItems - 2].ID * IDList[NItems - 3].ID << std::endl;
}
