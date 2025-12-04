#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <filesystem>
#include <algorithm>
#include <cctype> // Needed for tolower and isalnum

namespace fs = std::filesystem;

struct Document {
    int id;
    std::string filename;
};

class SearchEngine {
private:
    std::unordered_map<std::string, std::unordered_set<int>> index;
    std::vector<Document> docRegistry;

    // Helper: Removes punctuation and converts to lowercase
    // Input: "Hello!" -> Output: "hello"
    std::string cleanWord(const std::string& raw) {
        std::string cleaned;
        for (char c : raw) {
            if (std::isalnum(c)) { // Only keep letters and numbers
                cleaned += std::tolower(c);
            }
        }
        return cleaned;
    }

public:
    void indexDirectory(const std::string& folderPath) {
        // Safety check: Does folder exist?
        if (!fs::exists(folderPath)) {
            std::cerr << "[Error] Directory '" << folderPath << "' not found!\n";
            std::cerr << "Please create a folder named 'data' and put .txt files in it.\n";
            return;
        }

        int currentId = 0;
        std::cout << "Indexing files in '" << folderPath << "'...\n";

        for (const auto& entry : fs::directory_iterator(folderPath)) {
            // Only read .txt files
            if (entry.path().extension() == ".txt") {
                docRegistry.push_back({currentId, entry.path().filename().string()});
                
                std::ifstream file(entry.path());
                std::string rawWord;
                
                while (file >> rawWord) {
                    std::string processed = cleanWord(rawWord);
                    if (!processed.empty()) {
                        index[processed].insert(currentId);
                    }
                }
                currentId++;
            }
        }
        std::cout << "Done! Indexed " << currentId << " documents.\n";
        std::cout << "------------------------------------------\n";
    }

    void search(const std::string& rawQuery) {
        std::string query = cleanWord(rawQuery);

        if (index.find(query) == index.end()) {
            std::cout << "Result: Word \"" << query << "\" not found.\n";
            return;
        }

        std::cout << "Found \"" << query << "\" in:\n";
        const auto& docIds = index[query];
        
        for (int id : docIds) {
            std::cout << " -> " << docRegistry[id].filename << "\n";
        }
    }
};

int main() {
    SearchEngine engine;
    
    // 1. Load the data
    // Make sure you have a folder named "data" with .txt files!
    engine.indexDirectory("./data"); 

    // 2. Interactive Loop
    std::string input;
    while (true) {
        std::cout << "\nEnter word to search (or type 'exit' to quit): ";
        std::cin >> input;

        if (input == "exit") break;

        engine.search(input);
    }
    
    return 0;
}