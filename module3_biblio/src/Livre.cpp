#include "Livre.h"
#include "FichierUtils.h"

#include <sstream>
#include <algorithm>

Livre::Livre(int id,
             const std::string& titre,
             const std::string& auteur,
             int annee,
             const std::string& isbn,
             const std::string& categorie,
             const std::vector<std::string>& motsCles,
             int exemplairesTotal,
             int exemplairesDispo,
             const std::vector<int>& reservations)
    : id_(id),
      titre_(titre),
      auteur_(auteur),
      annee_(annee),
      isbn_(isbn),
      categorie_(categorie),
      motsCles_(motsCles),
      exemplairesTotal_(exemplairesTotal),
      exemplairesDispo_(exemplairesDispo),
      reservations_(reservations) {}

int Livre::getId() const { return id_; }
const std::string& Livre::getTitre() const { return titre_; }
const std::string& Livre::getAuteur() const { return auteur_; }
int Livre::getAnnee() const { return annee_; }
const std::string& Livre::getIsbn() const { return isbn_; }
const std::string& Livre::getCategorie() const { return categorie_; }
int Livre::getExemplairesTotal() const { return exemplairesTotal_; }
int Livre::getExemplairesDispo() const { return exemplairesDispo_; }
const std::vector<std::string>& Livre::getMotsCles() const { return motsCles_; }
const std::vector<int>& Livre::getReservations() const { return reservations_; }

void Livre::modifier(const std::string& titre,
                     const std::string& auteur,
                     int annee,
                     const std::string& isbn,
                     const std::string& categorie,
                     const std::vector<std::string>& motsCles,
                     int exemplairesTotal) {
    titre_ = titre;
    auteur_ = auteur;
    annee_ = annee;
    isbn_ = isbn;
    categorie_ = categorie;
    motsCles_ = motsCles;
    int ecart = exemplairesTotal - exemplairesTotal_;
    exemplairesTotal_ = exemplairesTotal;
    exemplairesDispo_ = std::max(0, exemplairesDispo_ + ecart);
}

bool Livre::disponible() const {
    return exemplairesDispo_ > 0;
}

void Livre::emprunter() {
    if (!disponible()) {
        return;
    }
    --exemplairesDispo_;
}

void Livre::retourner() {
    if (exemplairesDispo_ < exemplairesTotal_) {
        ++exemplairesDispo_;
    }
}

void Livre::ajouterReservation(int utilisateurId) {
    if (std::find(reservations_.begin(), reservations_.end(), utilisateurId) == reservations_.end()) {
        reservations_.push_back(utilisateurId);
    }
}

int Livre::prochainReservation() {
    if (reservations_.empty()) {
        return -1;
    }
    int valeur = reservations_.front();
    reservations_.erase(reservations_.begin());
    return valeur;
}

void Livre::retirerReservation(int utilisateurId) {
    reservations_.erase(std::remove(reservations_.begin(), reservations_.end(), utilisateurId),
                        reservations_.end());
}

bool Livre::aReservations() const {
    return !reservations_.empty();
}

bool Livre::rechercheTitre(const std::string& filtre) const {
    return FichierUtils::toLower(titre_).find(FichierUtils::toLower(filtre)) != std::string::npos;
}

bool Livre::rechercheAuteur(const std::string& filtre) const {
    return FichierUtils::toLower(auteur_).find(FichierUtils::toLower(filtre)) != std::string::npos;
}

bool Livre::rechercheIsbn(const std::string& filtre) const {
    return FichierUtils::toLower(isbn_).find(FichierUtils::toLower(filtre)) != std::string::npos;
}

bool Livre::rechercheCategorie(const std::string& filtre) const {
    return FichierUtils::toLower(categorie_).find(FichierUtils::toLower(filtre)) != std::string::npos;
}

bool Livre::rechercheMotCle(const std::string& filtre) const {
    std::string filtreMin = FichierUtils::toLower(filtre);
    for (const auto& mot : motsCles_) {
        if (FichierUtils::toLower(mot).find(filtreMin) != std::string::npos) {
            return true;
        }
    }
    return false;
}

std::string Livre::chaineDescription() const {
    std::ostringstream oss;
    oss << "[" << id_ << "] " << titre_ << " par " << auteur_ << " (" << annee_ << ")"
        << " - Disponible " << exemplairesDispo_ << "/" << exemplairesTotal_;
    return oss.str();
}

std::string Livre::toCSV() const {
    std::ostringstream oss;
    oss << id_ << ";";
    oss << titre_ << ";";
    oss << auteur_ << ";";
    oss << annee_ << ";";
    oss << isbn_ << ";";
    oss << categorie_ << ";";
    oss << FichierUtils::join(motsCles_, '|') << ";";
    oss << exemplairesTotal_ << ";";
    oss << exemplairesDispo_ << ";";
    std::vector<std::string> reservations;
    for (int val : reservations_) {
        reservations.push_back(std::to_string(val));
    }
    oss << FichierUtils::join(reservations, '|');
    return oss.str();
}

std::shared_ptr<Livre> Livre::fromCSV(const std::string& ligne) {
    auto champs = FichierUtils::split(ligne, ';');
    if (champs.size() < 10) {
        return nullptr;
    }
    int id = std::stoi(champs[0]);
    std::string titre = champs[1];
    std::string auteur = champs[2];
    int annee = std::stoi(champs[3]);
    std::string isbn = champs[4];
    std::string categorie = champs[5];
    std::vector<std::string> motsCles;
    if (!champs[6].empty()) {
        motsCles = FichierUtils::split(champs[6], '|');
    }
    int total = std::stoi(champs[7]);
    int dispo = std::stoi(champs[8]);
    std::vector<int> reservations;
    if (champs.size() > 9 && !champs[9].empty()) {
        auto tokens = FichierUtils::split(champs[9], '|');
        for (const auto& element : tokens) {
            reservations.push_back(std::stoi(element));
        }
    }
    return std::make_shared<Livre>(id, titre, auteur, annee, isbn, categorie, motsCles, total, dispo, reservations);
}
