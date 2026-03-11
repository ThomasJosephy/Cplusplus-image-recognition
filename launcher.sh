#!/usr/bin/env bash

mode=$1
image=$2
database_path=$3


# ./img-search auto img_1 banque_d_images

if [[ -z $1 ]]; then
	echo "Il Manque les paramètres, pour plus d'informations tapez bash launcher.sh help"
	exit 5
fi

# vérifie qu'il y a une image si la commande help n'est pas utilisée
if [[ ! $image ]] && [[ ! $mode == "help" ]]; then
	echo "Il manque une image - Erreur 2"
	echo "Pour plus d'information tapez bash launcher.sh help"
	exit 2
fi

# vérifie si l'image à comparer existe
	if [[ ! -e "$image" ]]; then
		echo "L'image à comparer n'existe pas - Erreur 7 "
		echo "Pour plus d'information tapez bash launcher.sh help"
		exit 7
	fi

if [[ $mode == "-i" ]] || [[ $mode == "--interactive" ]]; then 
	# utilise list file pour passer les valeurs dans le programme c++
	list_files_done=$(bash list-file.sh $database_path)
	g++ img-search.cpp -o img-search -Wall -Wextra
	./img-search interactive $image $database_path $list_files_done
	export PATH=$PATH:/img-dist
	make

elif [[ $mode == "-a" ]] || [[ $mode == "--automatic" ]]; then 

	# vérifie s'il y a un datapath
	if [[ -z "$database_path" ]]; then
		echo "Manque la base de données - Erreur 6"
		echo "Pour plus d'information tapez bash launcher.sh help"
		exit 6
	fi

	# vérifie si le datapath existe
	if [[ ! -e "$database_path" ]]; then
		echo "Le datapath n'existe pas - Erreur 4"
		echo "Pour plus d'information tapez bash launcher.sh help"
		exit 4
	fi

	# utilise list file pour passer les valeurs dans le programme c++
	list_files_done=$(bash list-file.sh $database_path)
	g++ img-search.cpp -o img-search -Wall -Wextra
	export PATH=$PATH:/img-dist
	make
	./img-search automatic $image $database_path $list_files_done

elif [[ $mode == "help" ]]; then
	echo "Si la valeur de retour vaut :"
	echo "1 -> Mauvais mode / pas de mode, modes autorisés : -a -i --automatic --interactive"
	echo "2 -> Il manque l'image a comparé"
	echo "3 -> Le chemin d'accès n'existe pas"
	echo "4 -> le datapath n'existe pas"
	echo "5 -> Aucun paramètre"
	echo "6 -> manque une base de données"
	echo "7 -> L'image à comparer n'existe pas"
else # pas de mode 
	echo "Mauvais mode - Erreur 3"
	echo "Pour plus d'information tapez bash launcher.sh help"
	exit 1
fi
