#ifndef ABR_H
#define ABR_H

#include "structures.h"

// Crée et insère un utilisateur dans l'ABR (trié par ID)
NoeudABR* insererUtilisateur(NoeudABR* racine, int id, const char* nom);

// Recherche un utilisateur par son ID (renvoie NULL s'il n'existe pas)
NoeudABR* rechercherUtilisateur(NoeudABR* racine, int id);

// Supprime un utilisateur de l'ABR par son ID et libère sa mémoire
NoeudABR* supprimerUtilisateur(NoeudABR* racine, int id);

// Affiche tous les utilisateurs par ordre croissant d'ID (Parcours infixe)
void afficherUtilisateursInfixe(NoeudABR* racine);

// Libère tout l'arbre en fin de programme
void libererABR(NoeudABR* racine);

// Tâche Bonus : Recherche un utilisateur par son nom (parcours de l'ABR)
void rechercherUtilisateurParNom(NoeudABR* racine, const char* nomRecherche);

#endif