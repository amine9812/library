#ifndef FICHIERUTILS_H
#define FICHIERUTILS_H

#include <string>
#include <vector>
#include <chrono>

namespace FichierUtils {

std::vector<std::string> split(const std::string& texte, char separateur);
std::string join(const std::vector<std::string>& elements, char separateur);
std::string trim(const std::string& texte);
std::string toLower(const std::string& texte);

std::string dateNow();
std::string formatDate(const std::chrono::system_clock::time_point& tp);
std::chrono::system_clock::time_point parseDate(const std::string& texte);
int joursEntre(const std::string& debut, const std::string& fin);
std::string ajouterJours(const std::string& date, int jours);

} // namespace FichierUtils

#endif // FICHIERUTILS_H
