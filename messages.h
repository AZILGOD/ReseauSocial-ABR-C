#ifndef MESSAGES_H
#define MESSAGES_H

#include "structures.h"
#include "abr.h"
#include "relations.h"

// Empile une nouvelle publication sur la pile de l'utilisateur (Push LIFO)
void publierMessage(NoeudABR* racine, int idAuteur, const char* contenu);

// Affiche le mur personnel d'un utilisateur (sa propre pile)
void afficherPublicationsUtilisateur(NoeudABR* racine, int idUtilisateur);

// Construit et affiche le fil d'actualité (fusion des amis + abonnements triée par récence)
void afficherTimeline(NoeudABR* racine, int idUtilisateur, int limiteMax);

#endif