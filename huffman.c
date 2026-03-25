#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// fonction qui construit l'arbre
// comment construire l'arbre :
// tableau de quatre variables (nbOccur, père, enfantG, enfantD)

typedef struct noeud{ int nbOcc, pere, eg, ed; } noeud;
noeud arbre[511]; // n feuilles => n-1 noeuds de structure
// indice du tableau = numéro de noeud
// pour les feuilles: de 0 à 255
// pour les noeuds de structures: à partir de 256 (ex: le noeud de début va être l'élément du tableau d'indice 256)
char* codes[256]; // représentation sous forme de chaine de charactère des codes binaires de chaque caractère

// un nom de fichier est passé en paramètre
// la fonction renvoie un tableau d'entiers
// contenant le nombre de chaque caractère différent
int* comptage(char* fichier){
    // ne pas créer le tableau en statique pour ne pas désallouer quand on sort de la fonction
    int* nbOcc = (int*)malloc(256*sizeof(int));

    //initialisation du tableau à 0
    for(int i = 0; i < 256; i++) nbOcc[i] = 0;

    //ouvrir le fichier

    // appels systèmes -> dépends du sytstème
    // fonction c -> s'addapte au système
    // il vaut mieux toujours utiliser les fonctions c ou c++

    FILE* fd = fopen(fichier, "r");
    int ascii; // si int ascii -> gâchi de mémoire
                // char = valeur sur un octet

    // lire chaque caractère
    // on peut utiliser fread ou fgetc
    // fgetc renvoie le code ascii du caractère
    if(fd) {
      while((ascii = fgetc(fd)) != EOF){ //eof indicateur de la fonction, pas dans le fichier lui-même, constante de stdio.h
        //mettre à jour nbOcc
        nbOcc[ascii]++;
				//printf("test 1: %i ", ascii);
      }
			//printf("test 2: %i ", nbOcc[ascii]);
    } else printf("Fichier inconnu");
		//printf("test 3: %i ", nbOcc[ascii]);
    return nbOcc;
}

int construitArbre(int* nbOccur){
    // initialiser les éléments de l'arbre
    // quelle est la valeur d'initialisation que je vais donner à pere, enfantG et enfantD?
    // -1 pour être sûr que cela ne corresponde pas à un élément du tableau
    for(int i = 0; i < 511; i++){
        arbre[i].pere = -1;
        arbre[i].eg = -1;
        arbre[i].ed = -1;
        if(i < 256) arbre[i].nbOcc = nbOccur[i];
    }
    int dernierNoeud = 255;
    //sur le fichier d'exemple, la dernière valeur de dernier noeud sera 259
/*
                   259(20)
                   /     \
                  /       \
                 /         \
                /           \
               /          258(11)
              /           /     \
             /           /       \
            /           /         \
          257(9)      256(5)       \
          /   \      /     \        \
       98(5) 99(4) 100(3) 101(2)    97(6)
*/
    // apparirer itérativement deux noeuds qui
    // ont nbOCC > 0
    // n'ont pas de père
    // ont les nbOcc minimaux
    int numDernierNoeudCree = 255;
    int imin1; // va stocker l'indice du premier noeud min
    int imin2; // va stocker l'indice du second noeud min
    int nbOccmin1; // va stocker le nombre d'occurences du premier noeud min
    int nbOccmin2; // va stocker le nombre d'occurences du second noeud min
    do{
        imin1 = imin2 = -1;
        nbOccmin1 = nbOccmin2 = 9999999; //il faudrait valuer ces variables avec le plus grand nombre d'occurences trouvé

        //parcours de tous les noeuds feuilles et des noeuds de structure déjà créés
        for(int i = 0; i <= numDernierNoeudCree; i++){
            if(arbre[i].nbOcc > 0 && arbre[i].pere == -1 && arbre[i].nbOcc < nbOccmin1){
                imin1 = i;
                nbOccmin1 = arbre[i].nbOcc;
            }
        }

        //idem pour le second noeud à apparier
        for(int i = 0; i <= numDernierNoeudCree; i++){
            if(i != imin1 && arbre[i].nbOcc > 0 && arbre[i].pere == -1 && arbre[i].nbOcc < nbOccmin2){
                imin2 = i;
                nbOccmin2 = arbre[i].nbOcc;
            }
        }

        if(imin1 != -1 && imin2 != -1){
            numDernierNoeudCree++;
            arbre[numDernierNoeudCree].eg = imin1;
            arbre[numDernierNoeudCree].ed = imin2;
            arbre[numDernierNoeudCree].nbOcc = arbre[imin1].nbOcc + arbre[imin2].nbOcc;
            arbre[imin1].pere = numDernierNoeudCree;
            arbre[imin2].pere = numDernierNoeudCree;
        }


    } while(imin1 != -1 && imin2 != -1); //tant qu'il y a deux noeuds à apparier, on recommence!

    return numDernierNoeudCree;
}

//fonction récursive qui parcourt l'arbre en profondeur d'abord
int parcoursArbre(int noeud, char* codage){
  printf("Noeuds %i %s\n", noeud, codage);
  char ncodage[strlen(codage)+2];
  strcpy(ncodage, codage);
	/*if(arbre[noeud].eg != -1 && arbre[noeud].pere != -1){ tentative arbre d'une feuille
		ncodage[strlen(codage)] = '0';
    ncodage[strlen(codage)+1] = '\0';
	}*/
  if(arbre[noeud].eg != -1){
        ncodage[strlen(codage)] = '0';
        ncodage[strlen(codage)+1] = '\0';
        parcoursArbre(arbre[noeud].eg, ncodage); //rappel sur l'enfant gauche
        ncodage[strlen(codage)] = '1';
        parcoursArbre(arbre[noeud].ed, ncodage); //rappel sur l'enfant droite
  }
  else{ //je suis sur une feuille
    codes[noeud] = (char*)malloc(strlen(ncodage));
    strcpy(codes[noeud], ncodage);
  }
}

int compression(char* fichier/*, char* dico*/){
  char fichierCompresse[strlen(fichier)+4]; // nom du fichier + extension en .huf
	strcpy(fichierCompresse, fichier); // copie du nom du fichier
  strcat(fichierCompresse, ".huf"); // ajout de l'extension en .huf
  FILE* fichierEntree = fopen(fichier, "r"); // ouverture en lecture seule
  FILE* fichierSortie = fopen(fichierCompresse, "w"); // ouverture en écriture seule
  int c; // utilisé pour accéder au contenu de code[]
  unsigned char octet = 0;
  int nbBits = 1; // compteur de nombre de bits, utile pour savoir quand écrire dans le fichier compressé
	int nbOctets = 0;
	int nbBitsInsignifiants = 0;
  if(fichierEntree){
		//écriture du dictionnaire
		//fwrite(dico,sizeof(dico),strlen(dico),fichierSortie);
    while((c=fgetc(fichierEntree)) != EOF){
			printf("%i %s\n", c, codes[c]);
      int i = 0;
      while(codes[c][i]){
      	int bit = codes[c][i] - '0';
        printf("%i (%i)\n", bit, nbBits);
        octet = octet | bit;
        //printf("après ou => %u\n", octet);	
				if(nbBits == 8){
					fwrite(&octet, sizeof(octet), 1, fichierSortie);
					nbBits = 0;
					octet = 0;
					nbOctets++;
				}
				else{
					octet = octet << 1;
					//printf("else => %u\n", octet);	
				}
        nbBits++;
        i++;
      }
    }
		if(nbBits != 1){
			printf("nombre de caracteres insignifiant: %i\n",  8-(nbBits-1));
			nbBitsInsignifiants = 8-(nbBits-1);
			for(int i = nbBits; i<8; i++){
				octet = octet << 1;
			}
			fwrite(&octet, sizeof(octet), 1, fichierSortie);
			nbOctets++;
		}
		
  }
	//printf("nombre d'octets: %i\n",  nbOctets);
	fclose(fichierEntree);
	fclose(fichierSortie);

	//comparaison de la taille des fichiers
	FILE* fichierE = fopen(fichier, "r");
	fseek(fichierE, 0, SEEK_END);
	unsigned long taille1 = (unsigned long)ftell(fichierE);
	unsigned long taille2 = (unsigned long)nbOctets;
	fclose(fichierE);
	printf("taille origine: %lu \n",  taille1);
	printf("taille compressé: %lu \n",  taille2);
	double gain = 0;
	if(taille1 > 0){
		gain = 100-(((double)taille2/(double)taille1)*100);
	}
	printf("gain: %f %% \n",  gain);
	return nbBitsInsignifiants;
}

void decompression(char* fichier, int nbBitsInsignifiants){
	char fichierCompresse[strlen(fichier)+4]; // nom du fichier + extension en .huf
	strcpy(fichierCompresse, fichier); // copie du nom du fichier
  strcat(fichierCompresse, ".huf"); // ajout de l'extension en .huf
	char fichierDecompresse[strlen(fichier)+3]; // nom du fichier + bis
	strcpy(fichierDecompresse, fichier); // copie du nom du fichier
  strcat(fichierDecompresse, "bis"); // ajout du bis
  FILE* fichierEntree = fopen(fichierCompresse, "rb"); // ouverture en lecture seule, rb au lieu de r car on ouvre un fichier binaire
  FILE* fichierSortie = fopen(fichierDecompresse, "w"); // ouverture en écriture seule
	int c; // utilisé pour accéder au contenu de code[]
  char ch = 0;
	printf("\ndécompression: \n");
  if(fichierEntree){
    while((c=fgetc(fichierEntree)) != EOF){
			/*
			on prends chaque octet obtenu, on le retransforme sous une forme binaire (sous forme de chaine de charactère) et on place le résultat dans ch
			*/
			printf("%i\n",c);

		}
		/* on parcours l'arbre pour décoder ch en passant de charactère en charactère
		si on arrive sur une feuille on écrit le charactère correspondant sur le fichier bis
		on continue jusqu'à sizeof(ch)-nbBitsInsignifiants)*/

	}
	fclose(fichierEntree);
	fclose(fichierSortie);
}

int main(int argc, char** argv){
  //comptage des occurences
  int* nbOccurrences = comptage(argv[1]);
  for (int i = 0; i < 256; i++){
    if(nbOccurrences[i] > 0) printf("%i %c : %i\n", i, i, nbOccurrences[i]);
  }
  //construction de l'arbre
  int numDernierNoeud = construitArbre(nbOccurrences);
  for(int i = 0; i < 511; i++){
    if(arbre[i].nbOcc > 0){
      printf("%i : pere=%i eg=%i ed=%i nbOcc=%i\n", i, arbre[i].pere, arbre[i].eg, arbre[i].ed, arbre[i].nbOcc);
    }
  }

  //parcours de l'arbre
  for(int i = 0; i < 256; i++) *(codes+i) = NULL; // mettre les pointeurs à NULL
  parcoursArbre(numDernierNoeud, "");
	//char* dico = (char*)malloc(512*sizeof(char));
	
	//création du dictionnaire et affichage du codage de chaque caractère dans le terminal
  for(int i = 0; i < 256; i++){
		if(*(codes+i) != NULL){ 
			printf("Codage de %i : %s\n", i, codes[i]);
			/*char temp[256];
			snprintf(temp, sizeof(temp),"-%c-%s", i, codes[i]);
			strcat(dico, temp);*/
		}
	}
	/*char temp1[] = "^^fin dico\n\n\0";
	strcat(dico, temp1);
	printf("dictionnaire: %s\n", dico);*/

	//compression du fichier source
	int nbBitsInsignifiants = compression(argv[1]);


	//décompression du fichier compressé
	decompression(argv[1], nbBitsInsignifiants);

}

//arbre huffman -> faire des noeuds entre les pairs qui ont le nombre d'occurences le + faible

/* schéma arbre
						bcdea(20)
						/     \
						/       \ 1
			0   /         \
					/           \
				/        dea(11)
				/           /   \
			/           / 0   \
			/           /       \ 1
		bc(9)      de(5)       \
	0/   \ 1 0 /   \ 1       \
	b(5) c(4) d(3) e(2)      a(6)

	b : 00
	c : 01
	d : 100
	e : 101
	a : 11

*/

/* résultat schématique de parcoursArbre()
	259
			-> 257 0
					-> 99 00
					-> 98 01
			-> 258 1
					-> 256 10
							-> 101 100
							-> 100 101
					-> 97 11

	99 c : 00
	98 b : 01
	101 e : 100
	100 d : 101
	97 a : 11

*/

/* compression
	première solution: utiliser deux opérateur binaires:
	ou binaire | (pas ||) pour intégrer un nouveau bit dans la cible (fichier compressé)
	décalage vers la gauche << : pour libérer la place pour le prochain bit

	ou binaire
	0 0 1 1 | 0 1 0 1 = 0 1 1 1

	créer l'index
	a "11"
		'1' code ASCII du '1' = 48 - '0' => 00000001
	cible       00000000 char 0
	o.b.|       00000001 char 1
	cible       00000001
	o.b.<<      00000010
		'1' code ASCII du '1' = 48 - '0' => 00000001
	cible       00000000 char 0
	o.b.|       00000001 char 1
	a "11"      00000011

	a "11"      00001111
	a "11"      00111111
	a "11"      11111111 => stockage dans le fichier compressé
							00000000
	a "11"      00000011
	a "11"      00001111
	b "01"      00111101
	b "01"      11110101 => stockage dans le fichier compressé
            00000000

*/
