#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <string>
#include <fstream>

// ============================================================
// RAII File Manager
// ============================================================

class FileHandle
{
private:
    std::FILE* file_;

public:

    // Resource acquisition
    explicit FileHandle(const char* filename)
        : file_(std::fopen(filename, "w"))
    {
        if (file_ == nullptr)
        {
            throw std::runtime_error("Failed to open file");
        }

        std::cout << "[RAII] File opened: "
                  << filename << '\n';
    }


    // Resource release
    ~FileHandle()
    {
        if (file_ != nullptr)
        {
            std::fclose(file_);

            std::cout << "[RAII] File closed\n";
        }
    }


    // Prevent copying for now.
    // We will study copy semantics later.

    FileHandle(const FileHandle&) = delete;

    FileHandle& operator=(const FileHandle&) = delete;


    // Write data
    void write_line(const std::string& text)
    {
        if (std::fputs(text.c_str(), file_) == EOF ||
            std::fputc('\n', file_) == EOF)
        {
            throw std::runtime_error("Failed to write to file");
        }

        std::cout << "[RAII] Written: "
                  << text << '\n';
    }
};


// ============================================================
// Function Using RAII
// ============================================================

void generate_graph_report()
{
    std::cout << "\n=== Generate Graph Report ===\n";

    FileHandle report("build/graph_report.txt");

    report.write_line("GraphForge Execution Report");
    report.write_line("Vertices: 1000");
    report.write_line("Edges: 5000");

    std::cout << "Returning early from generate_graph_report()\n";

    return;

    // No explicit fclose() is necessary.
    // The FileHandle destructor handles it.
}


// ============================================================
// Main
// ============================================================

int main()
{
    try
    {
        std::cout << "=== RAII Demonstration ===\n";

        generate_graph_report();

        std::cout << "\n=== Verify File Contents ===\n";

        std::ifstream report("build/graph_report.txt");

        if (!report)
        {
            throw std::runtime_error("Failed to read report");
        }

        std::string line;

        while (std::getline(report, line))
        {
            std::cout << line << '\n';
        }

        std::cout << "\n=== Program Finished ===\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}