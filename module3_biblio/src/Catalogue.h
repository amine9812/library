#ifndef CATALOGUE_H
#define CATALOGUE_H

#include <vector>
#include <string>
#include <memory>

#include "Livre.h"

class Catalogue {
public:
    void ajouterLivre(const std::shared_ptr<Livre>& livre);
    void supprimerLivre(int id);
    std::shared_ptr<Livre> trouverLivre(int id) const;
    std::vector<std::shared_ptr<Livre>> listerLivres() const;

    std::vector<std::shared_ptr<Livre>> rechercheTitre(const std::string& filtre) const;
    std::vector<std::shared_ptr<Livre>> rechercheAuteur(const std::string& filtre) const;
    std::vector<std::shared_ptr<Livre>> rechercheIsbn(const std::string& filtre) const;
    std::vector<std::shared_ptr<Livre>> rechercheCategorie(const std::string& filtre) const;
    std::vector<std::shared_ptr<Livre>> rechercheMotCle(const std::string& filtre) const;

    std::vector<std::shared_ptr<Livre>> trierParTitre() const;
    std::vector<std::shared_ptr<Livre>> trierParAuteur() const;
    std::vector<std::shared_ptr<Livre>> trierParAnnee() const;

    static std::vector<std::shared_ptr<Livre>> pagination(const std::vector<std::shared_ptr<Livre>>& liste,
                                                          int page,
                                                          int pageSize);

private:
    std::vector<std::shared_ptr<Livre>> livres_;
};

#endif // CATALOGUE_H
