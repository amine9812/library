#include "Bibliotheque.h"
#include "FichierUtils.h"
#include "Exceptions.h"

#include <fstream>
#include <algorithm>
#include <sstream>

Bibliotheque::Bibliotheque()
    : catalogue_(),
      prochainLivreId_(1),
      prochainUtilisateurId_(1),
      prochainEmpruntId_(1) {
    charger();
}

void Bibliotheque::charger() {
    chargerLivres();
    chargerUtilisateurs();
    chargerEmprunts();
}

void Bibliotheque::sauvegarder() const {
    sauvegarderLivres();
    sauvegarderUtilisateurs();
    sauvegarderEmprunts();
}

std::shared_ptr<Livre> Bibliotheque::ajouterLivre(const std::string& titre,
                                                  const std::string& auteur,
                                                  int annee,
                                                  const std::string& isbn,
                                                  const std::string& categorie,
                                                  const std::vector<std::string>& motsCles,
                                                  int exemplairesTotal) {
    auto livre = std::make_shared<Livre>(prochainLivreId_++, titre, auteur, annee, isbn, categorie, motsCles,
                                         exemplairesTotal, exemplairesTotal);
    catalogue_.ajouterLivre(livre);
    return livre;
}

void Bibliotheque::modifierLivre(int id,
                                 const std::string& titre,
                                 const std::string& auteur,
                                 int annee,
                                 const std::string& isbn,
                                 const std::string& categorie,
                                 const std::vector<std::string>& motsCles,
                                 int exemplairesTotal) {
    auto livre = catalogue_.trouverLivre(id);
    if (!livre) {
        throw DonneeInvalideException("Livre inexistant");
    }
    livre->modifier(titre, auteur, annee, isbn, categorie, motsCles, exemplairesTotal);
}

void Bibliotheque::supprimerLivre(int id, int demandeurId) {
    auto demandeur = trouverUtilisateur(demandeurId);
    if (!demandeur) {
        throw DonneeInvalideException("Utilisateur manquant");
    }
    if (!demandeur->peutSupprimerLivre()) {
        throw BibliothequeException("Vous n'avez pas les droits pour supprimer un livre");
    }
    catalogue_.supprimerLivre(id);
}

std::vector<std::shared_ptr<Livre>> Bibliotheque::rechercheParTitre(const std::string& filtre) const {
    return catalogue_.rechercheTitre(filtre);
}

std::vector<std::shared_ptr<Livre>> Bibliotheque::rechercheParAuteur(const std::string& filtre) const {
    return catalogue_.rechercheAuteur(filtre);
}

std::vector<std::shared_ptr<Livre>> Bibliotheque::rechercheParIsbn(const std::string& filtre) const {
    return catalogue_.rechercheIsbn(filtre);
}

std::vector<std::shared_ptr<Livre>> Bibliotheque::rechercheParCategorie(const std::string& filtre) const {
    return catalogue_.rechercheCategorie(filtre);
}

std::vector<std::shared_ptr<Livre>> Bibliotheque::rechercheParMotCle(const std::string& filtre) const {
    return catalogue_.rechercheMotCle(filtre);
}

std::vector<std::shared_ptr<Livre>> Bibliotheque::trierParTitre() const {
    return catalogue_.trierParTitre();
}

std::vector<std::shared_ptr<Livre>> Bibliotheque::trierParAuteur() const {
    return catalogue_.trierParAuteur();
}

std::vector<std::shared_ptr<Livre>> Bibliotheque::trierParAnnee() const {
    return catalogue_.trierParAnnee();
}

std::vector<std::shared_ptr<Livre>> Bibliotheque::pagination(const std::vector<std::shared_ptr<Livre>>& liste,
                                                             int page,
                                                             int pageSize) const {
    return Catalogue::pagination(liste, page, pageSize);
}

std::shared_ptr<Utilisateur> Bibliotheque::ajouterUtilisateur(const std::shared_ptr<Utilisateur>& utilisateur) {
    int id = utilisateur->getId();
    if (id <= 0) {
        id = prochainUtilisateurId_++;
    } else {
        prochainUtilisateurId_ = std::max(prochainUtilisateurId_, id + 1);
    }
    utilisateur->setId(id);
    utilisateurs_[id] = utilisateur;
    return utilisateur;
}

std::shared_ptr<Utilisateur> Bibliotheque::trouverUtilisateur(int id) const {
    auto it = utilisateurs_.find(id);
    if (it != utilisateurs_.end()) {
        return it->second;
    }
    return nullptr;
}

std::vector<std::shared_ptr<Utilisateur>> Bibliotheque::listerUtilisateurs() const {
    std::vector<std::shared_ptr<Utilisateur>> liste;
    for (const auto& element : utilisateurs_) {
        liste.push_back(element.second);
    }
    return liste;
}

void Bibliotheque::emprunterLivre(int utilisateurId, int livreId) {
    auto utilisateur = trouverUtilisateur(utilisateurId);
    if (!utilisateur) {
        throw DonneeInvalideException("Utilisateur absent");
    }
    auto livre = catalogue_.trouverLivre(livreId);
    if (!livre) {
        throw DonneeInvalideException("Livre absent");
    }
    if (!livre->disponible()) {
        livre->ajouterReservation(utilisateurId);
        throw BibliothequeException("Livre indisponible: reservation ajoutee a la file");
    }
    livre->emprunter();
    std::string dateEmprunt = FichierUtils::dateNow();
    std::string dateLimite = FichierUtils::ajouterJours(dateEmprunt, utilisateur->getDureeEmprunt());
    emprunts_.emplace_back(prochainEmpruntId_++, utilisateurId, livreId, dateEmprunt, dateLimite);
}

void Bibliotheque::retournerLivre(int utilisateurId, int livreId) {
    for (auto& emprunt : emprunts_) {
        if (emprunt.getUtilisateurId() == utilisateurId && emprunt.getLivreId() == livreId &&
            emprunt.getEtat() != EtatEmprunt::Rendu) {
            emprunt.marquerRetour(FichierUtils::dateNow());
            auto livre = catalogue_.trouverLivre(livreId);
            if (livre) {
                livre->retourner();
                int prochain = livre->prochainReservation();
                if (prochain != -1) {
                    try {
                        emprunterLivre(prochain, livreId);
                    } catch (const BibliothequeException&) {
                        // reservation reculee si bloque
                    }
                }
            }
            return;
        }
    }
    throw DonneeInvalideException("Emprunt introuvable");
}

std::vector<Emprunt> Bibliotheque::empruntsUtilisateur(int utilisateurId) const {
    std::vector<Emprunt> resultats;
    for (const auto& emprunt : emprunts_) {
        if (emprunt.getUtilisateurId() == utilisateurId) {
            resultats.push_back(emprunt);
        }
    }
    return resultats;
}

std::vector<Emprunt> Bibliotheque::empruntsEnCours() const {
    std::vector<Emprunt> resultats;
    for (const auto& emprunt : emprunts_) {
        if (emprunt.getEtat() != EtatEmprunt::Rendu) {
            resultats.push_back(emprunt);
        }
    }
    return resultats;
}

std::vector<Emprunt> Bibliotheque::empruntsEnRetard() const {
    std::vector<Emprunt> resultats;
    for (const auto& emprunt : emprunts_) {
        if (emprunt.getEtat() == EtatEmprunt::EnRetard) {
            resultats.push_back(emprunt);
        }
    }
    return resultats;
}

std::vector<std::pair<std::shared_ptr<Livre>, int>> Bibliotheque::topLivres(int max) const {
    std::unordered_map<int, int> compteur;
    for (const auto& emprunt : emprunts_) {
        ++compteur[emprunt.getLivreId()];
    }
    std::vector<std::pair<std::shared_ptr<Livre>, int>> resultats;
    for (const auto& couple : compteur) {
        auto livre = catalogue_.trouverLivre(couple.first);
        if (livre) {
            resultats.emplace_back(livre, couple.second);
        }
    }
    std::sort(resultats.begin(), resultats.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });
    if (static_cast<int>(resultats.size()) > max) {
        resultats.resize(max);
    }
    return resultats;
}

std::map<std::string, int> Bibliotheque::livresParCategorie() const {
    std::map<std::string, int> statistiques;
    for (const auto& livre : catalogue_.listerLivres()) {
        ++statistiques[livre->getCategorie()];
    }
    return statistiques;
}

std::map<int, int> Bibliotheque::activiteUtilisateurs() const {
    std::map<int, int> resultats;
    for (const auto& emprunt : emprunts_) {
        ++resultats[emprunt.getUtilisateurId()];
    }
    return resultats;
}

void Bibliotheque::exporterRapport(const std::string& chemin) const {
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw BibliothequeException("Impossible d'ouvrir le fichier de rapport");
    }
    fichier << "Rapport de la bibliotheque\n";
    fichier << "Top livres empruntes:\n";
    for (const auto& entree : topLivres(5)) {
        fichier << "- " << entree.first->getTitre() << " (" << entree.second << " emprunts)\n";
    }
    fichier << "\nLivres en retard:\n";
    for (const auto& emprunt : empruntsEnRetard()) {
        auto livre = catalogue_.trouverLivre(emprunt.getLivreId());
        auto utilisateur = trouverUtilisateur(emprunt.getUtilisateurId());
        if (livre && utilisateur) {
            fichier << "- " << livre->getTitre() << " -> " << utilisateur->getNom() << " (";
            fichier << emprunt.penalite() << " jours de retard)\n";
        }
    }
}

void Bibliotheque::chargerLivres() {
    std::ifstream fichier("data/livres.csv");
    if (!fichier) {
        return;
    }
    std::string ligne;
    while (std::getline(fichier, ligne)) {
        if (ligne.empty()) {
            continue;
        }
        auto livre = Livre::fromCSV(ligne);
        if (livre) {
            catalogue_.ajouterLivre(livre);
            prochainLivreId_ = std::max(prochainLivreId_, livre->getId() + 1);
        }
    }
}

void Bibliotheque::chargerUtilisateurs() {
    std::ifstream fichier("data/utilisateurs.csv");
    if (!fichier) {
        return;
    }
    std::string ligne;
    while (std::getline(fichier, ligne)) {
        if (ligne.empty()) {
            continue;
        }
        auto utilisateur = Utilisateur::fromCSV(ligne);
        if (utilisateur) {
            int id = utilisateur->getId();
            utilisateurs_[id] = utilisateur;
            prochainUtilisateurId_ = std::max(prochainUtilisateurId_, id + 1);
        }
    }
}

void Bibliotheque::chargerEmprunts() {
    std::ifstream fichier("data/emprunts.csv");
    if (!fichier) {
        return;
    }
    std::string ligne;
    while (std::getline(fichier, ligne)) {
        if (ligne.empty()) {
            continue;
        }
        auto emprunt = Emprunt::fromCSV(ligne);
        emprunts_.push_back(emprunt);
        prochainEmpruntId_ = std::max(prochainEmpruntId_, emprunt.getId() + 1);
    }
}

void Bibliotheque::sauvegarderLivres() const {
    std::ofstream fichier("data/livres.csv");
    for (const auto& livre : catalogue_.listerLivres()) {
        fichier << livre->toCSV() << "\n";
    }
}

void Bibliotheque::sauvegarderUtilisateurs() const {
    std::ofstream fichier("data/utilisateurs.csv");
    for (const auto& utilisateur : utilisateurs_) {
        fichier << utilisateur.second->toCSV() << "\n";
    }
}

void Bibliotheque::sauvegarderEmprunts() const {
    std::ofstream fichier("data/emprunts.csv");
    for (const auto& emprunt : emprunts_) {
        fichier << emprunt.toCSV() << "\n";
    }
}
