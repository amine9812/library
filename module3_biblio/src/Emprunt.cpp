#include "Emprunt.h"
#include "FichierUtils.h"

#include <sstream>
#include <algorithm>

Emprunt::Emprunt(int id,
                 int utilisateurId,
                 int livreId,
                 const std::string& dateEmprunt,
                 const std::string& dateLimite,
                 const std::string& dateRetour)
    : id_(id),
      utilisateurId_(utilisateurId),
      livreId_(livreId),
      dateEmprunt_(dateEmprunt),
      dateLimite_(dateLimite),
      dateRetour_(dateRetour),
      etat_(EtatEmprunt::EnCours) {
    actualiserEtat();
}

int Emprunt::getId() const { return id_; }
int Emprunt::getUtilisateurId() const { return utilisateurId_; }
int Emprunt::getLivreId() const { return livreId_; }
const std::string& Emprunt::getDateEmprunt() const { return dateEmprunt_; }
const std::string& Emprunt::getDateLimite() const { return dateLimite_; }
const std::string& Emprunt::getDateRetour() const { return dateRetour_; }
EtatEmprunt Emprunt::getEtat() const { return etat_; }

void Emprunt::marquerRetour(const std::string& date) {
    dateRetour_ = date;
    actualiserEtat();
}

void Emprunt::actualiserEtat() {
    if (!dateRetour_.empty()) {
        etat_ = EtatEmprunt::Rendu;
        return;
    }
    int retard = FichierUtils::joursEntre(dateLimite_, FichierUtils::dateNow());
    if (retard > 0) {
        etat_ = EtatEmprunt::EnRetard;
    } else {
        etat_ = EtatEmprunt::EnCours;
    }
}

int Emprunt::penalite() const {
    if (etat_ != EtatEmprunt::EnRetard) {
        return 0;
    }
    return std::max(0, FichierUtils::joursEntre(dateLimite_, FichierUtils::dateNow()));
}

std::string Emprunt::toCSV() const {
    std::ostringstream oss;
    oss << id_ << ";" << utilisateurId_ << ";" << livreId_ << ";";
    oss << dateEmprunt_ << ";" << dateLimite_ << ";" << dateRetour_;
    return oss.str();
}

Emprunt Emprunt::fromCSV(const std::string& ligne) {
    auto champs = FichierUtils::split(ligne, ';');
    int id = std::stoi(champs[0]);
    int utilisateurId = std::stoi(champs[1]);
    int livreId = std::stoi(champs[2]);
    std::string dateEmprunt = champs[3];
    std::string dateLimite = champs[4];
    std::string dateRetour;
    if (champs.size() > 5) {
        dateRetour = champs[5];
    }
    return Emprunt(id, utilisateurId, livreId, dateEmprunt, dateLimite, dateRetour);
}

std::string Emprunt::etatNom() const {
    switch (etat_) {
        case EtatEmprunt::EnCours:
            return "EnCours";
        case EtatEmprunt::EnRetard:
            return "EnRetard";
        case EtatEmprunt::Rendu:
            return "Rendu";
    }
    return "EnCours";
}
