#include <cstdio>
#include <iostream>
#include <fstream>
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

#define BUFFER_SIZE 6

class CircularBuffer
{
public:
    CircularBuffer() :
    buffer{'r', 'o', 'y', 'g', 'b', 'v'},
    dist(0),
    pos(0)
    {
    }

    size_t distance()
    {
        return dist;
    }

    void moveToNext(char in)
    {
        do
        {
            ++pos;
            ++dist;
            if (pos >= BUFFER_SIZE)
            {
                pos = 0;
            }
        } while (buffer[pos] != in);

        std::cout << in << " " << dist << std::endl;
    }

private:
    char buffer[BUFFER_SIZE];
    size_t dist;
    size_t pos;
};

void computeRoute(const std::string& route)
{
    // I get a single line, I output the full distance travelled
    CircularBuffer Waypoints;
    for (const char& nextPoint : route)
    {
        Waypoints.moveToNext(nextPoint);
    }

    std::cout << "Route " << route << std::endl;
    std::cout << "Travelled " << Waypoints.distance() << std::endl;
}

int main()
{
    std::string data = utils::readFile("./Input.txt");
    std::istringstream dataStream(data);

    for (std::string line; std::getline(dataStream, line);)
    {
        std::cout << "=====\n";
        computeRoute(line);
    }
}
