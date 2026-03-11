#!/usr/bin/env bash

if [ -z "$1" ]; then # vérifie s'il y a un paramètre, censé être le chemin d'accès
  	echo "Missing directory name."
  	exit 1
else
	chemin="$1"

	if [[ -d $chemin ]]; then # vérifie si le chemin d'accès est un dossier
		# cd $chemin
		# ls
		for entry in "$chemin"/*
		do 
			echo "$entry"
		done
	else
		echo "The specified path is not a directory"
		exit 2
	fi

fi
