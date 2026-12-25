#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structures.h"
#include "abr.h"
#include "relations.h"
#include "messages.h"
#include "fichiers.h"

#define FICHIER_USERS "utilisateurs.bin"
#define FICHIER_REL "relations.txt"

// Vide le buffer d'entrée après un scanf pour éviter les bugs avec fgets
void viderBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void afficherMenu() {
    printf("\n==================================================\n");
    printf("       RESEAU SOCIAL SIMPLIFIE (ABR & LISTES)     \n");
    printf("==================================================\n");
    printf(" [GESTION UTILISATEURS - ABR]\n");
    printf("  1. Ajouter un utilisateur\n");
    printf("  2. Rechercher un utilisateur (par ID)\n");
    printf("  3. Rechercher un utilisateur (par Nom) [BONUS]\n");
    printf("  4. Supprimer un utilisateur\n");
    printf("  5. Afficher tous les utilisateurs (tries par ID)\n");
    printf("\n [GESTION RELATIONS - LISTES CHAINEES]\n");
    printf("  6. Ajouter un ami (relation bidirectionnelle)\n");
    printf("  7. Retirer un ami\n");
    printf("  8. S'abonner a un utilisateur (unidirectionnel)\n");
    printf("  9. Se desabonner\n");
    printf(" 10. Afficher les amis et abonnements d'un utilisateur\n");
    printf(" 11. Suggestions d'amis (amis en commun) [BONUS]\n");
    printf("\n [PUBLICATIONS & TIMELINE - PILES]\n");
    printf(" 12. Publier un message\n");
    printf(" 13. Voir le mur personnel d'un utilisateur\n");
    printf(" 14. Afficher le fil d'actualite (Timeline)\n");
    printf("\n [PERSISTANCE & SYSTEME]\n");
    printf(" 15. Sauvegarder manuellement\n");
    printf("  0. Sauvegarder et Quitter\n");
    printf("==================================================\n");
    printf("Votre choix : ");
}

int main() {
    // Chargement automatique des données au démarrage (Tâche 4)
    printf("=== Demarrage de l'application ===\n");
    NoeudABR* reseau = chargerDonnees(FICHIER_USERS, FICHIER_REL);

    int choix = -1;
    int id1, id2;
    char nom[MAX_NOM];
    char contenu[MAX_CONTENU];

    while (choix != 0) {
        afficherMenu();
        if (scanf("%d", &choix) != 1) {
            printf("[Erreur] Veuillez entrer un nombre valide.\n");
            viderBuffer();
            continue;
        }
        viderBuffer();

        switch (choix) {
            case 1:
                printf("ID du nouvel utilisateur : ");
                scanf("%d", &id1);
                viderBuffer();
                printf("Nom de l'utilisateur : ");
                fgets(nom, MAX_NOM, stdin);
                nom[strcspn(nom, "\n")] = '\0'; // Retire le retour à la ligne
                reseau = insererUtilisateur(reseau, id1, nom);
                break;

            case 2:
                printf("ID a rechercher : ");
                scanf("%d", &id1);
                viderBuffer();
                {
                    NoeudABR* u = rechercherUtilisateur(reseau, id1);
                    if (u) printf("[Trouve] ID: %d | Nom: %s\n", u->user.id, u->user.nom);
                    else printf("[Info] Aucun utilisateur avec l'ID %d.\n", id1);
                }
                break;

            case 3:
                printf("Nom (ou partie du nom) a rechercher : ");
                fgets(nom, MAX_NOM, stdin);
                nom[strcspn(nom, "\n")] = '\0';
                printf("Resultats de recherche pour \"%s\" :\n", nom);
                rechercherUtilisateurParNom(reseau, nom);
                break;

            case 4:
                printf("ID de l'utilisateur a supprimer : ");
                scanf("%d", &id1);
                viderBuffer();
                nettoyerRelationsGlobal(reseau, id1);
                reseau = supprimerUtilisateur(reseau, id1);
                printf("[Info] Operation terminee.\n");
                break;

            case 5:
                printf("\n--- Liste des utilisateurs (Ordre croissant d'ID) ---\n");
                if (!reseau) printf("Aucun utilisateur enregistre.\n");
                else afficherUtilisateursInfixe(reseau);
                break;

            case 6:
                printf("ID du premier utilisateur : ");
                scanf("%d", &id1);
                printf("ID du second utilisateur (ami) : ");
                scanf("%d", &id2);
                viderBuffer();
                ajouterAmi(reseau, id1, id2);
                break;

            case 7:
                printf("ID du premier utilisateur : ");
                scanf("%d", &id1);
                printf("ID de l'ami a retirer : ");
                scanf("%d", &id2);
                viderBuffer();
                retirerAmi(reseau, id1, id2);
                break;

            case 8:
                printf("ID de l'abonne : ");
                scanf("%d", &id1);
                printf("ID de l'utilisateur a suivre : ");
                scanf("%d", &id2);
                viderBuffer();
                suivreUtilisateur(reseau, id1, id2);
                break;

            case 9:
                printf("ID de l'abonne : ");
                scanf("%d", &id1);
                printf("ID de l'utilisateur a ne plus suivre : ");
                scanf("%d", &id2);
                viderBuffer();
                seDesabonner(reseau, id1, id2);
                break;

            case 10:
                printf("ID de l'utilisateur : ");
                scanf("%d", &id1);
                viderBuffer();
                afficherRelations(reseau, id1);
                break;

            case 11:
                printf("ID de l'utilisateur pour les suggestions : ");
                scanf("%d", &id1);
                viderBuffer();
                suggererAmis(reseau, id1);
                break;

            case 12:
                printf("ID de l'auteur du message : ");
                scanf("%d", &id1);
                viderBuffer();
                printf("Contenu du message (max 279 car.) : ");
                fgets(contenu, MAX_CONTENU, stdin);
                contenu[strcspn(contenu, "\n")] = '\0';
                publierMessage(reseau, id1, contenu);
                break;

            case 13:
                printf("ID de l'utilisateur : ");
                scanf("%d", &id1);
                viderBuffer();
                afficherPublicationsUtilisateur(reseau, id1);
                break;

            case 14:
                printf("ID de l'utilisateur dont vous voulez voir la Timeline : ");
                scanf("%d", &id1);
                viderBuffer();
                afficherTimeline(reseau, id1, 15);
                break;

            case 15:
                sauvegarderDonnees(reseau, FICHIER_USERS, FICHIER_REL);
                break;

            case 0:
                sauvegarderDonnees(reseau, FICHIER_USERS, FICHIER_REL);
                libererABR(reseau);
                printf("Memoire liberee. Au revoir !\n");
                break;

            default:
                printf("[Erreur] Choix invalide.\n");
        }
    }

    return 0;
}