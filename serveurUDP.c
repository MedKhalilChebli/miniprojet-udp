/* serveurUDP.c : recoit un nombre n, renvoie n nombres tires au sort */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define NMAX 100

int main(int argc, char *argv[])
{
    int sock, n, i;
    int tab[NMAX];
    struct sockaddr_in adr_serv, adr_client;
    socklen_t lg;

    if (argc != 2) {
        printf("Usage : %s port\n", argv[0]);
        exit(1);
    }

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    memset(&adr_serv, 0, sizeof(adr_serv));
    adr_serv.sin_family = AF_INET;
    adr_serv.sin_addr.s_addr = INADDR_ANY;
    adr_serv.sin_port = htons(atoi(argv[1]));

    if (bind(sock, (struct sockaddr *)&adr_serv, sizeof(adr_serv)) == -1) {
        perror("bind");
        exit(1);
    }

    srand(time(NULL));

    while (1) {
        memset(&adr_client, 0, sizeof(adr_client));
        lg = sizeof(adr_client);

        if (recvfrom(sock, &n, sizeof(n), 0,
                     (struct sockaddr *)&adr_client, &lg) != sizeof(n)) {
            perror("recvfrom");
            continue;
        }
        printf("n recu = %d\n", n);

        /* verification de n avant de l'utiliser */
        if (n < 1 || n > NMAX) {
            printf("n invalide, requete ignoree\n");
            continue;
        }

        for (i = 0; i < n; i++)
            tab[i] = rand();

        if (sendto(sock, tab, n * sizeof(int), 0,
                   (struct sockaddr *)&adr_client, lg) == -1)
            perror("sendto");
    }

    close(sock);
    return 0;
}
