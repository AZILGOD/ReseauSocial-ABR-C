#include "messages.h"

// Compteur global pour départager deux messages publiés la même seconde
static int compteurGlobalPosts = 0;

// Utilitaire pour formater le timestamp en texte lisible (ex: "25/12/2026 22:40:12")
static void formaterDate(time_t t, char* buffer, size_t taille) {
    struct tm* infoTemps = localtime(&t);
    strftime(buffer, taille, "%d/%m/%Y %H:%M:%S", infoTemps);
}

void publierMessage(NoeudABR* racine, int idAuteur, const char* contenu) {
    NoeudABR* auteur = rechercherUtilisateur(racine, idAuteur);
    if (!auteur) {
        printf("[Erreur] Utilisateur ID %d introuvable.\n", idAuteur);
        return;
    }

    Message* nouveau = (Message*)malloc(sizeof(Message));
    if (!nouveau) {
        printf("Erreur d'allocation memoire !\n");
        return;
    }

    nouveau->idAuteur = auteur->user.id;
    strncpy(nouveau->nomAuteur, auteur->user.nom, MAX_NOM - 1);
    nouveau->nomAuteur[MAX_NOM - 1] = '\0';
    
    strncpy(nouveau->contenu, contenu, MAX_CONTENU - 1);
    nouveau->contenu[MAX_CONTENU - 1] = '\0';

    nouveau->timestamp = time(NULL);
    nouveau->ordre = ++compteurGlobalPosts;

    // Empilement (Push) au sommet de la pile LIFO
    nouveau->suivant = auteur->user.pileMessages;
    auteur->user.pileMessages = nouveau;

    printf("[Succes] Publication ajoutee au mur de %s.\n", auteur->user.nom);
}

void afficherPublicationsUtilisateur(NoeudABR* racine, int idUtilisateur) {
    NoeudABR* noeud = rechercherUtilisateur(racine, idUtilisateur);
    if (!noeud) {
        printf("[Erreur] Utilisateur ID %d introuvable.\n", idUtilisateur);
        return;
    }

    printf("\n--- Mur de %s (ID: %d) ---\n", noeud->user.nom, noeud->user.id);
    Message* courant = noeud->user.pileMessages;
    if (!courant) {
        printf("Aucune publication pour le moment.\n");
        return;
    }

    char dateStr[30];
    while (courant != NULL) {
        formaterDate(courant->timestamp, dateStr, sizeof(dateStr));
        printf("[%s] %s\n", dateStr, courant->contenu);
        courant = courant->suivant;
    }
    printf("-----------------------------\n");
}

// Comparateur pour qsort : trie du plus récent (ordre élevé) au plus ancien
static int comparerMessagesDesc(const void* a, const void* b) {
    Message* m1 = *(Message**)a;
    Message* m2 = *(Message**)b;
    return m2->ordre - m1->ordre;
}

void afficherTimeline(NoeudABR* racine, int idUtilisateur, int limiteMax) {
    NoeudABR* u = rechercherUtilisateur(racine, idUtilisateur);
    if (!u) {
        printf("[Erreur] Utilisateur ID %d introuvable.\n", idUtilisateur);
        return;
    }

    // 1. Compter le nombre total de messages des amis et abonnements
    int capacite = 100;
    int nbMessages = 0;
    Message** flux = (Message**)malloc(capacite * sizeof(Message*));
    if (!flux) return;

    // Parcourir les amis
    NoeudRelation* rel = u->user.amis;
    while (rel != NULL) {
        NoeudABR* ami = rechercherUtilisateur(racine, rel->idUtilisateur);
        if (ami) {
            Message* msg = ami->user.pileMessages;
            while (msg != NULL) {
                if (nbMessages >= capacite) {
                    capacite *= 2;
                    flux = (Message**)realloc(flux, capacite * sizeof(Message*));
                }
                flux[nbMessages++] = msg;
                msg = msg->suivant;
            }
        }
        rel = rel->suivant;
    }

    // Parcourir les abonnements (en évitant les doublons si déjà ami)
    rel = u->user.abonnements;
    while (rel != NULL) {
        if (!existeDansListe(u->user.amis, rel->idUtilisateur)) {
            NoeudABR* suivi = rechercherUtilisateur(racine, rel->idUtilisateur);
            if (suivi) {
                Message* msg = suivi->user.pileMessages;
                while (msg != NULL) {
                    if (nbMessages >= capacite) {
                        capacite *= 2;
                        flux = (Message**)realloc(flux, capacite * sizeof(Message*));
                    }
                    flux[nbMessages++] = msg;
                    msg = msg->suivant;
                }
            }
        }
        rel = rel->suivant;
    }

    printf("\n================ TIMELINE DE %s ================\n", u->user.nom);
    if (nbMessages == 0) {
        printf("Votre fil d'actualite est vide. Ajoutez des amis ou abonnements !\n");
        free(flux);
        return;
    }

    // 2. Trier tous les messages collectés du plus récent au plus ancien
    qsort(flux, nbMessages, sizeof(Message*), comparerMessagesDesc);

    // 3. Afficher jusqu'à limiteMax publications
    int aAfficher = (nbMessages < limiteMax) ? nbMessages : limiteMax;
    char dateStr[30];
    for (int i = 0; i < aAfficher; i++) {
        formaterDate(flux[i]->timestamp, dateStr, sizeof(dateStr));
        printf("@%s (ID:%d) | %s\n  \"%s\"\n\n",
               flux[i]->nomAuteur, flux[i]->idAuteur, dateStr, flux[i]->contenu);
    }
    printf("==================================================\n");

    free(flux); // Libère uniquement le tableau de pointeurs, pas les messages eux-mêmes !
}