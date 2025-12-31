#ifndef UTILISATEUR_H
#define UTILISATEUR_H

#include <string>
#include <memory>

class Utilisateur {
public:
    enum class Role { Etudiant, Enseignant, Admin };

    Utilisateur(int id, const std::string& nom, const std::string& email, Role role);
    virtual ~Utilisateur() = default;

    int getId() const;
    const std::string& getNom() const;
    const std::string& getEmail() const;
    Role getRole() const;

    void setNom(const std::string& nom);
    void setEmail(const std::string& email);
    void setId(int id);

    virtual std::string getRoleNom() const = 0;
    virtual int getDureeEmprunt() const = 0;
    virtual bool peutSupprimerLivre() const;

    virtual std::string toCSV() const;
    static std::shared_ptr<Utilisateur> fromCSV(const std::string& ligne);
    static std::string roleToString(Role role);
    static Role stringToRole(const std::string& texte);

protected:
    void definirRole(Role role);

private:
    int id_;
    std::string nom_;
    std::string email_;
    Role role_;
};

class Etudiant : public Utilisateur {
public:
    Etudiant(int id, const std::string& nom, const std::string& email);
    std::string getRoleNom() const override;
    int getDureeEmprunt() const override;
};

class Enseignant : public Utilisateur {
public:
    Enseignant(int id, const std::string& nom, const std::string& email);
    std::string getRoleNom() const override;
    int getDureeEmprunt() const override;
};

class Admin : public Utilisateur {
public:
    Admin(int id, const std::string& nom, const std::string& email);
    std::string getRoleNom() const override;
    int getDureeEmprunt() const override;
    bool peutSupprimerLivre() const override;
};

#endif // UTILISATEUR_H
