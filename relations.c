#include "relations.h"

int existeDansListe(NoeudRelation* tete, int idCible) {
    NoeudRelation* courant = tete;
    while (courant != NULL) {
        if (courant->idUtilisateur == idCible) {
            return 1; // Trouvé
        }
        courant = courant->suivant;
    }
    return 0; // Absent
}

// Insertion en tête de liste chaînée (O(1))
static NoeudRelation* insererEnTete(NoeudRelation* tete, int idCible) {
    NoeudRelation* nouveau = (NoeudRelation*)malloc(sizeof(NoeudRelation));
    if (!nouveau) {
        printf("Erreur d'allocation memoire !\n");
        return tete;
    }
    nouveau->idUtilisateur = idCible;
    nouveau->suivant = tete;
    return nouveau;
}

// Suppression d'un ID dans une liste chaînée
static NoeudRelation* supprimerDeListe(NoeudRelation* tete, int idCible) {
    NoeudRelation* courant = tete;
    NoeudRelation* precedent = NULL;

    while (courant != NULL && courant->idUtilisateur != idCible) {
        precedent = courant;
        courant = courant->suivant;
    }

    if (courant == NULL) return tete; // Non trouvé

    if (precedent == NULL) {
        tete = courant->suivant; // Suppression en tête
    } else {
        precedent->suivant = courant->suivant;
    }
    free(courant);
    return tete;
}

void ajouterAmi(NoeudABR* racine, int id1, int id2) {
    if (id1 == id2) {
        printf("[Erreur] Un utilisateur ne peut pas etre ami avec lui-meme.\n");
        return;
    }
    NoeudABR* u1 = rechercherUtilisateur(racine, id1);
    NoeudABR* u2 = rechercherUtilisateur(racine, id2);

    if (!u1 || !u2) {
        printf("[Erreur] L'un des utilisateurs (ID %d ou %d) est introuvable.\n", id1, id2);
        return;
    }
    if (existeDansListe(u1->user.amis, id2)) {
        printf("[Info] %s et %s sont deja amis.\n", u1->user.nom, u2->user.nom);
        return;
    }

    // Relation symétrique : ajout des deux côtés
    u1->user.amis = insererEnTete(u1->user.amis, id2);
    u2->user.amis = insererEnTete(u2->user.amis, id1);
    printf("[Succes] %s et %s sont maintenant amis !\n", u1->user.nom, u2->user.nom);
}

void retirerAmi(NoeudABR* racine, int id1, int id2) {
    NoeudABR* u1 = rechercherUtilisateur(racine, id1);
    NoeudABR* u2 = rechercherUtilisateur(racine, id2);

    if (!u1 || !u2) {
        printf("[Erreur] Utilisateur introuvable.\n");
        return;
    }
    u1->user.amis = supprimerDeListe(u1->user.amis, id2);
    u2->user.amis = supprimerDeListe(u2->user.amis, id1);
    printf("[Info] Amitie supprimee entre %s et %s.\n", u1->user.nom, u2->user.nom);
}

void suivreUtilisateur(NoeudABR* racine, int idAbonne, int idCible) {
    if (idAbonne == idCible) {
        printf("[Erreur] Impossible de s'abonner a soi-meme.\n");
        return;
    }
    NoeudABR* abonne = rechercherUtilisateur(racine, idAbonne);
    NoeudABR* cible = rechercherUtilisateur(racine, idCible);

    if (!abonne || !cible) {
        printf("[Erreur] Utilisateur introuvable.\n");
        return;
    }
    if (existeDansListe(abonne->user.abonnements, idCible)) {
        printf("[Info] %s suit deja %s.\n", abonne->user.nom, cible->user.nom);
        return;
    }

    // Relation asymétrique : ajout uniquement chez l'abonné
    abonne->user.abonnements = insererEnTete(abonne->user.abonnements, idCible);
    printf("[Succes] %s s'est abonne a %s.\n", abonne->user.nom, cible->user.nom);
}

void seDesabonner(NoeudABR* racine, int idAbonne, int idCible) {
    NoeudABR* abonne = rechercherUtilisateur(racine, idAbonne);
    if (!abonne) return;
    abonne->user.abonnements = supprimerDeListe(abonne->user.abonnements, idCible);
    printf("[Info] Desabonnement effectue.\n");
}

void afficherRelations(NoeudABR* racine, int idUtilisateur) {
    NoeudABR* noeud = rechercherUtilisateur(racine, idUtilisateur);
    if (!noeud) {
        printf("[Erreur] Utilisateur ID %d introuvable.\n", idUtilisateur);
        return;
    }

    printf("\n=== Relations de %s (ID: %d) ===\n", noeud->user.nom, noeud->user.id);
    
    printf("Amis : ");
    NoeudRelation* courant = noeud->user.amis;
    if (!courant) printf("Aucun");
    while (courant != NULL) {
        NoeudABR* ami = rechercherUtilisateur(racine, courant->idUtilisateur);
        if (ami) printf("%s (ID:%d) ", ami->user.nom, ami->user.id);
        courant = courant->suivant;
    }

    printf("\nAbonnements : ");
    courant = noeud->user.abonnements;
    if (!courant) printf("Aucun");
    while (courant != NULL) {
        NoeudABR* suivi = rechercherUtilisateur(racine, courant->idUtilisateur);
        if (suivi) printf("%s (ID:%d) ", suivi->user.nom, suivi->user.id);
        courant = courant->suivant;
    }
    printf("\n===================================\n");
}

void nettoyerRelationsGlobal(NoeudABR* racine, int idSupprime) {
    if (racine != NULL) {
        racine->user.amis = supprimerDeListe(racine->user.amis, idSupprime);
        racine->user.abonnements = supprimerDeListe(racine->user.abonnements, idSupprime);
        nettoyerRelationsGlobal(racine->gauche, idSupprime);
        nettoyerRelationsGlobal(racine->droite, idSupprime);
    }
}

void suggererAmis(NoeudABR* racine, int idUtilisateur) {
    NoeudABR* u = rechercherUtilisateur(racine, idUtilisateur);
    if (!u) {
        printf("[Erreur] Utilisateur ID %d introuvable.\n", idUtilisateur);
        return;
    }

    printf("\n=== Suggestions d'amis pour %s ===\n", u->user.nom);
    NoeudRelation* dejaSuggeres = NULL;
    int trouve = 0;

    // Parcourir chaque ami direct de U
    NoeudRelation* amiDirectRel = u->user.amis;
    while (amiDirectRel != NULL) {
        NoeudABR* amiDirect = rechercherUtilisateur(racine, amiDirectRel->idUtilisateur);
        if (amiDirect) {
            // Parcourir les amis de cet ami (niveau 2)
            NoeudRelation* amiDeAmiRel = amiDirect->user.amis;
            while (amiDeAmiRel != NULL) {
                int idCandidat = amiDeAmiRel->idUtilisateur;

                // Le candidat ne doit pas être U, ni déjà ami avec U, ni déjà affiché
                if (idCandidat != idUtilisateur &&
                    !existeDansListe(u->user.amis, idCandidat) &&
                    !existeDansListe(dejaSuggeres, idCandidat)) {
                    
                    NoeudABR* candidat = rechercherUtilisateur(racine, idCandidat);
                    if (candidat) {
                        printf(" * %s (ID: %d) - Ami en commun : %s\n",
                               candidat->user.nom, candidat->user.id, amiDirect->user.nom);
                        dejaSuggeres = insererEnTete(dejaSuggeres, idCandidat);
                        trouve = 1;
                    }
                }
                amiDeAmiRel = amiDeAmiRel->suivant;
            }
        }
        amiDirectRel = amiDirectRel->suivant;
    }

    if (!trouve) {
        printf("Aucune suggestion disponible pour le moment.\n");
    }
    printf("=====================================\n");

    // Libérer la liste temporaire des suggestions
    while (dejaSuggeres != NULL) {
        NoeudRelation* tmp = dejaSuggeres;
        dejaSuggeres = dejaSuggeres->suivant;
        free(tmp);
    }
}