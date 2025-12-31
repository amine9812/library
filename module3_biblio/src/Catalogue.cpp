#include "Catalogue.h"

#include <algorithm>

void Catalogue::ajouterLivre(const std::shared_ptr<Livre>& livre) {
    livres_.push_back(livre);
}

void Catalogue::supprimerLivre(int id) {
    livres_.erase(
        std::remove_if(livres_.begin(), livres_.end(), [id](const std::shared_ptr<Livre>& livre) {
            return livre->getId() == id;
        }),
        livres_.end());
}

std::shared_ptr<Livre> Catalogue::trouverLivre(int id) const {
    for (const auto& livre : livres_) {
        if (livre->getId() == id) {
            return livre;
        }
    }
    return nullptr;
}

std::vector<std::shared_ptr<Livre>> Catalogue::listerLivres() const {
    return livres_;
}

std::vector<std::shared_ptr<Livre>> Catalogue::rechercheTitre(const std::string& filtre) const {
    std::vector<std::shared_ptr<Livre>> resultats;
    for (const auto& livre : livres_) {
        if (livre->rechercheTitre(filtre)) {
            resultats.push_back(livre);
        }
    }
    return resultats;
}

std::vector<std::shared_ptr<Livre>> Catalogue::rechercheAuteur(const std::string& filtre) const {
    std::vector<std::shared_ptr<Livre>> resultats;
    for (const auto& livre : livres_) {
        if (livre->rechercheAuteur(filtre)) {
            resultats.push_back(livre);
        }
    }
    return resultats;
}

std::vector<std::shared_ptr<Livre>> Catalogue::rechercheIsbn(const std::string& filtre) const {
    std::vector<std::shared_ptr<Livre>> resultats;
    for (const auto& livre : livres_) {
        if (livre->rechercheIsbn(filtre)) {
            resultats.push_back(livre);
        }
    }
    return resultats;
}

std::vector<std::shared_ptr<Livre>> Catalogue::rechercheCategorie(const std::string& filtre) const {
    std::vector<std::shared_ptr<Livre>> resultats;
    for (const auto& livre : livres_) {
        if (livre->rechercheCategorie(filtre)) {
            resultats.push_back(livre);
        }
    }
    return resultats;
}

std::vector<std::shared_ptr<Livre>> Catalogue::rechercheMotCle(const std::string& filtre) const {
    std::vector<std::shared_ptr<Livre>> resultats;
    for (const auto& livre : livres_) {
        if (livre->rechercheMotCle(filtre)) {
            resultats.push_back(livre);
        }
    }
    return resultats;
}

std::vector<std::shared_ptr<Livre>> Catalogue::trierParTitre() const {
    auto copie = livres_;
    std::sort(copie.begin(), copie.end(), [](const std::shared_ptr<Livre>& a, const std::shared_ptr<Livre>& b) {
        return a->getTitre() < b->getTitre();
    });
    return copie;
}

std::vector<std::shared_ptr<Livre>> Catalogue::trierParAuteur() const {
    auto copie = livres_;
    std::sort(copie.begin(), copie.end(), [](const std::shared_ptr<Livre>& a, const std::shared_ptr<Livre>& b) {
        return a->getAuteur() < b->getAuteur();
    });
    return copie;
}

std::vector<std::shared_ptr<Livre>> Catalogue::trierParAnnee() const {
    auto copie = livres_;
    std::sort(copie.begin(), copie.end(), [](const std::shared_ptr<Livre>& a, const std::shared_ptr<Livre>& b) {
        return a->getAnnee() < b->getAnnee();
    });
    return copie;
}

std::vector<std::shared_ptr<Livre>> Catalogue::pagination(const std::vector<std::shared_ptr<Livre>>& liste,
                                                          int page,
                                                          int pageSize) {
    std::vector<std::shared_ptr<Livre>> resultat;
    if (pageSize <= 0 || page <= 0) {
        return resultat;
    }
    int debut = (page - 1) * pageSize;
    for (int i = debut; i < debut + pageSize && i < static_cast<int>(liste.size()); ++i) {
        resultat.push_back(liste[i]);
    }
    return resultat;
}
