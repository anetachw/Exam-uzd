#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <set>
#include <iomanip>
#include <cctype>


int ar_skaicius(std::string tekstas, int min, int max);

std::string clean_word(const std::string& raw_text);

void rodyti_meniu();


int main() {
    std::string input_file;
    std::cout << "\nĮveskite failo pavadinimą: ";
    if (!std::getline(std::cin, input_file) || input_file.empty()) {
            std::cerr << "Failo pavadinimas neivestas.\n";
            return 1; 
    }
    std::ifstream in(input_file);
    if (!in) {
        std::cerr << "Nepavyko atidaryti failo: " << input_file << "\n";
        return 1;
    }

    std::string output_file = "rezultatai.txt";
    std::cout << "Iveskite isvesties failo pavadinima (Enter = rezultatai.txt): ";
    std::string user_out;
    if (std::getline(std::cin, user_out) && !user_out.empty()) {
        output_file = user_out;
    }

    std::map<std::string, int> word_counts;
    std::map<std::string, std::set<int>> word_lines;

    std::string line;
    int line_num = 0;

    while (std::getline(in, line)) {
        ++line_num;
        std::istringstream iss(line);
        std::string raw_word;
        while (iss >> raw_word) {
            std::string word = clean_word(raw_word);
            if (!word.empty()) {
                ++word_counts[word];
                word_lines[word].insert(line_num);
            }
        }
    }

    std::ofstream out(output_file);
    if (!out) {
        std::cerr << "Nepavyko sukurti isvesties failo: " << output_file << "\n";
        return 1;
    }

    int count_length = 5;
    int word_length = std::string("Word").size();
    for (const auto& entry : word_counts) {
        if (entry.second > 1) {
            int len = static_cast<int>(entry.first.size());
            if (len > word_length) {
                word_length = len;
            }
        }
    }
    
    rodyti_meniu();
    int pasirinkimas = ar_skaicius("\nPasirinkite veiksma (0-3): ", 0, 3);

    switch(pasirinkimas){
        case 0: 
            std::cout << "Darbas baigtas\n";
            break;
        case 1: {
            out << std::left << std::setw(word_length) << "Word" << " | " <<std::right << std::setw(count_length) << "Count" << "\n";
            out << std::string((word_length + count_length + 3), '-') << '\n';
            for (const auto& entry : word_counts) {
                const std::string& word = entry.first;
                int count = entry.second;
                if (count > 1) {
                    out << std::left << std::setw(word_length) << word << " | " << std::right <<std::setw(count_length) << count << "\n";
                }
            }
            break;      
        }
        case 2: {
            out << "\nCross-reference lentele\n";
            out << std::left << std::setw(word_length) << "Word" << " | Lines\n";
            out << std::string(static_cast<std::size_t>(word_length + 10), '-') << '\n';

            for (const auto& entry : word_counts) {
                const std::string& word = entry.first;
                int count = entry.second;
                if (count > 1) {
                    out << std::left << std::setw(word_length) << word << " | ";
                    const auto& lines = word_lines[word];
                    bool first = true;
                    for (int ln : lines) {
                        if (!first) {
                            out << ", ";
                        }
                        out << ln;
                        first = false;
                    }
                    out << "\n";
                }
            }
            break;
        }
        case 3: {}


    }

    std::cout << "Baigta! Rezultatai isvesti i " << output_file << "\n";
    return 0;
}


int ar_skaicius(std::string tekstas, int min, int max){
    int skaicius;
    while(true){
        std::cout << tekstas;
        if(std::cin >> skaicius && skaicius >= min && skaicius <= max){
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return skaicius;
        }

        std::cout << "Klaida! Įveskite tinkama skaičių nuo " << min << " iki " << max << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string clean_word(const std::string& raw_text) {
    std::string clean;
    for (unsigned char c : raw_text) {
        if (std::isalnum(c) || c == '\'' || c == '-') {
            clean += static_cast<char>(std::tolower(c));
        }
    }

    while (!clean.empty() && (clean.front() == '-' || clean.front() == '\'')) {
        clean.erase(clean.begin());
    }
    while (!clean.empty() && (clean.back() == '-' || clean.back() == '\'')) {
        clean.pop_back();
    }
    return clean;
}

void rodyti_meniu(){
    std::cout << "\n--------------------------------------------------\n";
    std::cout << "|          ASSOCIATYVIŲ KONTEINERIŲ TESTAS         |\n";
    std::cout << "---------------------------------------------------\n";
    std::cout << "| 1. Suskaičiuoti pasikartojančius žodžius (> 1) |\n";
    std::cout << "| 2. Generuoti cross-reference lentelę           |\n";
    std::cout << "| 3. URL                                         |\n";
    std::cout << "| 0. Baigti darbą                                |\n";
    std::cout << "--------------------------------------------------\n";
}
