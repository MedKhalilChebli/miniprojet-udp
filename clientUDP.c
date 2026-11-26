/* clientUDP.c : envoie un nombre n au serveur, affiche les n nombres recus */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define NMAX 100

int main(int argc, char *argv[])
{
    int sock, n, i, nb;
    int tab[NMAX];
    ssize_t r;
    struct sockaddr_in adr_serv;
    struct hostent *h;

    if (argc != 3) {
        printf("Usage : %s nom_hote port\n", argv[0]);
        exit(1);
    }

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    h = gethostbyname(argv[1]);
    if (h == NULL) {
        printf("hote inconnu : %s\n", argv[1]);
        exit(1);
    }
    memset(&adr_serv, 0, sizeof(adr_serv));
    adr_serv.sin_family = AF_INET;
    memcpy(&adr_serv.sin_addr, h->h_addr, h->h_length);
    adr_serv.sin_port = htons(atoi(argv[2]));

    srand(time(NULL));
    n = rand() % NMAX + 1;
    printf("j'envoie n = %d\n", n);

    if (sendto(sock, &n, sizeof(n), 0,
               (struct sockaddr *)&adr_serv, sizeof(adr_serv)) == -1) {
        perror("sendto");
        exit(1);
    }

    r = recvfrom(sock, tab, sizeof(tab), 0, NULL, NULL);
    if (r == -1) {
        perror("recvfrom");
        exit(1);
    }

    /* verification : taille multiple de sizeof(int) et egale a n entiers */
    if (r % sizeof(int) != 0 || (int)(r / sizeof(int)) != n) {
        printf("reponse invalide (%d octets recus)\n", (int)r);
        exit(1);
    }
    nb = r / sizeof(int);

    printf("%d nombres recus :\n", nb);
    for (i = 0; i < nb; i++)
        printf("%d ", tab[i]);
    printf("\n");

    close(sock);
    return 0;
}
