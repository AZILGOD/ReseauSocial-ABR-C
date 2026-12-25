#include "fichiers.h"

// Structure sans pointeurs pour l'écriture propre dans le fichier binaire
typedef struct {
    int id;
    char nom[MAX_NOM];
} UtilisateurSerialise;

// Parcours PRÉFIXE pour préserver la forme exacte de l'ABR lors de la sauvegarde
static void sauvegarderABRPrefixe(NoeudABR* racine, FILE* f) {
    if (racine != NULL) {
        UtilisateurSerialise data;
        data.id = racine->user.id;
        strncpy(data.nom, racine->user.nom, MAX_NOM);
        
        fwrite(&data, sizeof(UtilisateurSerialise), 1, f);
        
        sauvegarderABRPrefixe(racine->gauche, f);
        sauvegarderABRPrefixe(racine->droite, f);
    }
}

// Parcours de l'ABR pour écrire toutes les relations dans relations.txt
static void sauvegarderRelationsRec(NoeudABR* racine, FILE* f) {
    if (racine != NULL) {
        // 1. Sauvegarder les amis (uniquement si id < idAmi pour éviter les doublons)
        NoeudRelation* courant = racine->user.amis;
        while (courant != NULL) {
            if (racine->user.id < courant->idUtilisateur) {
                fprintf(f, "AMI %d %d\n", racine->user.id, courant->idUtilisateur);
            }
            courant = courant->suivant;
        }

        // 2. Sauvegarder les abonnements (unidirectionnels)
        courant = racine->user.abonnements;
        while (courant != NULL) {
            fprintf(f, "ABO %d %d\n", racine->user.id, courant->idUtilisateur);
            courant = courant->suivant;
        }

        sauvegarderRelationsRec(racine->gauche, f);
        sauvegarderRelationsRec(racine->droite, f);
    }
}

void sauvegarderDonnees(NoeudABR* racine, const char* fichierUsers, const char* fichierRel) {
    // Sauvegarde binaire des utilisateurs
    FILE* fUsers = fopen(fichierUsers, "wb");
    if (!fUsers) {
        printf("[Erreur] Impossible d'ouvrir %s en ecriture.\n", fichierUsers);
        return;
    }
    sauvegarderABRPrefixe(racine, fUsers);
    fclose(fUsers);

    // Sauvegarde texte des relations
    FILE* fRel = fopen(fichierRel, "w");
    if (!fRel) {
        printf("[Erreur] Impossible d'ouvrir %s en ecriture.\n", fichierRel);
        return;
    }
    sauvegarderRelationsRec(racine, fRel);
    fclose(fRel);

    printf("[Succes] Donnees sauvegardees (%s et %s).\n", fichierUsers, fichierRel);
}

NoeudABR* chargerDonnees(const char* fichierUsers, const char* fichierRel) {
    NoeudABR* racine = NULL;

    // 1. Chargement de l'ABR depuis le fichier binaire
    FILE* fUsers = fopen(fichierUsers, "rb");
    if (fUsers != NULL) {
        UtilisateurSerialise data;
        while (fread(&data, sizeof(UtilisateurSerialise), 1, fUsers) == 1) {
            racine = insererUtilisateur(racine, data.id, data.nom);
        }
        fclose(fUsers);
        printf("[Info] Utilisateurs charges depuis %s.\n", fichierUsers);
    } else {
        printf("[Info] Aucun fichier %s trouve (demarrage a vide).\n", fichierUsers);
        return NULL;
    }

    // 2. Chargement des relations depuis le fichier texte
    FILE* fRel = fopen(fichierRel, "r");
    if (fRel != NULL) {
        char type[10];
        int id1, id2;
        while (fscanf(fRel, "%9s %d %d", type, &id1, &id2) == 3) {
            if (strcmp(type, "AMI") == 0) {
                ajouterAmi(racine, id1, id2);
            } else if (strcmp(type, "ABO") == 0) {
                suivreUtilisateur(racine, id1, id2);
            }
        }
        fclose(fRel);
        printf("[Info] Relations chargees depuis %s.\n", fichierRel);
    }

    return racine;
}