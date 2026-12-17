#include <cassert>
#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <sstream>
#include <utility>
#include <vector>
#include <variant>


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
    int x;
    int y;
};


enum class InstructionType
{
    EXACT,
    HALFWAY,
    OFFSET
};

struct InstructionData
{
    InstructionType type;
    std::vector<std::string> dependencies;
    std::vector<Coords> additionalCords;
};

namespace parsing
{

    InstructionData parseInstructionOffset(const std::string& instructionLine [[maybe_unused]])
    {
        const size_t commaPos = instructionLine.find(",");
        char xSign = instructionLine[0];
        assert(xSign == '+' || xSign == '-');
        char ySign = instructionLine[commaPos + 1];
        std::cout << ySign << std::endl;
        assert(ySign == '+' || ySign == '-');

        Coords offsetCoords;
        offsetCoords.x = std::stoi(instructionLine.substr(0, commaPos));

        const size_t fromPos = instructionLine.find("from", commaPos);
        offsetCoords.y = std::stoi(instructionLine.substr(commaPos + 1));

        std::string dependency = instructionLine.substr(fromPos + 5);

        return {InstructionType::OFFSET, {dependency}, {offsetCoords}};
    }

    InstructionData parseInstructionExact(const std::string& instructionLine)
    {
        // The first number will be after "at ", position 3.
        // Delimiter is comma
        static const size_t kFirstNumberPos = 3;
        const size_t commaPos = instructionLine.find(",");
        Coords locationCoords;
        locationCoords.x = std::stoi(instructionLine.substr(kFirstNumberPos, commaPos - kFirstNumberPos));
        locationCoords.y = std::stoi(instructionLine.substr(commaPos + 1));

        return {InstructionType::EXACT, {}, {locationCoords}};
    }

    InstructionData parseInstructionHalfway(const std::string& instructionLine)
    {
        static const size_t kBetweenLength = std::string("between").size();
        const std::string kAndString(" and ");
        const size_t andPos =  instructionLine.find(kAndString);
        static const size_t kAndStringSize = kAndString.size();

        std::string first = instructionLine.substr(kBetweenLength + 1, andPos - kBetweenLength - 1);
        std::string second = instructionLine.substr(andPos + kAndStringSize);

        return {InstructionType::HALFWAY, {first, second}, {}};
    }

    std::pair<std::string, InstructionData> parseInstruction(const std::string& fullLine)
    {
        size_t spacePos = fullLine.find(" ");
        std::string name = fullLine.substr(0, spacePos);

        static const size_t kNameToInstructionOffset = 4;
        const std::string instructionSegment = fullLine.substr(spacePos + kNameToInstructionOffset);
        if (instructionSegment[0] == 'a')
        {
            return {name, parseInstructionExact(instructionSegment)};
        }
        else if (instructionSegment[0] == 'b')
        {
            return {name, parseInstructionHalfway(instructionSegment)};
        }

        return {name, parseInstructionOffset(instructionSegment)};
    }
};

class InstructionSet
{
public:
    InstructionSet(const std::string& instructions)
    {
        std::istringstream dataStream(instructions);

        for (std::string line; std::getline(dataStream, line);)
        {
            std::cout << line << std::endl;
            auto parsedInstruction = parsing::parseInstruction(line);
            locationInstructions[parsedInstruction.first] = parsedInstruction.second;
        }
    }

    void printLocations()
    {
        for (auto const& location : locationInstructions)
        {
            std::cout << location.first << std::endl;
            const InstructionData& data = location.second;

            std::cout << "deps: ";
            for (auto dep : data.dependencies)
            {
                std::cout << dep << ",";
            }
            std::cout << std::endl;

            std::cout << "coords: ";
            for (auto coord : data.additionalCords)
            {
                std::cout << coord.x << "," << coord.y << "; ";
            }
            std::cout << std::endl;
        }
    }

private:
    std::map<std::string, InstructionData> locationInstructions;
    std::map<std::string, Coords> resolvedCoordinates;
};

// NEXT UP: write the bloody algorithm

int main(int argc, char* argv[])
{
    std::string fileName = "TestIn1.txt";
    if (argc > 1)
        fileName = argv[1];

    std::string data = utils::readFile(fileName);
    InstructionSet instructions(data);
    instructions.printLocations();
    std::cout << "=============" << std::endl;

}
