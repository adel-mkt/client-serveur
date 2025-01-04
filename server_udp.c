/*
 * Code du serveur UDP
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
    sockfd = socket(PF_INET, SOCK_DGRAM, 0);  // Ouverture du socket du serveur
    if(sockfd == -1){                         // Teste le socket
        perror("socket()");                   // Affiche l'erreur du socket
        exit(0);                              // Quitte le programme
    }


    /* Rempli la structure du serveur */
    server_sin.sin_family = AF_INET;                    // La famille d'adresse
    server_sin.sin_port = htons(PORT);                  // Le port
    server_sin.sin_addr.s_addr = htonl(INADDR_ANY);     // L'adresse IP


    /* Spécifie et teste le bind */
    if(bind(sockfd, (struct sockaddr *)&server_sin, sizeof server_sin) == -1){ // Spécifie l'adresse local du socket du serveur
            perror("bind()");                                                  // Affiche l'erreur du bind
            close(sockfd);                                                     // Ferme le socket
            exit(0);                                                           // Quitte le programme
    }

    /* Boucle générale du serveur (infinie) */
    while(1){
        int n = recvfrom(sockfd, msg, taille_max_msg, 0, (struct sockaddr *)&client_sin, &taille_sin_client);   // Reçoit le message du client
        msg[n] = '\0';                                                                                          // Ajout d'un caractere de fin de chaine à la fin du message
        printf("Message reçu: %s\n", msg);                                                                      // Affiche le message du client
    }

    close(sockfd);      // Ferme le socket

    return 0;
}