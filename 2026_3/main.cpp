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

class SquareFinder
{
public:
    SquareFinder(const std::vector<std::vector<char>>& inData)
        : forestData(inData)
    {
    }
    virtual int countSquaresFromTree(const int& x, const int& y) = 0;

protected:
    const std::vector<std::vector<char>>& forestData;
};

class SquareFinderOnAxis : public SquareFinder
{
public:
    using SquareFinder::SquareFinder;

    // Counts the number of squares this tree is the top left corner of
    virtual int countSquaresFromTree(const int& x, const int& y) override final
    {
        int squaresInMap = 0;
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

        return squaresInMap;
    }

private:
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
};

class SquareFinderTilted : public SquareFinder
{
public:
    using SquareFinder::SquareFinder;

    // Counts the number of squares this tree is the topmost and leftmost corner of
    // (If there is another vertex at the same height, only look on the right side)
    virtual int countSquaresFromTree(const int& rowIdx, const int& colIdx) override final
    {
        int squaresInMap = 0;
        
        // Traverse south-west: j > y && i <= x
        // If square found, calculate bicoordinate distance (distance on each of coords)
        // Check with x + j and y + i (vertex to the right)
        // Check with x + j + i and y + j + i
        // If all 3, we have a square

        std::cout << "countSquaresFrom " << rowIdx << "," << colIdx << std::endl;
        // r and c are absolute value coordinates
        for (int r = rowIdx + 1; withinRange(0, r); ++r) // Just need to check y coord here
        {
            std::cout << r << std::endl;
            for (int c = 0; (c <= colIdx); ++c)
            {
                int distC = colIdx - c;
                std::cout << r << "," << c << std::endl;
                int distR = r - rowIdx;
                // std::cout << "d " << distR << "," << distC << std::endl;
                if (!withinRange(rowIdx + distR, colIdx - distC) ||
                    !withinRange(rowIdx + distC, colIdx + distR) ||
                    !withinRange(rowIdx + distC + distR, colIdx - distC + distR))
                {
                    // May want to break here, but lazy to think
                    std::cout << "Out of range" << std::endl;
                    continue;
                }
                    
                if ((forestData[rowIdx + distR][colIdx - distC] != '#')) // The cell we are checking
                {
                    std::cout << "No sq1: " << rowIdx + distR << "," << colIdx - distC << " " << forestData[rowIdx + distR][colIdx - distC] << std::endl;
                    continue;
                }

                if (forestData[rowIdx + distC][colIdx + distR] != '#') // The other cell connected to the original vertex
                {
                    std::cout << "No sq2: " << rowIdx + distC << "," << colIdx + distR << " " << forestData[rowIdx + distC][colIdx + distR] << std::endl;
                    continue;
                }

                if (forestData[rowIdx + distC + distR][colIdx - distC + distR] != '#') // Complete opposite vertex
                {
                    std::cout << "No sq3: " << rowIdx + distC + distR << "," << colIdx - distC + distR << " " << forestData[rowIdx + distC + distR][colIdx + distC + distR] << std::endl;
                    continue;
                }

                {
                    std::cout << "Square found: (" << rowIdx << ", " << colIdx << ") ("
                              << rowIdx + distC << ", " << colIdx + distR << ") ("
                              << rowIdx + distR << ", " << colIdx + distC << ") ("
                              << rowIdx + distC + distR << ", " << colIdx + distC + distR << ")" << std::endl;
                    ++squaresInMap;
                }
            }
        }

        return squaresInMap;
    }

private:
    bool withinRange(int r, int c)
    {
        const int columnSize = forestData.size();
        const int rowSize = forestData[0].size();

        // This is confusing, but correct - we don't want the column idx to go
        // beyond the size of a _row_, and likewise for the columns.
        return (c >= 0) && (r >= 0) && (c < rowSize) && (r < columnSize);
    }
};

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
            std::cout << "Computing " << x << "," << y << "->" << cell << std::endl;
            if (cell == '#')
            {
                SquareFinderTilted finder(forestData);
                squaresInMap += finder.countSquaresFromTree(x, y);
            }
        };
        iterateThroughData(computeCell);

        return squaresInMap;
    }

private:
    void iterateThroughData(std::function<void(const int&, const int&)> func)
    {
        for (size_t r = 0; r < forestData.size(); ++r)
        {
            auto row = forestData[r];
            for (size_t c = 0; c < row.size(); ++c)
            {
                func(r, c);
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
