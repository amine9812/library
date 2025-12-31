#ifndef EMPRUNT_H
#define EMPRUNT_H

#include <string>

enum class EtatEmprunt { EnCours, Rendu, EnRetard };

class Emprunt {
public:
    Emprunt(int id,
            int utilisateurId,
            int livreId,
            const std::string& dateEmprunt,
            const std::string& dateLimite,
            const std::string& dateRetour = "");

    int getId() const;
    int getUtilisateurId() const;
    int getLivreId() const;
    const std::string& getDateEmprunt() const;
    const std::string& getDateLimite() const;
    const std::string& getDateRetour() const;
    EtatEmprunt getEtat() const;
    void marquerRetour(const std::string& date);
    void actualiserEtat();
    int penalite() const;
    std::string toCSV() const;
    static Emprunt fromCSV(const std::string& ligne);
    std::string etatNom() const;

private:
    int id_;
    int utilisateurId_;
    int livreId_;
    std::string dateEmprunt_;
    std::string dateLimite_;
    std::string dateRetour_;
    EtatEmprunt etat_;
};

#endif // EMPRUNT_H
