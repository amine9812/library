#ifndef LIVRE_H
#define LIVRE_H

#include <string>
#include <vector>
#include <memory>

class Livre {
public:
    Livre(int id,
          const std::string& titre,
          const std::string& auteur,
          int annee,
          const std::string& isbn,
          const std::string& categorie,
          const std::vector<std::string>& motsCles,
          int exemplairesTotal,
          int exemplairesDispo,
          const std::vector<int>& reservations = {});

    int getId() const;
    const std::string& getTitre() const;
    const std::string& getAuteur() const;
    int getAnnee() const;
    const std::string& getIsbn() const;
    const std::string& getCategorie() const;
    int getExemplairesTotal() const;
    int getExemplairesDispo() const;
    const std::vector<std::string>& getMotsCles() const;
    const std::vector<int>& getReservations() const;

    void modifier(const std::string& titre,
                  const std::string& auteur,
                  int annee,
                  const std::string& isbn,
                  const std::string& categorie,
                  const std::vector<std::string>& motsCles,
                  int exemplairesTotal);

    bool disponible() const;
    void emprunter();
    void retourner();

    void ajouterReservation(int utilisateurId);
    int prochainReservation();
    void retirerReservation(int utilisateurId);
    bool aReservations() const;

    bool rechercheTitre(const std::string& filtre) const;
    bool rechercheAuteur(const std::string& filtre) const;
    bool rechercheIsbn(const std::string& filtre) const;
    bool rechercheCategorie(const std::string& filtre) const;
    bool rechercheMotCle(const std::string& filtre) const;

    std::string chaineDescription() const;
    std::string toCSV() const;
    static std::shared_ptr<Livre> fromCSV(const std::string& ligne);

private:
    int id_;
    std::string titre_;
    std::string auteur_;
    int annee_;
    std::string isbn_;
    std::string categorie_;
    std::vector<std::string> motsCles_;
    int exemplairesTotal_;
    int exemplairesDispo_;
    std::vector<int> reservations_;
};

#endif // LIVRE_H
