#include "Utilisateur.h"
#include "FichierUtils.h"

#include <sstream>

Utilisateur::Utilisateur(int id, const std::string& nom, const std::string& email, Role role)
    : id_(id), nom_(nom), email_(email), role_(role) {}

int Utilisateur::getId() const {
    return id_;
}

const std::string& Utilisateur::getNom() const {
    return nom_;
}

const std::string& Utilisateur::getEmail() const {
    return email_;
}

Utilisateur::Role Utilisateur::getRole() const {
    return role_;
}

void Utilisateur::setNom(const std::string& nom) {
    nom_ = nom;
}

void Utilisateur::setEmail(const std::string& email) {
    email_ = email;
}

void Utilisateur::setId(int id) {
    id_ = id;
}

bool Utilisateur::peutSupprimerLivre() const {
    return false;
}

std::string Utilisateur::toCSV() const {
    std::ostringstream oss;
    oss << id_ << ";" << nom_ << ";" << email_ << ";" << roleToString(role_);
    return oss.str();
}

std::shared_ptr<Utilisateur> Utilisateur::fromCSV(const std::string& ligne) {
    auto champs = FichierUtils::split(ligne, ';');
    if (champs.size() < 4) {
        return nullptr;
    }
    int id = std::stoi(champs[0]);
    std::string nom = champs[1];
    std::string email = champs[2];
    Role role = stringToRole(champs[3]);
    switch (role) {
        case Role::Etudiant:
            return std::make_shared<Etudiant>(id, nom, email);
        case Role::Enseignant:
            return std::make_shared<Enseignant>(id, nom, email);
        case Role::Admin:
            return std::make_shared<Admin>(id, nom, email);
    }
    return nullptr;
}

std::string Utilisateur::roleToString(Role role) {
    switch (role) {
        case Role::Etudiant:
            return "Etudiant";
        case Role::Enseignant:
            return "Enseignant";
        case Role::Admin:
            return "Admin";
    }
    return "Etudiant";
}

Utilisateur::Role Utilisateur::stringToRole(const std::string& texte) {
    std::string min = FichierUtils::toLower(texte);
    if (min == "enseignant") {
        return Role::Enseignant;
    }
    if (min == "admin") {
        return Role::Admin;
    }
    return Role::Etudiant;
}

void Utilisateur::definirRole(Role role) {
    role_ = role;
}

Etudiant::Etudiant(int id, const std::string& nom, const std::string& email)
    : Utilisateur(id, nom, email, Role::Etudiant) {}

std::string Etudiant::getRoleNom() const {
    return "Etudiant";
}

int Etudiant::getDureeEmprunt() const {
    return 14;
}

Enseignant::Enseignant(int id, const std::string& nom, const std::string& email)
    : Utilisateur(id, nom, email, Role::Enseignant) {}

std::string Enseignant::getRoleNom() const {
    return "Enseignant";
}

int Enseignant::getDureeEmprunt() const {
    return 28;
}

Admin::Admin(int id, const std::string& nom, const std::string& email)
    : Utilisateur(id, nom, email, Role::Admin) {}

std::string Admin::getRoleNom() const {
    return "Admin";
}

int Admin::getDureeEmprunt() const {
    return 60;
}

bool Admin::peutSupprimerLivre() const {
    return true;
}
