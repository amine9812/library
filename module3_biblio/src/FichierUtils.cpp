#include "FichierUtils.h"

#include <algorithm>
#include <sstream>
#include <iomanip>
#include <ctime>

namespace {

std::chrono::system_clock::time_point safeParse(const std::string& texte) {
    std::tm tm = {};
    if (texte.size() < 10) {
        return std::chrono::system_clock::time_point{};
    }
    tm.tm_year = std::stoi(texte.substr(0, 4)) - 1900;
    tm.tm_mon = std::stoi(texte.substr(5, 2)) - 1;
    tm.tm_mday = std::stoi(texte.substr(8, 2));
    return std::chrono::system_clock::from_time_t(std::mktime(&tm));
}

} // namespace

namespace FichierUtils {

std::vector<std::string> split(const std::string& texte, char separateur) {
    std::vector<std::string> resultat;
    std::string courant;
    std::istringstream stream(texte);
    while (std::getline(stream, courant, separateur)) {
        resultat.push_back(trim(courant));
    }
    return resultat;
}

std::string join(const std::vector<std::string>& elements, char separateur) {
    std::ostringstream oss;
    for (size_t i = 0; i < elements.size(); ++i) {
        if (i != 0) {
            oss << separateur;
        }
        oss << elements[i];
    }
    return oss.str();
}

std::string trim(const std::string& texte) {
    size_t debut = texte.find_first_not_of(" \t\r\n");
    size_t fin = texte.find_last_not_of(" \t\r\n");
    if (debut == std::string::npos || fin == std::string::npos) {
        return "";
    }
    return texte.substr(debut, fin - debut + 1);
}

std::string toLower(const std::string& texte) {
    std::string copie = texte;
    std::transform(copie.begin(), copie.end(), copie.begin(), ::tolower);
    return copie;
}

std::string formatDate(const std::chrono::system_clock::time_point& tp) {
    std::time_t temps = std::chrono::system_clock::to_time_t(tp);
    std::tm* tm = std::localtime(&temps);
    char buffer[11];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", tm);
    return std::string(buffer);
}

std::string dateNow() {
    return formatDate(std::chrono::system_clock::now());
}

std::chrono::system_clock::time_point parseDate(const std::string& texte) {
    if (texte.empty()) {
        return std::chrono::system_clock::time_point{};
    }
    return safeParse(texte);
}

int joursEntre(const std::string& debut, const std::string& fin) {
    auto td = parseDate(debut);
    auto tf = parseDate(fin);
    if (td == std::chrono::system_clock::time_point{} || tf == std::chrono::system_clock::time_point{}) {
        return 0;
    }
    auto duree = std::chrono::duration_cast<std::chrono::hours>(tf - td);
    return static_cast<int>(duree.count() / 24);
}

std::string ajouterJours(const std::string& date, int jours) {
    auto tp = parseDate(date);
    if (tp == std::chrono::system_clock::time_point{}) {
        return date;
    }
    tp += std::chrono::hours(24 * jours);
    return formatDate(tp);
}

} // namespace FichierUtils
