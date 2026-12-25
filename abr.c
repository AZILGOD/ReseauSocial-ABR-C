#include "abr.h"

// Fonction utilitaire interne pour allouer un nouveau nœud
static NoeudABR* creerNoeud(int id, const char* nom) {
    NoeudABR* nouveau = (NoeudABR*)malloc(sizeof(NoeudABR));
    if (!nouveau) {
        printf("Erreur d'allocation memoire !\n");
        return NULL;
    }
    nouveau->user.id = id;
    strncpy(nouveau->user.nom, nom, MAX_NOM - 1);
    nouveau->user.nom[MAX_NOM - 1] = '\0';
    
    // Initialisation des listes chaînées et de la pile à NULL
    nouveau->user.amis = NULL;
    nouveau->user.abonnements = NULL;
    nouveau->user.pileMessages = NULL;
    
    nouveau->gauche = NULL;
    nouveau->droite = NULL;
    return nouveau;
}

// Fonction utilitaire pour libérer les listes et messages d'un utilisateur
static void libererDonneesUtilisateur(Utilisateur* u) {
    NoeudRelation* tmpRel;
    while (u->amis != NULL) {
        tmpRel = u->amis;
        u->amis = u->amis->suivant;
        free(tmpRel);
    }
    while (u->abonnements != NULL) {
        tmpRel = u->abonnements;
        u->abonnements = u->abonnements->suivant;
        free(tmpRel);
    }
    Message* tmpMsg;
    while (u->pileMessages != NULL) {
        tmpMsg = u->pileMessages;
        u->pileMessages = u->pileMessages->suivant;
        free(tmpMsg);
    }
}

NoeudABR* insererUtilisateur(NoeudABR* racine, int id, const char* nom) {
    if (racine == NULL) {
        return creerNoeud(id, nom);
    }
    if (id < racine->user.id) {
        racine->gauche = insererUtilisateur(racine->gauche, id, nom);
    } else if (id > racine->user.id) {
        racine->droite = insererUtilisateur(racine->droite, id, nom);
    } else {
        printf("[Erreur] L'ID %d existe deja !\n", id);
    }
    return racine;
}

NoeudABR* rechercherUtilisateur(NoeudABR* racine, int id) {
    if (racine == NULL || racine->user.id == id) {
        return racine;
    }
    if (id < racine->user.id) {
        return rechercherUtilisateur(racine->gauche, id);
    }
    return rechercherUtilisateur(racine->droite, id);
}

// Trouve le nœud avec le plus petit ID (utilisé pour la suppression cas 3)
static NoeudABR* trouverMinimum(NoeudABR* noeud) {
    NoeudABR* courant = noeud;
    while (courant && courant->gauche != NULL) {
        courant = courant->gauche;
    }
    return courant;
}

NoeudABR* supprimerUtilisateur(NoeudABR* racine, int id) {
    if (racine == NULL) {
        printf("[Info] Utilisateur ID %d introuvable.\n", id);
        return NULL;
    }

    if (id < racine->user.id) {
        racine->gauche = supprimerUtilisateur(racine->gauche, id);
    } else if (id > racine->user.id) {
        racine->droite = supprimerUtilisateur(racine->droite, id);
    } else {
        // Nœud trouvé !
        // Cas 1 & 2 : 0 ou 1 enfant
        if (racine->gauche == NULL) {
            NoeudABR* temp = racine->droite;
            libererDonneesUtilisateur(&racine->user);
            free(racine);
            return temp;
        } else if (racine->droite == NULL) {
            NoeudABR* temp = racine->gauche;
            libererDonneesUtilisateur(&racine->user);
            free(racine);
            return temp;
        }

        // Cas 3 : 2 enfants -> on remplace par le successeur à droite
        NoeudABR* successeur = trouverMinimum(racine->droite);
        
        // Libérer les anciennes listes du nœud supprimé avant transfert
        libererDonneesUtilisateur(&racine->user);
        
        // Transférer les données et les pointeurs du successeur vers racine
        racine->user = successeur->user;
        
        // Mettre les pointeurs du successeur à NULL pour ne pas les libérer lors de sa suppression
        successeur->user.amis = NULL;
        successeur->user.abonnements = NULL;
        successeur->user.pileMessages = NULL;

        racine->droite = supprimerUtilisateur(racine->droite, successeur->user.id);
    }
    return racine;
}

void afficherUtilisateursInfixe(NoeudABR* racine) {
    if (racine != NULL) {
        afficherUtilisateursInfixe(racine->gauche);
        printf(" - [ID: %d] %s\n", racine->user.id, racine->user.nom);
        afficherUtilisateursInfixe(racine->droite);
    }
}

void libererABR(NoeudABR* racine) {
    if (racine != NULL) {
        libererABR(racine->gauche);
        libererABR(racine->droite);
        libererDonneesUtilisateur(&racine->user);
        free(racine);
    }
}

void rechercherUtilisateurParNom(NoeudABR* racine, const char* nomRecherche) {
    if (racine != NULL) {
        rechercherUtilisateurParNom(racine->gauche, nomRecherche);
        // strcasecmp (ou _stricmp sur Windows) compare sans tenir compte des majuscules/minuscules
        if (strstr(racine->user.nom, nomRecherche) != NULL) {
            printf(" -> Trouve : %s (ID: %d)\n", racine->user.nom, racine->user.id);
        }
        rechercherUtilisateurParNom(racine->droite, nomRecherche);
    }
}