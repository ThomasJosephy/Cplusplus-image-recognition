#include <iostream>
#include <string>
#include <unistd.h>
#include <cstdio>

using namespace std;

void creation_pipe(int debut, int mid, int fin, string banque_img){
	// pipes
	int pere_fils1[2];
	int pere_fils2[2]; 
	string img_fils1;
	string img_fils2;
	// int fils1_pere[2];
	// int fils2_pere[2];

	// pere_fils1[0] - read
	// pere_fils1[1] - write

	if (pipe(pere_fils1) == -1){
		cout<<"une erreur est survenue au moment de la création du pipe 1"<<endl;
		exit(1);
	}

	if (pipe(pere_fils2) == -1){
		cout<<"une erreur est survenue au moment de la création du pipe 2"<<endl;
		exit(2);
	}
	pid_t processus = fork();
	if (processus<0)
	{
		cout<<"pb avec le fork"<<processus<<endl;
		exit(12);
	} else if (processus>0){ // père
			if (write(pere_fils1[1], &banque_img[debut], sizeof(banque_img[debut])) == -1){
				cout<<"Erreur sur la transmission de données vers le premier fils";
				exit(5);
			}
			if (write(pere_fils2[1], &banque_img[mid], sizeof(banque_img[mid])) == -1){
				cout<<"Erreur sur la transmission de données vers le deuxième fils";
				exit(6);
			}
	} else {
		while(mid<fin){
			cout << "mid : " <<mid <<" fin : "<< fin << endl;
			cout<<"Valeur du pid :"<<processus<<endl;
			if (read(pere_fils1[0], &img_fils1, sizeof(img_fils1)) == -1){
				cout<<"Erreur lors de la lecture de données pour le fils 1";
				exit(7);
			} else {
				cout<<"Recu dans le fils 1: "<<img_fils1<<" "<<endl;
			}
			if (read(pere_fils2[0], &img_fils2, sizeof(img_fils2)) == -1){
				cout<<"Erreur lors de la lecture de données pour le fils 2";
				exit(8);
			} else {
				// surement devoir utiliser des pipes pour recevoir la valeur de return de img-dist
				cout<<"Recu dans le fils 2: "<<img_fils2<<" "<<endl;
			}
			// int result_fils1 = system("/img-dist/./img-dist");
			// cout<<result_fils1<<endl;
			debut++;
			mid++;
		}
		cout << mid << fin << endl;		
	}
	cout << "processus " << processus << endl;
}

int main(int argc, char *argv[]){
	// ./img-search automatic $image $database_path $list_files_done
	string mode=argv[1]; // automatic ou interactive
	string compare_img = argv[2];
	string banque_img[999];
	if (argv[3])
	{
		string banque_img_path = argv[3];
	}	
	int max_banque_img = 0;
	if (mode=="automatic"){
	// création de la banque d'image
	// banque d'image de 4 à argc-1
	int compteur_banque_img = 0;
	max_banque_img = argc-5;
	while (compteur_banque_img<max_banque_img){
		banque_img[compteur_banque_img] = argv[compteur_banque_img+4];
		compteur_banque_img++;
		}
	}
	else if (mode=="interactive"){
		string input;
		cout<<"end pour finir"<<endl;
		while (input != "end"){
			cin>>input;
			banque_img[max_banque_img] = input;
			max_banque_img++;
		}
	}

	// si tableau on veut utiliser max_banque_img pour tableau faut faire +1
	max_banque_img = max_banque_img - 1;

	// pour les pipes, divise la banque d'image en 2
	int debut_fils1_bnq_img = 0;
	int debut_fils2_bnq_img = 0;
	if ((max_banque_img)%2){ // vérifie s'il y a un nombre d'image pair
		debut_fils2_bnq_img = max_banque_img/2;
	}
	else{
		debut_fils2_bnq_img = (max_banque_img+1)/2;
	}

	creation_pipe(debut_fils1_bnq_img, debut_fils2_bnq_img, max_banque_img, *banque_img);

	return 0;
}
