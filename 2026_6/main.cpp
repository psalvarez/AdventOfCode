#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cwchar>
#include <iostream>
#include <fstream>
#include <map>
#include <set>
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
        assert(!out.empty());

        return out;
    }
}

struct Coords
{
    int column;
    int row;
};

class LightGrid
{
public:
    LightGrid(const std::string& instructions)
    {
        std::istringstream dataStream(instructions);

        for (std::string line; std::getline(dataStream, line);)
        {
            std::cout << line << std::endl;
            loadLight(line);
        }

        createMatrixLayout();
    }

    void printLoadedLights()
    {
        for (auto light : idToConnected)
        {
            std::cout << light.first << ": ";
            for (auto i : idToConnected[light.first])
            {
                std::cout << i << "-";
            }
            std::cout << std::endl;
         }
    }

    void printGrid()
    {
        for (auto row : matrixLayout)
        {
            for (auto light : row)
            {
                std::cout << light;
                if (light != row.back())
                    std::cout << "--";
            }
            std::cout << std::endl;
        }
    }

    size_t getMiddleElement()
    {
        const size_t sideSize = matrixLayout.size();
        
        return matrixLayout[sideSize / 2][sideSize / 2];
    }

    Coords find(size_t id) const
    {
        // I could've been a bit more intelligent and stored the matrix coords
        // for each element when creating. Can't be bothered now though.
        const size_t matrixSize = matrixLayout.size();
        for (size_t row = 0; row < matrixSize; ++row)
        {
            for (size_t column = 0; column < matrixSize; ++column)
            {
                if (matrixLayout[row][column] == id)
                {
                    Coords out;
                    out.row = row;
                    out.column = column;
                    return out;
                }
            }
        }
        return Coords{-1, -1};
    }

private:
    void loadLight(const std::string& instruction)
    {
        size_t dashPos = instruction.find('-');
        size_t newId = std::stoi(instruction.substr(0, dashPos)); 
        if (idToConnected.find(newId) == idToConnected.end())
            idToConnected[newId]= std::set<size_t>{};

        size_t begin = dashPos + 1;
        size_t end = begin;
        
        do
        {
            end =  instruction.find(',', end + 1);

            size_t newConnection = std::stoi(instruction.substr(begin, end));

            if (idToConnected.find(newConnection) == idToConnected.end())
                idToConnected[newConnection]= std::set<size_t>{};

            addConnection(newId, newConnection);

            begin = end + 1;
        }
        while(end != std::string::npos);
    }

    void addConnection(size_t from, size_t to)
    {
        assert(idToConnected.find(from) != idToConnected.end());
        assert(idToConnected.find(to) != idToConnected.end());

        idToConnected[from].emplace(to);
        idToConnected[to].emplace(from);

        assert(idToConnected[from].size() <= 4);
        assert(idToConnected[to].size() <= 4);
    }

    void createMatrixLayout()
    {
        // Find a corner and build a row by walking all the way to the other corner
        size_t cornerLight = std::find_if(idToConnected.begin(), idToConnected.end(), [](const auto& item){
            return item.second.size() == 2;
        })->first;

        // Code below builds the top edge
        std::vector<size_t> row{cornerLight};
        size_t currentLight = cornerLight;
        do
        {
            currentLight = nextInEdge(currentLight, row[row.size() - 2]);
            assert(idToConnected[currentLight].size() < 4);
            row.push_back(currentLight);
        }
        while (!isCorner(currentLight));
        matrixLayout.push_back(row);

        // We could probably use a generalisation of the algorithm above to fill
        // the entire matrix. But I don't want to start special-casing edges.

        const size_t gridSideSize = row.size();
        for (size_t rowIdx = 0; rowIdx < gridSideSize - 1; ++rowIdx) // We don't want to run this on the last row
        {
            std::vector<size_t> newRow = generateNextRow(rowIdx);
            assert(newRow.size() == gridSideSize);
            matrixLayout.push_back(newRow);
        }
    }

    std::vector<size_t> generateNextRow(size_t currentRowIdx)
    {
        auto currentRow = matrixLayout[currentRowIdx];
        std::vector<size_t> newRow{};
        for (size_t columnIdx = 0; columnIdx < currentRow.size(); ++columnIdx)
        {
            size_t nextLight = nextLightDown(currentRowIdx, columnIdx);
            newRow.push_back(nextLight);
        }

        return newRow;
    }

    size_t nextLightDown(size_t rowIdx, size_t columnIdx)
    {
        // From all the connections from current light, get the one that is not
        const size_t gridSideSize = matrixLayout[0].size();
        std::cout << "*" << columnIdx << std::endl;
        assert(columnIdx < gridSideSize);
        assert(rowIdx < gridSideSize);
        size_t currentLight = matrixLayout[rowIdx][columnIdx];
        std::cout << "- " <<  currentLight << std::endl;
        for (auto connected : idToConnected[currentLight])
        {
            // Up
            if (rowIdx > 0 && connected == matrixLayout[rowIdx - 1][columnIdx])
                continue;
            // To the right
            if (columnIdx < gridSideSize - 1 && connected == matrixLayout[rowIdx][columnIdx + 1])
                continue;
            // To the left
            if (columnIdx > 0 && connected == matrixLayout[rowIdx][columnIdx - 1])
                continue;

            std::cout << connected << std::endl;
            return connected;
        }
        std::cout << std::endl;

        assert(false);
        return 0;
    }

    // Gets the next light horizontally and to the right.
    size_t nextInEdge(size_t current, size_t previous)
    {
        auto currentConnections = idToConnected[current];

        for (auto next : currentConnections)
        {
            // Check that the next connection is on the edge **and** that we are not going back
            if (idToConnected[next].size() <= 3 && next != previous)
            {
                return next;
            }
        }

        // this point should never be reached
        return current;
    }
    
    bool isCorner(size_t lightIdx)
    {
        return idToConnected[lightIdx].size() == 2;
    }

    // Don't think I'll need this, leaving just in case
    Coords halfPiRotate(const Coords& in)
    {
        const int matrixSize = matrixLayout.size();
        Coords out;
        // I worked this out on paper and you'll have to trust me that this
        // rotates the matrix 90 degrees (counterclockwise)
        out.row = matrixSize - in.column - 1;
        out.column = in.row;
        return out;
    }

    std::map<size_t, std::set<size_t>> idToConnected;
    std::vector<std::vector<size_t>> matrixLayout;
};

std::vector<float> calculateWeights(const Coords& myPoint, const Coords& ref0, const Coords& ref1, const Coords& ref2)
{
    // Again, you'll have to trust me on the math. It's a mixture of pen and
    // paper, Gemini and Wikipedia.
    const float denominator = (ref1.row - ref2.row) * (ref0.column - ref2.column) + (ref2.column - ref1.column) * (ref0.row - ref2.row);
    std::vector<float> weights(3);
    std::cout << "D " << denominator << std::endl;
    // w0
    weights[0] = ((ref1.row - ref2.row) * (myPoint.column - ref2.column) + (ref2.column - ref1.column) * (myPoint.row - ref2.row)) / denominator;
    // w1
    weights[1] = ((myPoint.row - ref2.row) * (ref0.column - ref2.column) + (ref2.column - myPoint.column) * (ref0.row - ref2.row)) / denominator;
    assert(denominator != 0);
    // w2
    weights[2] = 1 - weights[0] - weights[1];


    return weights;
}

// Only works with TestIn1.txt
void transformTest(const LightGrid& grid)
{
    // Transformed coordinates
    Coords oneT{11, 20};
    Coords twoT{10, 22};
    Coords threeT{12, 20};

    Coords one = grid.find(1);
    Coords two = grid.find(2);
    Coords three = grid.find(3);
    Coords myPoint = grid.find(7);
    auto weights = calculateWeights(myPoint, one, two, three);

    std::cout << "Transformed 7: " << oneT.column * weights[0] + twoT.column * weights[1] + threeT.column * weights[2] << ","
                                   << oneT.row * weights[0] + twoT.row * weights[1] + threeT.row * weights[2] << std::endl;
}

void transform(const LightGrid& grid)
{
    // Transformed coordinates
    Coords oneT{47,30};
    Coords twoT{29,59};
    Coords threeT{56,35};

    Coords one = grid.find(1);
    Coords two = grid.find(2);
    Coords three = grid.find(3);
    Coords myPoint = grid.find(2026);
    auto weights = calculateWeights(myPoint, one, two, three);
    
    std::cout << "Weights: " << weights[0] << ","
                             << weights[1] << ","
                             << weights[2] << std::endl;
    std::cout << "O.G. 2026: " << myPoint.column << "," << myPoint.row << std::endl;
    std::cout << "O.G. 3: "    << three.column   << "," << three.row   << std::endl;
    std::cout << "Transformed 2026: " << oneT.column * weights[0] + twoT.column * weights[1] + threeT.column * weights[2] << ","
                                      << oneT.row * weights[0] + twoT.row * weights[1] + threeT.row * weights[2] << std::endl;
}

int main(int argc, char* argv[])
{
    std::string fileName = "TestIn1.txt";
    if (argc > 1)
        fileName = argv[1];

    std::string data = utils::readFile(fileName);
    LightGrid grid(data);
    std::cout << "=============" << std::endl;
    grid.printLoadedLights();
    grid.printGrid();
    std::cout << grid.getMiddleElement() << std::endl;

    // For Part 2, I will use linear/affine algebra. I was going for a different
    // approach, but while laying it all down on paper this other thing became
    // clearer. Basically, any coords in the matrix can be represented based on other 3 coords as barycentric coordinates:
    // Lx = w0*L0 + w1*L1 + w2*L2 (where L0, L1 and L2 are our reference points
    // and wx being the weights). These coords are preserved with scaling,
    // rotations and translations (what we have here). So, as long as our
    // reference points don't land in the same line (cross fingers, but looks
    // like they don't), we should be able to calculate the weights by using the
    // point we want to calculate and our references. Then we can just apply the
    // same weights on the transformed reference points, and we'll get the new
    // one. There is some math for it that involves linear equation systems and
    // Crammers rule, so the code unfortunately will just represent the result.
    if (fileName == "TestIn1.txt")
        transformTest(grid);
    else
        transform(grid);
}
