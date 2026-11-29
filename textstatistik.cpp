#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <cctype>
#include <algorithm>
#include <set>


int main() {
    std::ifstream datei("C:\\Prog 3\\glocke");
    //std::ifstream datei("C:\Prog 3\buergschaft");

    if (!datei) {
        std::cout << "Datei konnte nicht geoeffnet werden!" << std::endl;
        return 1;
    }
    //a:
    std::map<char, int> buchstabenStatistik;
    //b:Store words according to their length
    std::multimap<int, std::string> woerterNachLaenge;
    // Part b: Prevent duplicate words
    std::set<std::string> einzigartigeWoerter;

    std::string wort;

    while (datei >> wort) {
        std::string saubereswort;
        // convert to Lowercase
        for (unsigned char zeichen: wort) {
            zeichen = std::tolower(zeichen);

            // makes sure zeichen( letter) is an alphabet
            if (std::isalpha(zeichen)){
                //count every buchstabe(letter)
                buchstabenStatistik[zeichen]++;
                // collect letters to be used for (b)
                saubereswort += zeichen;
            }
        }


        /** avoid collecting duplicated words */
        // make sure we start from words with a length of at least 2
        // 2 line checks if the word exist already before inserting into the multimap
        if(saubereswort.length() >= 2) {
            if(einzigartigeWoerter.insert(saubereswort).second){
                woerterNachLaenge.insert({saubereswort.length(), saubereswort});
            }
        }
    }
    datei.close();
    // Part a: Häufigkeit von buchstaben
    std::cout << "BuchstabenHaeufigkeit: " <<std::endl;

    for(const auto& [buchstabe, anzahl]: buchstabenStatistik) {
        std::cout << buchstabe << " : "
                  << anzahl <<std::endl;
    }
    //b) Print table for word lengths 2 to 20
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