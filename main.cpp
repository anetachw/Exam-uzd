#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <set>
#include <iomanip>
#include <stdexcept>
#include <algorithm> 
#include <limits>
#include <cctype>

struct Zodis {
    std::map<std::string, int> counts;
    std::map<std::string, std::set<int>> lines;
};

int ar_skaicius(std::string tekstas, int min, int max);
std::string clean_word(const std::string& raw_text);
void rodyti_meniu();
int max_ilgis(const std::map<std::string, int>& counts, int min_ilgis = 4);
void count_table(std::ostream& out, const Zodis& zodis);
void cross_ref(std::ostream& out, const Zodis& zodis);
Zodis analyze_file(const std::string& input_file);
std::string nuvalyti_url(std::string s);
bool ar_url(const std::string& s);
void rasti_url(const std::string& failas, std::ostream& out);


int main() {
    std::string input_file;
    std::cout << "\nĮveskite failo pavadinimą: ";
    if (!std::getline(std::cin, input_file) || input_file.empty()) {
            std::cerr << "Failo pavadinimas neįvestas.\n";
            return 1; 
    }

    Zodis zodis; 
    try{
        zodis = analyze_file(input_file);
    } catch (const std::exception& exc){
        std::cerr << exc.what() << '\n';
        return 1;
    }
    
    rodyti_meniu();
    int pasirinkimas = ar_skaicius("\nPasirinkite veiksmą (0-3): ", 0, 3);
    if (pasirinkimas == 0){
        std::cout << "Darbas baigtas.\n";
        return 0;
    }
    

    std::string output_file = "rezultatai.txt";
    std::cout << "Iveskite isvesties failo pavadinima (Enter = rezultatai.txt): ";
    std::string user_out;
    if (std::getline(std::cin, user_out) && !user_out.empty()) {
        output_file = user_out;
    }

    std::ofstream out(output_file);
    if (!out) {
        std::cerr << "Nepavyko sukurti išvesties failo: " << output_file << "\n";
        return 1;
    }
    

    switch(pasirinkimas){
        case 1:
            count_table(out, zodis);
            break;      
        case 2: 
            cross_ref(out, zodis);
            break;
        case 3: 
            rasti_url(input_file, out);
            break;
        default:
            return 0;

    }

    std::cout << "Baigta! Rezultatai išvesti į " << output_file << "\n";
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
    std::cout << "|         ASSOCIATYVIŲ KONTEINERIŲ TESTAS        |\n";
    std::cout << "--------------------------------------------------\n";
    std::cout << "| 1. Suskaičiuoti pasikartojančius žodžius (> 1) |\n";
    std::cout << "| 2. Generuoti cross-reference lentelę           |\n";
    std::cout << "| 3. Rasti URL adresus                           |\n";
    std::cout << "| 0. Baigti darbą                                |\n";
    std::cout << "--------------------------------------------------\n";
}


int max_ilgis(const std::map<std::string, int>& counts, int min_ilgis) {
    int ilgis = min_ilgis;
    for (const auto& entry : counts) {
        const std::string& word = entry.first;
        int count = entry.second;
        if (count > 1) {
            ilgis = std::max(ilgis, static_cast<int>(word.size()));
        }
    }
    return ilgis;
}


void count_table(std::ostream& out, const Zodis& zodis){
    const int count_length = 5;
    const int word_length = max_ilgis(zodis.counts, 4);
    out << std::left << std::setw(word_length) << "Word" << " | " <<std::right << std::setw(count_length) << "Count" << "\n";
    out << std::string((word_length + count_length + 3), '-') << '\n';
    for (const auto& entry : zodis.counts) {
        const std::string& word = entry.first;
        int count = entry.second;
        if (count > 1) {
            out << std::left << std::setw(word_length) << word << " | " << std::right <<std::setw(count_length) << count << "\n";
        }
    }
}


void cross_ref(std::ostream& out, const Zodis& zodis){
    const int word_length = max_ilgis(zodis.counts, 4);
    out << "\nCross-reference lentele\n\n";
    out << std::left << std::setw(word_length) << "Word" << " | Lines\n";
    out << std::string(static_cast<std::size_t>(word_length + 10), '-') << '\n';

    for (const auto& entry : zodis.counts) {
        const std::string& word = entry.first;
        int count = entry.second;
        if (count <= 1) {
            continue;
        }
        out << std::left << std::setw(word_length) << word << " | ";
        const auto& lines = zodis.lines.at(word);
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

Zodis analyze_file(const std::string& input_file){
    std::ifstream in(input_file);
    if (!in) {
        throw std::runtime_error("Nepavyko atidaryti failo: " + input_file);
    }

    Zodis rezultatas;
    std::string line;
    int line_num = 0;

    while (std::getline(in, line)) {
        ++line_num;
        std::istringstream iss(line);
        std::string raw_word;
        while (iss >> raw_word) {
            std::string word = clean_word(raw_word);
            if (!word.empty()) {
                ++rezultatas.counts[word];
                rezultatas.lines[word].insert(line_num);
            }
        }
    }
    return rezultatas;
}


std::string nuvalyti_url(std::string s) {
    while (!s.empty() && std::string(".,;:!?\"'()[]").find(s.front()) != std::string::npos) {
        s.erase(s.begin());
    }
    while (!s.empty() && std::string(".,;:!?\"'()[]").find(s.back()) != std::string::npos) {
        s.pop_back();
    }

    if (!s.empty() && s.back() == '.' && s.find("http") != 0) {
        s.pop_back();
    }
    return s;
}

bool ar_url(const std::string& s) {
    if (s.empty() || s.find('@') != std::string::npos || s.find("::") != std::string::npos) {
        return false;
    }
    if (s.rfind("http://", 0) == 0 || s.rfind("https://", 0) == 0) {
        return true;
    }
    if (s.rfind("www.", 0) == 0) {
        return true;
    }

    if ((s[0] == 'v' || s[0] == 'V') && s.size() > 1 && std::isdigit(static_cast<unsigned char>(s[1]))) {
        return false;
    }

    std::string host = s;
    auto slash = host.find('/');
    if (slash != std::string::npos) {
        host = host.substr(0, slash);
    }

    auto dot = host.rfind('.');
    if (dot == std::string::npos || dot == 0 || dot + 1 >= host.size()) {
        return false;
    }
    if (s == "e.g." || s == "i.e." || host == "e.g" || host == "i.e") {
        return false;
    }

    std::string tld = host.substr(dot + 1);
    if (tld.size() < 2) {
        return false;
    }
    for (unsigned char c : tld) {
        if (!std::isalpha(c)) {
            return false;
        }
    }
    return true;
}

void rasti_url(const std::string& failas, std::ostream& out) {
    std::ifstream in(failas);
    if (!in) {
        throw std::runtime_error("Nepavyko atidaryti failo: " + failas);
    }

    std::string eilute;
    int eil_nr = 0;
    int rasta = 0;

    out << "Rasti URL:\n";

    while (std::getline(in, eilute)) {
        ++eil_nr;
        std::istringstream iss(eilute);
        std::string zodis;
        while (iss >> zodis) {
            std::string url = nuvalyti_url(zodis);
            if (ar_url(url)) {
                ++rasta;
                out << eil_nr << ": " << url << "\n";
            }
        }
    }

    if (rasta == 0) {
        std::cout << "URL nerasta.\n";
        out << "URL nerasta.\n";
    }
}