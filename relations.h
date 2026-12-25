#ifndef RELATIONS_H
#define RELATIONS_H

#include "structures.h"
#include "abr.h"

// Vérifie si un ID cible est déjà présent dans une liste chaînée
int existeDansListe(NoeudRelation* tete, int idCible);

// Ajoute une relation d'amitié (bidirectionnelle entre id1 et id2)
void ajouterAmi(NoeudABR* racine, int id1, int id2);

// Supprime une relation d'amitié (bidirectionnelle)
void retirerAmi(NoeudABR* racine, int id1, int id2);

// Abonne idAbonne à idCible (unidirectionnel)
void suivreUtilisateur(NoeudABR* racine, int idAbonne, int idCible);

// Désabonne idAbonne de idCible
void seDesabonner(NoeudABR* racine, int idAbonne, int idCible);

// Affiche les amis et abonnements d'un utilisateur (avec leurs noms depuis l'ABR)
void afficherRelations(NoeudABR* racine, int idUtilisateur);

// Retire toute trace d'un idSupprime dans les listes des autres utilisateurs
void nettoyerRelationsGlobal(NoeudABR* racine, int idSupprime);

// Tâche Bonus : Suggère des amis en commun (amis d'amis)
void suggererAmis(NoeudABR* racine, int idUtilisateur);

#endif