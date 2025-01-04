/*
 * Code du client UDP
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#include <string.h>

#define SIZE 100
#define PORT 9600

int main(int argc, char *argv[]){
   /* VARIABLE DU CLIENT */
    int sockfd;                                 // sockfd le descripteur de socket
    struct sockaddr_in server_sin = { 0 };      // structure d'adresse du serveur
    struct hostent *host;                       // Pointeur vers la structure descriptive de machine (hostent)   
    char msg[SIZE];                             // Zone de memoire destinée à acceuillir la chaine entrée au clavier
    int taille_max_msg = 20;                    // Taille de la chaine à envoyer

   /* CODE DU CLIENT */

   /* Teste si il y a assez d'argument (nom du fichier executable et nom de la machine où se trouve le serveur) */
   if(argc < 2){                                                                             // Si y a pas assez d'argument
      fprintf(stderr, "Mauvais nombre d'argument\nCommande : %s <hostname>\n", argv[0]);     // Message d'erreur avec la commande attendu
      exit(0);                                                                               // Quitte le programme
   }

   /* Ouvre et teste le socket */
   sockfd = socket(PF_INET, SOCK_STREAM, 0); // Ouverture du socket du client
   if(sockfd == -1){                         // Teste le socket
      perror("socket()");                    // Affiche l'erreur du socket
      exit(0);                               // Quitte le programme
   }

   /* Récupération et teste des informations sur l'adresse IP associé au nom de machine donné */
   host = gethostbyname(argv[1]);                           // Récupération des informations sur l'adresse IP associé au nom de machine donné
   if (host == NULL){                                       // Teste que les informations sont pas NULL
      fprintf (stderr, "Unknown host %s.\n", argv[1]);      // Affiche un message d'erreur
      close(sockfd);                                        // Ferme le socket
      exit(0);                                              // Quitte le programme
   }


   /* Rempli la structure d'adresse du serveur */
   server_sin.sin_family = AF_INET;                                              // La famille d'adresse
   server_sin.sin_port = htons(PORT);                                            // Le port
   memcpy(&server_sin.sin_addr.s_addr, host->h_addr_list[0], host->h_length);    // L'adresse IP 

   if(connect(sockfd, (struct sockaddr *)&server_sin, sizeof server_sin) == -1){  // Envoie du message
      perror("write()");                                                          // Affiche l'erreur du sendto
      close(sockfd);                                                              // Ferme le socket
      exit(0);                                                                    // Quitte le programme
   }

   /* Demande et lis le message a envoyé */
   printf("Entrez un message de moins de 20 caracteres : ");
   fgets(msg, SIZE, stdin);                               


   /* Envoie et teste de l'envoi du message */
   if(write(sockfd, msg, taille_max_msg) == -1){  // Envoie du message
      perror("write()");                          // Affiche l'erreur du write
      close(sockfd);                              // Ferme le socket
      exit(0);                                    // Quitte le programme
   }
   printf("Message envoyé : %s", msg);            // Confirme l'envoie et affiche le message

   int n = read(sockfd, msg, taille_max_msg);   // Reception de la confirmation de la part du serveur
   if(n == -1){                                   // Teste la reception du message
      perror("write()");                          // Affiche l'erreur du read
      close(sockfd);                              // Ferme le socket
      exit(0);                                    // Quitte le programme
   }
   msg[n] = '\0';                                 // Ajout d'un caractere de fin de chaine à la fin du message
   printf("%s\n", msg);                           // Affiche le message du client

   close(sockfd);                                 // Ferme le socket
   
   return 0;
}