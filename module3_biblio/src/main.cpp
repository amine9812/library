#include "Bibliotheque.h"
#include "FichierUtils.h"
#include "Exceptions.h"

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <memory>

static int lireEntier(const std::string& message) {
    while (true) {
        std::cout << message;
        std::string ligne;
        if (!std::getline(std::cin, ligne)) {
            return 0;
        }
        std::stringstream flux(ligne);
        int valeur = 0;
        if (flux >> valeur) {
            return valeur;
        }
        std::cout << "Entrée invalide, recommencez." << std::endl;
    }
}

static std::string lireTexte(const std::string& message) {
    std::cout << message;
    std::string texte;
    std::getline(std::cin, texte);
    return texte;
}

static void afficherLivres(const std::vector<std::shared_ptr<Livre>>& livres) {
    for (const auto& livre : livres) {
        std::cout << livre->chaineDescription() << std::endl;
    }
}

static void menuLivres(Bibliotheque& bibliotheque) {
    while (true) {
        std::cout << "\n--- Gestion des livres ---" << std::endl;
        std::cout << "1. Ajouter" << std::endl;
        std::cout << "2. Modifier" << std::endl;
        std::cout << "3. Supprimer" << std::endl;
        std::cout << "4. Rechercher" << std::endl;
        std::cout << "5. Trier" << std::endl;
        std::cout << "6. Lister (pagination)" << std::endl;
        std::cout << "0. Retour" << std::endl;
        int choix = lireEntier("Choix: ");
        if (choix == 0) {
            break;
        }
        try {
            switch (choix) {
                case 1: {
                    std::string titre = lireTexte("Titre: ");
                    std::string auteur = lireTexte("Auteur: ");
                    int annee = lireEntier("Annee: ");
                    std::string isbn = lireTexte("ISBN: ");
                    std::string categorie = lireTexte("Categorie: ");
                    std::string mots = lireTexte("Mots-cles (sep. virgule): ");
                    int total = lireEntier("Nombre exemplaires: ");
                    auto motsCles = FichierUtils::split(mots, ',');
                    bibliotheque.ajouterLivre(titre, auteur, annee, isbn, categorie, motsCles, total);
                    std::cout << "Livre ajoute." << std::endl;
                    break;
                }
                case 2: {
                    int id = lireEntier("Id du livre: ");
                    std::string titre = lireTexte("Nouveau titre: ");
                    std::string auteur = lireTexte("Nouvel auteur: ");
                    int annee = lireEntier("Nouvelle annee: ");
                    std::string isbn = lireTexte("Nouvel ISBN: ");
                    std::string categorie = lireTexte("Nouvelle categorie: ");
                    std::string mots = lireTexte("Nouveaux mots-cles (sep. virgule): ");
                    int total = lireEntier("Nouveau nombre exemplaires: ");
                    bibliotheque.modifierLivre(id, titre, auteur, annee, isbn, categorie,
                                               FichierUtils::split(mots, ','), total);
                    std::cout << "Livre modifie." << std::endl;
                    break;
                }
                case 3: {
                    int id = lireEntier("Id du livre: ");
                    int utilisateur = lireEntier("Votre id utilisateur (admin requis): ");
                    bibliotheque.supprimerLivre(id, utilisateur);
                    std::cout << "Livre supprime." << std::endl;
                    break;
                }
                case 4: {
                    std::cout << "1. Titre 2. Auteur 3. ISBN 4. Categorie 5. Mot-cle" << std::endl;
                    int sous = lireEntier("Choix: ");
                    std::string filtre = lireTexte("Recherche: ");
                    std::vector<std::shared_ptr<Livre>> resultats;
                    switch (sous) {
                        case 1:
                            resultats = bibliotheque.rechercheParTitre(filtre);
                            break;
                        case 2:
                            resultats = bibliotheque.rechercheParAuteur(filtre);
                            break;
                        case 3:
                            resultats = bibliotheque.rechercheParIsbn(filtre);
                            break;
                        case 4:
                            resultats = bibliotheque.rechercheParCategorie(filtre);
                            break;
                        case 5:
                            resultats = bibliotheque.rechercheParMotCle(filtre);
                            break;
                    }
                    afficherLivres(resultats);
                    break;
                }
                case 5: {
                    std::cout << "1. Titre 2. Auteur 3. Annee" << std::endl;
                    int sous = lireEntier("Choix: ");
                    std::vector<std::shared_ptr<Livre>> tri;
                    switch (sous) {
                        case 1:
                            tri = bibliotheque.trierParTitre();
                            break;
                        case 2:
                            tri = bibliotheque.trierParAuteur();
                            break;
                        case 3:
                            tri = bibliotheque.trierParAnnee();
                            break;
                    }
                    afficherLivres(tri);
                    break;
                }
                case 6: {
                    auto tous = bibliotheque.trierParTitre();
                    int page = lireEntier("Page: ");
                    int pageSize = lireEntier("Taille page: ");
                    auto pageLivres = bibliotheque.pagination(tous, page, pageSize);
                    afficherLivres(pageLivres);
                    break;
                }
                default:
                    std::cout << "Choix invalide." << std::endl;
            }
        } catch (const BibliothequeException& ex) {
            std::cout << "Erreur: " << ex.what() << std::endl;
        }
    }
}

static void menuUtilisateurs(Bibliotheque& bibliotheque) {
    while (true) {
        std::cout << "\n--- Utilisateurs ---" << std::endl;
        std::cout << "1. Ajouter" << std::endl;
        std::cout << "2. Lister" << std::endl;
        std::cout << "0. Retour" << std::endl;
        int choix = lireEntier("Choix: ");
        if (choix == 0) {
            break;
        }
        if (choix == 1) {
            std::string nom = lireTexte("Nom: ");
            std::string email = lireTexte("Email: ");
            std::cout << "Role (1=Etudiant 2=Enseignant 3=Admin): ";
            int role = lireEntier("");
            std::shared_ptr<Utilisateur> utilisateur;
            if (role == 2) {
                utilisateur = std::make_shared<Enseignant>(0, nom, email);
            } else if (role == 3) {
                utilisateur = std::make_shared<Admin>(0, nom, email);
            } else {
                utilisateur = std::make_shared<Etudiant>(0, nom, email);
            }
            bibliotheque.ajouterUtilisateur(utilisateur);
            std::cout << "Utilisateur ajoute." << std::endl;
        } else if (choix == 2) {
            for (const auto& utilisateur : bibliotheque.listerUtilisateurs()) {
                std::cout << utilisateur->getId() << ": " << utilisateur->getNom()
                          << " (" << utilisateur->getRoleNom() << ")" << std::endl;
            }
        } else {
            std::cout << "Choix invalide." << std::endl;
        }
    }
}

static void menuEmprunts(Bibliotheque& bibliotheque) {
    while (true) {
        std::cout << "\n--- Emprunts ---" << std::endl;
        std::cout << "1. Emprunter" << std::endl;
        std::cout << "2. Retourner" << std::endl;
        std::cout << "3. Historique utilisateur" << std::endl;
        std::cout << "0. Retour" << std::endl;
        int choix = lireEntier("Choix: ");
        if (choix == 0) {
            break;
        }
        try {
            if (choix == 1) {
                int user = lireEntier("Id utilisateur: ");
                int livre = lireEntier("Id livre: ");
                bibliotheque.emprunterLivre(user, livre);
                std::cout << "Emprunt enregistre." << std::endl;
            } else if (choix == 2) {
                int user = lireEntier("Id utilisateur: ");
                int livre = lireEntier("Id livre: ");
                bibliotheque.retournerLivre(user, livre);
                std::cout << "Retour enregistre." << std::endl;
            } else if (choix == 3) {
                int user = lireEntier("Id utilisateur: ");
                for (const auto& emprunt : bibliotheque.empruntsUtilisateur(user)) {
                    std::cout << "Livre " << emprunt.getLivreId() << " - " << emprunt.etatNom()
                              << " (limite " << emprunt.getDateLimite() << ")" << std::endl;
                }
            } else {
                std::cout << "Choix invalide." << std::endl;
            }
        } catch (const BibliothequeException& ex) {
            std::cout << "Erreur: " << ex.what() << std::endl;
        }
    }
}

static void menuStatistiques(Bibliotheque& bibliotheque) {
    std::cout << "\n--- Statistiques ---" << std::endl;
    std::cout << "Top livres empruntes:" << std::endl;
    for (const auto& entree : bibliotheque.topLivres(5)) {
        std::cout << entree.first->getTitre() << " -> " << entree.second << " emprunts" << std::endl;
    }
    std::cout << "\nLivres en retard:" << std::endl;
    for (const auto& emprunt : bibliotheque.empruntsEnRetard()) {
        std::cout << "Livre " << emprunt.getLivreId() << " (utilisateur " << emprunt.getUtilisateurId()
                  << ") - " << emprunt.penalite() << " jours" << std::endl;
    }
    std::cout << "\nActivite utilisateurs:" << std::endl;
    for (const auto& entree : bibliotheque.activiteUtilisateurs()) {
        std::cout << "Utilisateur " << entree.first << " -> " << entree.second << " emprunts" << std::endl;
    }
    std::cout << "\nLivres par categorie:" << std::endl;
    for (const auto& entree : bibliotheque.livresParCategorie()) {
        std::cout << entree.first << " : " << entree.second << std::endl;
    }
}

static void menuSauvegarde(Bibliotheque& bibliotheque) {
    bibliotheque.sauvegarder();
    bibliotheque.exporterRapport("data/rapport.txt");
    std::cout << "Donnees sauvegardees et rapport exporte." << std::endl;
}

int main() {
    Bibliotheque bibliotheque;
    std::cout << "####################" << std::endl;
    std::cout << "Bibliotheque numerique" << std::endl;
    std::cout << "####################" << std::endl;
    while (true) {
        std::cout << "\n--- Menu principal ---" << std::endl;
        std::cout << "1. Livres" << std::endl;
        std::cout << "2. Utilisateurs" << std::endl;
        std::cout << "3. Emprunts" << std::endl;
        std::cout << "4. Statistiques" << std::endl;
        std::cout << "5. Sauvegarder / Export" << std::endl;
        std::cout << "0. Quitter" << std::endl;
        int choix = lireEntier("Choix: ");
        if (choix == 0) {
            bibliotheque.sauvegarder();
            std::cout << "Bibliotheque fermee." << std::endl;
            break;
        }
        switch (choix) {
            case 1:
                menuLivres(bibliotheque);
                break;
            case 2:
                menuUtilisateurs(bibliotheque);
                break;
            case 3:
                menuEmprunts(bibliotheque);
                break;
            case 4:
                menuStatistiques(bibliotheque);
                break;
            case 5:
                menuSauvegarde(bibliotheque);
                break;
            default:
                std::cout << "Choix invalide." << std::endl;
                break;
        }
    }
    return 0;
}
