# Projet Réseau - Client/Serveur en C (TCP et UDP)

## Description

Ce projet met en œuvre une architecture client/serveur en utilisant les protocoles TCP et UDP. Le projet est réalisé en langage C, dans le cadre de l'UE Réseau (L2 Informatique) à l'Université Paris-Saclay. L'objectif principal est de créer des connexions réseau simples entre un client et un serveur en utilisant ces deux protocoles.

Le projet a été développé par Abdelrahmen Bentahar et Adel Mokhatri.

## Structure du projet

Le projet est composé des fichiers suivants :

- **server_udp.c** : Implémentation du serveur UDP.
- **client_udp.c** : Implémentation du client UDP.

- **server_tcp.c** : Implémentation du serveur TCP.
- **client_tcp.c** : Implémentation du client TCP.

- **README.md** : Ce fichier.

## Compilation

Pour compiler le projet, utilisez `gcc` pour chaque fichier source en ligne de commande :

### Exemple de commande pour compiler les fichiers :

```bash
gcc -o server_udp server_udp.c
gcc -o client_udp client_udp.c
gcc -o server_tcp server_tcp.c
gcc -o client_tcp client_tcp.c
```

## Execution

### Exemple de commande pour executer les fichiers :

```bash
./server_udp
./client_udp localhost
./server_tcp
./client_tcp localhsot
```
