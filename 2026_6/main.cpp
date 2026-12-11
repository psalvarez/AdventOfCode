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

    std::map<size_t, std::set<size_t>> idToConnected;
    std::vector<std::vector<size_t>> matrixLayout;
};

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
    // First, read and store all the Lights and connections. Linked list sounds like a good alternative
    // Lights with 2 connections are in the corner
    // Lights with 3 connections are in the edge
    // Lights with 4 connections are inside
    // How can I determine orientation? (i.e., which edge goes on which direction)
    // How can I determine the endpoints of each edge? I can walk from a corner following only the lights that have 3 connections.
    // I think I'll have to load all the connections and then do some sorting
    // into an actual matrix. Otherwise I don't know how to approach it. And I
    // can determine the grid ordering by finding each line starting from an
    // edge and walking down along the orthogonal edges.
}
