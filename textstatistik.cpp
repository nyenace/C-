#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <cctype>
#include <algorithm>


int main() {
    std::ifstream datei("C:\\Prog 3\\glocke");
    //std::ifstream datei("C:\Prog 3\buergschaft");

    if (!datei) {
        std::cout << "Datei konnte nicht geoeffnet werden!" << std::endl;
        return 1;
    }
    // Store words according to their length
    std::multimap<int, std::string> woerterNachLaenge;

    std::string wort;

    while (datei >> wort) {
        // Remove punctuations
        wort.erase(
                std::remove_if(wort.begin(), wort.end(), [](unsigned char c) {
                    return std::ispunct(c);
                }),
                wort.end()
        );

        // convert to Lowercase
        for (char &zeichen: wort) {
            zeichen = std::tolower(static_cast<unsigned char>(zeichen));
        }
        // insert only non-empty words -> to avoid empty words like this {0, ""} to be stored in multimap
        // example in { Die Glocke ! Das Haus } when ! is removed

//        if (!wort.empty()) {
//            woerterNachLaenge.insert({wort.length(), wort});
//        }

        if(wort.length() > 0){
            woerterNachLaenge.insert({wort.length(), wort});
        }

    }
    datei.close();


    // Print table for word lengths 2 to 20
    std::cout << "\nWord length | Number of words\n";
    std::cout << "-----------------------------\n";

    for (int n = 2; n <= 20; n++) {
        std::cout << n << "           | "
                  << woerterNachLaenge.count(n) << std::endl;
    }

    // Ask user for a word length
    int n;

    std::cout << "\nEnter a word length (2-20): ";
    std::cin >> n;

    if ( n < 2 || n > 20) {
        std::cout << "Invalid word length!" <<std::endl;
        return 1;
    }
    // Find and print all words with the selected length
    std::cout << "\nWords with " << n << " letters:\n";


    // equal_range returns a pair of Iterators
    // bereich.first = the beginning matching words
    // bereich.second = the position immediately after the matching words
    auto bereich = woerterNachLaenge.equal_range(n);

    /**
     * it->first represent the Key(Length) of the matching Word
     * it->second represent the matching words
     * */
    for (auto it = bereich.first; it != bereich.second; ++it) {
        std::cout << it->second << std::endl;
    }

    return 0;
}