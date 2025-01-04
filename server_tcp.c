/*
 * Code du serveur TCP
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#include <string.h>

/* Port local du serveur */
#define PORT 9600

int main(int argc, char *argv[]){
    /* VARIABLE DU SERVEUR */
    int sockfd;                                 // sockfd le descripteur de socket
    struct sockaddr_in server_sin = { 0 };      // structure d'adresse locale du serveur
    struct sockaddr_in client_sin = { 0 };      // structure d'adresse du client
    socklen_t taille_sin_client;                // taille de l'adresse du client

    int taille_max_msg = 20;                    // Taille maximun du message en octet
    char msg[100];                              // pointeur vers les données reçu

    /* CODE DU SERVEUR */

    /* Ouvre et teste le socket */
    sockfd = socket(PF_INET, SOCK_STREAM, 0); // Ouverture du socket du serveur
    if(sockfd == -1){                         // Teste le socket
                perror("socket()");           // Affiche l'erreur du socket
                exit(0);                      // Quitte le programme
    }


    /* Rempli la structure du serveur */
    server_sin.sin_family = AF_INET;                    // La famille d'adresse
    server_sin.sin_port = htons(PORT);                  // Le port
    server_sin.sin_addr.s_addr = htonl(INADDR_ANY);     // L'adresse IP


    /* Spécifie et teste le bind */
    if(bind(sockfd, (struct sockaddr *)&server_sin, sizeof server_sin) == -1){ // Spécifie l'adresse local du socket du serveur
        perror("bind()");                                                      // Affiche l'erreur du bind
        close(sockfd);                                                         // Ferme le socket
        exit(0);                                                               // Quitte le programme
    }

    /* Mise en attente de connexion et teste */
    if(listen(sockfd, 5) == -1){                                               // Mise en attente d'une connexion                          
        perror("listen()");                                                    // Affiche l'erreur du listen
        close(sockfd);                                                         // Ferme le socket
        exit(0);                                                               // Quitte le programme
    }


    /* Boucle générale du serveur (infinie) */
    while(1){

        /* Accepte la connexion et recoit le message du client */
        int new_sock = accept(sockfd, (struct sockaddr *)&client_sin, &taille_sin_client); // Accepte une connexion entrante et renvoi un sous socket
        if(new_sock == -1){                                                                // Teste l'acceptation de la connexion
                perror("accept()");                                                        // Affiche l'erreur du accept
                close(sockfd);                                                             // Ferme le socket
                exit(0);                                                                   // Quitte le programme
        }
        int n = read(new_sock, msg, taille_max_msg);                // Reçoit le message du client
        if(n == -1){                                                // Teste la reception du message
            perror("write()");                                      // Affiche l'erreur du read
            close(new_sock);                                        // Ferme le sous socket
            close(sockfd);                                          // Ferme le socket
            exit(0);                                                // Quitte le programme
        }
        msg[n] = '\0';                                              // Ajout d'un caractere de fin de chaine à la fin du message
        printf("Message reçu: %s\n", msg);                          // Affiche le message du client

        /* Envoie une confirmation de réception et teste l'envoie */
        if(write(new_sock, "Message reçu", taille_max_msg) == -1){  // Envoie le message de bonne reception
            perror("write()");                                      // Affiche l'erreur du write
            close(new_sock);                                        // Ferme le sous socket
            close(sockfd);                                          // Ferme le socket
            exit(0);                                                // Quitte le programme
        }
        close(new_sock);                                            // Ferme le sous socket
    }
    

    close(sockfd);      // Ferme le socket

    return 0;
}