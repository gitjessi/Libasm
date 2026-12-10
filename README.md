# Libasm

Qu'est-ce que l'assembleur ?
L'assembleur est un langage de programmation de bas niveau qui permet de communiquer directement avec le processeur.
Il fonctionne avec des instructions simples qui indiquent au processeur quoi faire : déplacer une donnée, effectuer un calcul, comparer deux valeurs ou accéder à la mémoire.
Contrairement à des langages comme le C ou le Python, l'assembleur permet de contrôler plus précisément le fonctionnement du programme et la manière dont les données sont manipulées.
Dans ce projet, nous utilisons l'assembleur NASM sur une architecture x86-64 sous Linux.

Une phrase pour retenir : le C permet de dire à l'ordinateur ce que l'on veut faire, tandis que l'assembleur permet de décrire plus précisément les opérations que le processeur doit effectuer.

NASM (Netwide Assembler) est un assembleur qui permet de transformer du code écrit en langage assembleur en fichiers objets contenant des instructions machine.

NASM ne crée pas directement ton programme final. Il produit un fichier objet (.o), que le compilateur/éditeur de liens GCC pourra ensuite assembler avec les autres fichiers pour créer ton exécutable.