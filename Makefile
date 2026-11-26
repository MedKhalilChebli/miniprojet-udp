CC = gcc
CLIENT = clientUDP
SERVEUR = serveurUDP

all: $(CLIENT) $(SERVEUR)

$(CLIENT): $(CLIENT).c
	$(CC) -Wall -o $(CLIENT) $(CLIENT).c

$(SERVEUR): $(SERVEUR).c
	$(CC) -Wall -o $(SERVEUR) $(SERVEUR).c

clean:
	rm -f $(CLIENT) $(SERVEUR)
