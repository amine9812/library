#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H

#include "Catalogue.h"
#include "Utilisateur.h"
#include "Emprunt.h"

#include <unordered_map>
#include <vector>
#include <memory>
#include <string>
#include <map>

class Bibliotheque {
public:
    Bibliotheque();
    void charger();
    void sauvegarder() const;

    std::shared_ptr<Livre> ajouterLivre(const std::string& titre,
                                        const std::string& auteur,
                                        int annee,
                                        const std::string& isbn,
                                        const std::string& categorie,
                                        const std::vector<std::string>& motsCles,
                                        int exemplairesTotal);

    void modifierLivre(int id,
                       const std::string& titre,
                       const std::string& auteur,
                       int annee,
                       const std::string& isbn,
                       const std::string& categorie,
                       const std::vector<std::string>& motsCles,
                       int exemplairesTotal);

    void supprimerLivre(int id, int demandeurId);

    std::vector<std::shared_ptr<Livre>> rechercheParTitre(const std::string& filtre) const;
    std::vector<std::shared_ptr<Livre>> rechercheParAuteur(const std::string& filtre) const;
    std::vector<std::shared_ptr<Livre>> rechercheParIsbn(const std::string& filtre) const;
    std::vector<std::shared_ptr<Livre>> rechercheParCategorie(const std::string& filtre) const;
    std::vector<std::shared_ptr<Livre>> rechercheParMotCle(const std::string& filtre) const;

    std::vector<std::shared_ptr<Livre>> trierParTitre() const;
    std::vector<std::shared_ptr<Livre>> trierParAuteur() const;
    std::vector<std::shared_ptr<Livre>> trierParAnnee() const;

    std::vector<std::shared_ptr<Livre>> pagination(const std::vector<std::shared_ptr<Livre>>& liste,
                                                   int page,
                                                   int pageSize) const;

    std::shared_ptr<Utilisateur> ajouterUtilisateur(const std::shared_ptr<Utilisateur>& utilisateur);
    std::shared_ptr<Utilisateur> trouverUtilisateur(int id) const;
    std::vector<std::shared_ptr<Utilisateur>> listerUtilisateurs() const;

    void emprunterLivre(int utilisateurId, int livreId);
    void retournerLivre(int utilisateurId, int livreId);
    std::vector<Emprunt> empruntsUtilisateur(int utilisateurId) const;
    std::vector<Emprunt> empruntsEnCours() const;
    std::vector<Emprunt> empruntsEnRetard() const;

    std::vector<std::pair<std::shared_ptr<Livre>, int>> topLivres(int max) const;
    std::map<std::string, int> livresParCategorie() const;
    std::map<int, int> activiteUtilisateurs() const;

    void exporterRapport(const std::string& chemin) const;

private:
    Catalogue catalogue_;
    std::unordered_map<int, std::shared_ptr<Utilisateur>> utilisateurs_;
    std::vector<Emprunt> emprunts_;
    int prochainLivreId_;
    int prochainUtilisateurId_;
    int prochainEmpruntId_;

    void chargerLivres() ;
    void chargerUtilisateurs() ;
    void chargerEmprunts() ;
    void sauvegarderLivres() const;
    void sauvegarderUtilisateurs() const;
    void sauvegarderEmprunts() const;
};

#endif // BIBLIOTHEQUE_H
