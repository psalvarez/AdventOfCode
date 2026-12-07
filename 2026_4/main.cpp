#include <cassert>
#include <iostream>
#include <fstream>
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

        return out;
    }

    void log([[maybe_unused]] const std::string& message)
    {
        std::cout << message << std::endl;
    }
}

class BarcodeProcessor
{
public:
    void loadBarcode(const std::string& newCode)
    {
        barcodes.push_back(newCode);
    }

    int totalInstructionNumber()
    {
        int totalInstructions = 0;
        for (auto code : barcodes)
        {
            int n = instructionsForBarcode(code);
            totalInstructions += n;
            utils::log("> " + code + ": " + std::to_string(n));
        }

        return totalInstructions;
    }

    void printCodes()
    {
        for (auto code : barcodes)
        {
            utils::log("> " + code);
        }
    }

private:

    int countAllActiveLetters(const std::string& barcode)
    {
        std::set<char> activeLetters;
        for (char c : barcode)
        {
            if (c != '?')
                activeLetters.emplace(c);
        }

        return activeLetters.size();
    }

    int instructionsForBarcode(const std::string& barcode)
    {
        const int minPatternSize = countAllActiveLetters(barcode);
        if (minPatternSize <= 1)
            return 1; // Empty patterns also need at least one instruction

        const int barcodeSize = barcode.size();
        for (int patternSize = minPatternSize; patternSize < barcodeSize; ++patternSize)
        {
            if (isPatternSizeValid(barcode, patternSize))
                return patternSize;
        }

        return barcodeSize;
    }

    bool isPatternSizeValid(const std::string& barcode, const int patternSize)
    {
        // utils::log("isPatternSizeValid(" + std::to_string(patternSize) + ")");
        const int nChunks = (barcode.size() / patternSize) + (barcode.size() % patternSize != 0 ? 1 : 0);
        for (int idx = 0; idx < patternSize; ++idx)
        {
            // utils::log("idx " + std::to_string(idx));
            if (!allChunksCompatibleAtIdx(barcode, idx, nChunks, patternSize))
            {
                utils::log("Incompatible at idx " + std::to_string(idx));
                return false;
            }
        }

        return true;
    }

    bool allChunksCompatibleAtIdx(const std::string& barcode, const int relativeIdx, const int nChunks, const int patternSize)
    {
        char currentLetter = '-';
        for (int chunkIdx = 0; chunkIdx < nChunks; ++chunkIdx)
        {
            const int absoluteIdx = chunkIdx * patternSize + relativeIdx;
            // utils::log("absoluteIdx " + std::to_string(absoluteIdx));
            if (absoluteIdx >= int(barcode.size()))
            {
                // utils::log("absoluteIdx out of bounds");
                // If we reach out of bounds, all the chunks so far have been
                // compatible. The last chunk is just shorter than the pattern.
                return true; 
            }
        
            char letterInChunk = barcode[absoluteIdx];
            if (letterInChunk == '?')
                continue;

            // utils::log(std::to_string(chunkIdx) + ": " + std::string(1, currentLetter) + " vs " + letterInChunk);
            if (currentLetter == '-')
            {
                currentLetter = letterInChunk;
                continue;
            }

            if (currentLetter != letterInChunk)
            {
                return false;
            }
        }

        return true;
    }

protected:
    std::vector<std::string> barcodes;
};

class LongBarcodeProcessor : public BarcodeProcessor
{
public:
    int totalInstructionNumber()
    {
        // A hack, but meh
        std::string fullBarcode = "";
        for (auto barcode : barcodes)
        {
            fullBarcode.append(barcode);
        }

        barcodes.clear();
        barcodes.push_back(fullBarcode);
        utils::log(fullBarcode);
        return BarcodeProcessor::totalInstructionNumber();
    }
};

int main()
{
    std::string data = utils::readFile("./Input.txt");
    std::istringstream dataStream(data);

    LongBarcodeProcessor processor;
    for (std::string line; std::getline(dataStream, line);)
    {
        std::cout << line << std::endl;
        processor.loadBarcode(line);
    }
    std::cout << "============" << std::endl;
    const int total = processor.totalInstructionNumber();
    std::cout << "Total: " << total << std::endl;
    std::cout << "============" << std::endl;
    // Part 1
    // 7230 is too low
    // 10027 is too high
}
