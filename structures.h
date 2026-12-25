#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NOM 50
#define MAX_CONTENU 280

// 1. Liste chaînée pour les IDs d'amis et d'abonnements (Tâche 2)
typedef struct NoeudRelation {
    int idUtilisateur;
    struct NoeudRelation* suivant;
} NoeudRelation;

// 2. Pile (LIFO) pour les publications d'un utilisateur (Tâche 3)
typedef struct Message {
    int idAuteur;
    char nomAuteur[MAX_NOM];
    char contenu[MAX_CONTENU];
    time_t timestamp;
    int ordre;
    struct Message* suivant;
} Message;

// 3. Profil Utilisateur
typedef struct Utilisateur {
    int id;
    char nom[MAX_NOM];
    NoeudRelation* amis;
    NoeudRelation* abonnements;
    Message* pileMessages;
} Utilisateur;

// 4. Nœud de l'Arbre Binaire de Recherche (Tâche 1)
typedef struct NoeudABR {
    Utilisateur user;
    struct NoeudABR* gauche;
    struct NoeudABR* droite;
} NoeudABR;

#endif