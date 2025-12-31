Bibliotheque numerique
======================

Description:
  Application console C++17 de gestion d'une bibliotheque avec livres, utilisateurs, emprunts,
  reservations et statistiques. Le code utilise uniquement la STL et des smart pointers.

Structure:
  - src/ : tous les fichiers sources et headers.
  - data/ : fichiers CSV persistants (livres, utilisateurs, emprunts).

Compilation (Dev-C++ / g++):
  1. Ouvrir un terminal ou la console de Dev-C++.
  2. Se placer dans le dossier racine du projet.
  3. Lancer la commande :
     g++ -std=c++17 src/*.cpp -o Bibliotheque
  4. Le binaire `Bibliotheque` peut etre lance depuis la console.

Utilisation:
  - Un menu principal permet d'acceder aux sous-menus Livres, Utilisateurs, Emprunts, Statistiques et Sauvegarde.
  - Les donnees sont chargees automatiquement depuis data/ et sauvegardees a la sortie.
  - Le sous-menu "Sauvegarder / Export" force une ecriture et genere data/rapport.txt.

Fonctionnalites principales:
  * Gestion de livres (ajouter, modifier, supprimer: suppression uniquement par admin).
  * Recherche multi-critere, tri, et pagination des listes de livres.
  * Utilisateurs herites (Etudiant, Enseignant, Admin) avec durees d'emprunt differentes.
  * Emprunts, retours, historique, penalites et reservations automatiques.
  * Statistiques top-livres, livres en retard, repartition par categorie et activite par utilisateur.
  * Export de rapport texte + sauvegarde sur fichiers CSV.
