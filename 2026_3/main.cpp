#include <iostream>
#include <fstream>
#include <functional>
#include <string>
#include <sstream>
#include <vector>

namespace utils
{
    std::string readFile(const std::string& fileName)
    {
        std::ifstream inFile(fileName);
        std::string line;
        std::string out;

        // Read and populate
        while (std::getline(inFile, line))
        {
            out.append(line);
            out.append("\n");
        }

        return out;
    }
}

class ForestMap
{
public:
    void loadRow(const std::string& newRow)
    {
        forestData.push_back(std::vector<char>(newRow.begin(), newRow.end()));
    }

    void printFullMap()
    {
        auto printCell = [this](const int& x, const int& y) {
            char newCell = '@';
            const char cell = forestData[x][y];
            if (cell != '#')
                newCell = '_';

            std::cout << newCell;
        };
        
        iterateThroughData(printCell);
    }

    int calculateSquares()
    {
        squaresInMap = 0;
        auto computeCell = [this](const int& x, const int& y) {
            const char cell = forestData[x][y];
            std::cout << "computing " << x << y << std::endl;
            if (cell == '#')
                countSquaresFromTreePt1(x, y);
        };
        iterateThroughData(computeCell);

        return squaresInMap;
    }

private:
    // Counts the number of squares this tree is the top left corner of
    void countSquaresFromTreePt1(const int& x, const int& y)
    {
        // Distance to next tree "east"
        auto row = forestData[x];
        for (size_t dist = 1; (x + dist < row.size() && y + dist < forestData.size()); ++dist)
        {
            if ((isThereTreeEast(x, y, static_cast<int>(dist))) &&
                (isThereTreeSouth(x, y, static_cast<int>(dist))) &&
                (isThereTreeSouthEast(x, y, static_cast<int>(dist))))
            {
                std::cout << "square from " << x << "," << y << " - " << dist << std::endl;
                ++squaresInMap;
            }
        }
    }

    bool isThereTreeEast(const int& x, const int& y, const int& dist)
    {
        return forestData[x][y + dist] == '#';
    }

    bool isThereTreeSouth(const int& x, const int& y, const int& dist)
    {
        return forestData[x + dist][y] == '#';
    }

    bool isThereTreeSouthEast(const int& x, const int& y, const int& dist)
    {
        return forestData[x + dist][y + dist] == '#';
    }

    void iterateThroughData(std::function<void(const int&, const int&)> func)
    {
        for (size_t i = 0; i < forestData.size(); ++i)
        {
            auto row = forestData[i];
            for (size_t j = 0; j < row.size(); ++j)
            {
                func(i, j);
            }
            std::cout << std::endl;
        }
    }    

    int squaresInMap;
    std::vector<std::vector<char>> forestData;
};

int main()
{
    std::string data = utils::readFile("./Input.txt");
    std::istringstream dataStream(data);

    ForestMap map;
    for (std::string line; std::getline(dataStream, line);)
    {
        std::cout << line << std::endl;
        map.loadRow(line);
    }
    std::cout << "============" << std::endl;

    map.printFullMap();
    std::cout << "============" << std::endl;

    const int totalSquares = map.calculateSquares();
    std::cout << "Squares found: " << totalSquares << std::endl;
}
