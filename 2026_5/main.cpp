#include <algorithm>
#include <cassert>
#include <iostream>
#include <fstream>
#include <memory>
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

class Control
{
public:
    // Control has the command parameters already loaded. `input` is what's on
    // the Microwave screen, `output` is what we get.
    virtual std::set<int> execute(const std::set<int>& inputSet)
    {
        // Ideally, we would do SIMD on this. Maybe something to play with in the future.
        std::set<int> output;
        for (int i : inputSet)
        {
            int newValue = execute(i);
            if (!tooManyDigits(newValue))
                output.emplace(newValue);
        }

        return output;
    }

    virtual int execute(int in) const = 0;

private:
    bool tooManyDigits(int input)
    {
        return input / 10000 >= 1;
    }   
};

class Append : public Control
{
public:
    Append(const std::string& input)
    {
        param = std::atoi(&input[1]);
    };

    virtual int execute(int in) const override
    {
        return in * 10 + param;
    }

private:
    int param;
};

class Multiply : public Control
{
public:
    Multiply(const std::string& input)
    {
        param = std::atoi(&input[2]);
    };

    virtual int execute(int in) const override
    {
        return in * param;
    }

private:
    int param;
};

class Divide : public Control
{
public:
    Divide(const std::string& input)
    {
        param = std::atoi(&input[2]);
    };

    virtual int execute(int in) const override
    {
        return in / param;
    }

private:
    int param;
};

class Replace : public Control
{
public:
    Replace(const std::string& input)
    {
        from = input[1];
        to = input[4];
    };

    virtual int execute(int in) const override
    {
        // utils::log("Replace");
        std::string outStr = std::to_string(in);
        // utils::log(outStr);
        std::replace(outStr.begin(), outStr.end(), from, to);
        return std::stoi(outStr);
    }

private:
    char from, to;
};

class Octal : public Control
{
public:
    virtual int execute(int in) const override
    {
        // Probably a VERY inefficient way of doing it, but I wanted to play with streams.
        // utils::log("Octal");
        std::ostringstream octal;
        octal << std::oct << in;
        return std::stoi(octal.str());
    }
};

class Backspace : public Control
{
public:
    virtual int execute(int in) const override
    {
        return in / 10;
    }
};



class ControlCollection
{
public:
    void loadControls(const std::string& input)
    {
        // Split by spaces
        const std::string delimiter = " ";
        size_t pos = 0;
        while (pos < input.size())
        {
            size_t nextPos = input.find(delimiter, pos);
            if (nextPos == std::string::npos)
            {
                nextPos = input.size();
            }

            std::string singleInstruction = input.substr(pos, nextPos - pos);
            std::cout << pos << "-" << nextPos << " " << singleInstruction << std::endl;
            auto newControl = createControl(singleInstruction);
            loadedControls.push_back(std::move(newControl));

            pos = nextPos + 1;
        }
    }

    std::set<int> getNumbersWithinPresses(size_t nPresses)
    {
        std::set<int> fullOutput{0};
        for (size_t p = 0; p < nPresses; ++p)
        {
            // This could be more efficient by only executing on the _new_
            // values, but can't be bothered.
            std::cout << "Press " << p << std::endl;
            std::set<int> stepOutput = executeAllControls(fullOutput);
            fullOutput.merge(stepOutput);
        }

        return fullOutput;
    }

    std::set<int> getNumbersWithinAnyPresses()
    {
        std::set<int> fullOutput{0};
        std::set<int> previousOutput(fullOutput);
        size_t p = 0; // Just really needed for logging
        do
        {
            previousOutput = fullOutput;
            std::cout << "Press " << p << std::endl;
            std::set<int> stepOutput = executeAllControls(fullOutput);
            fullOutput.merge(stepOutput);
            ++p;
        }
        while(previousOutput != fullOutput);

        return fullOutput;
    }

private:

    std::set<int> executeAllControls(const std::set<int>& inputs)
    {
        std::set<int> fullOutput;

        for (auto& c : loadedControls)
        {
            std::set<int> output;
            output = c->execute(inputs);

            fullOutput.merge(output);
        }

        /*
        for (auto i : fullOutput)
        {
            std::cout << std::to_string(i) << " ";
        }
        */

        return fullOutput;
    }
    
    std::unique_ptr<Control> createControl(const std::string& controlStr)
    {
        if (controlStr.find("*") != std::string::npos)
        {
            return std::unique_ptr<Control>(new Multiply(controlStr));
        }
        else if (controlStr.find("/") != std::string::npos)
        {
            return std::unique_ptr<Control>(new Divide(controlStr));
        }
        else if (controlStr.find("->") != std::string::npos)
        {
            return std::unique_ptr<Control>(new Replace(controlStr));
        }
        else if (controlStr.find("oct") != std::string::npos)
        {
            return std::unique_ptr<Control>(new Octal());
        }
        else if (controlStr.find("bksp") != std::string::npos)
        {
            return std::unique_ptr<Control>(new Backspace());
        }
        else
        {
            return std::unique_ptr<Control>(new Append(controlStr));
        }
    }

    std::vector<std::unique_ptr<Control>> loadedControls;
};

void earlyTest()
{
    Replace r("[1->9]");
    std::cout << r.execute(0) << std::endl;
}

int main()
{
    std::string data = utils::readFile("./Input.txt");
    std::istringstream dataStream(data);

    // N.B. For this problem, I could simply hardcode my controls and save the
    // loading. Probably best to implement them though.
    ControlCollection controls;
    for (std::string line; std::getline(dataStream, line);)
    {
        std::cout << line << std::endl;
        controls.loadControls(line);
    }

    std::set<int> results = controls.getNumbersWithinAnyPresses();
    int total = 0;
    for (auto n : results)
    {
        total += n;
        // std::cout << n << std::endl;
    }
    
    std::cout << total << std::endl;

    std::cout << "============" << std::endl;
}
