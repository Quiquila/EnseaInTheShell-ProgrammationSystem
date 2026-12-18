# Ensea In The Shell-TP ProgrammationSystem

## Introduction
Dans le cadre du TP de programmation système à l'ENSEA (Ensea in the Shell), l'objectif est de développer un micro-shell en langage C appelé enseash, capable de lancer des commandes et d'afficher des informations sur leur exécution. Ce projet suit plusieurs contraintes techniques : code et commentaires en anglais, utilisation de constantes nommées, interdiction de printf et de system(), et privilégier les fonctions strn... pour manipuler les chaînes de caractères.

## Réalisations
### Q.1 Affichage d’un message d’accueil, suivi d’un prompt simple.
![Sujet de la question 1](Rapport-TP/figure/q1sujet.png)


Nous implémentons une fonction ```void writeMessageTerminal(const char *message)``` qui prend une chaîne de caractères constante,
généralement définie par une macro et qui est ensuite affichée dans le shell graĉe à la fonction ```write``` de la librarie ```unistd.h```.
Les macros associées sont les suivantes. 
```C
#include <string.h>
#include <unistd.h>
// Shell messages and prompt components 
#define PROMPT "enseash % "
#define WELCOME_MSG "Bienvenue dans le Shell ENSEA\n"
#define EXIT_PROMPT "Pour quitter, tapez 'exit'\n"
```
Ainsi nous avons la fonction ```writeMessageTerminal()```C.
```C
/*Writes a message in the terminal
input : 
    const char*, the message
*/
void writeMessageTerminal(const char *message) {
    write(STDOUT_FILENO, message, strnlen(message, BUFFER_SIZE));
}
```
Concernant le prompt ```enseash%```, nous voulons éviter que le terminal affiche en boucle, une méthode est de lire l'entrée du terminal
à l'aide de la fonction ```ssize_t readCommand(char *buffer, size_t max_size) ``` prenant en argument un buffer et sa taille et renvoie le nombre d'octets lus. 
Le choix d'une taille 128 octets donne une capacité assez large pour une commande que nous allons exécuter
(à l'ordre de quelques groupes de mots) sans pour autant saturer l'espace de la pile de mémoire.

```C
int main(int argc, char *argv[]) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;


    // Display welcome message and exit prompt
    writeMessageTerminal(WELCOME_MSG);
    writeMessageTerminal(EXIT_PROMPT);
    

    while (1){
        //Display prompt
        writeMessageTerminal(PROMPT);
        
        //Has a steady terminal
        bytes_read = readCommand(buffer, BUFFER_SIZE);

        handleCommand(buffer);
        
    }

    exit(EXIT_SUCCESS);

}
```
Nous avons alors le message d'accueil.

![Résultat de la question 1](Rapport-TP/figure/q1resultat.png)

### Q.2 Exécution de la commande saisie et retour au prompt (REPL : read–eval–print loop) :
a) Lecture de la commande saisie  
b) Exécution d’une commande simple (sans argument)  
c) Retour au prompt enseash % et attente de la commande suivante  

![Sujet de la question 2](Rapport-TP/figure/q2sujet.png)

L'objectif de cette question est d'implémenter nos deux premières commandes:
- ```fortune``` renvoyant un message dans le terminal.
- ```<enter>``` renvoyant la date, l'heure ainsi que le fuseau horaire de la machine.

### Commande ```Fortune```
Pour afficher le message de la commande fortune, muni de la fonction ```strncmp()```, nous faisons une comparaison de chaînes de caractères en imposant une limite maximale de caractères comparés.
Si la valeur de retour est correcte, le message est affiché dans le terminal avec la fonction ```writeMessageTerminal()```.

### Commande ```<enter>```
De même, la commande ```<enter>``` est implémentée avec une comparaison de la chaine de caractères vide ```""``` de longueur 0.

_Notons que nous pouvons aussi utiliser ```strnlen()``` en comparant toute la taille de la commande <enter> étant nulle._

Pour afficher la date, l'heure ainsi que le fuseau horaire de la machine,
nous faisons appel à la fonction ```writeCurrentDateTime()``` implémentée de la manière suivante: 
- Nous faisons un test d'erreur que la fonction ```time()``` fonctionne correctement avec une une variable ```now```
donnant le nombre de secondes écoulées entre le 1er janvier 1970 à 00:00:00 UTC et maintenant.
- ```now``` est converti en heure locale où la valeur est donnée à ```local_tm``` de type ```struct tm``` qui découpe ce temps en champs séparés
(année, mois, jour du mois, jour de la semaine, heure, minute, seconde).
- Puis nous affichons cette valeur dans le terminal grâce à la fonction ```strftime()``` selon le format défini par la macro ```TIME_FORMAT```.

```C
#include <time.h>
// Time constant for 'enter' command
#define TIME_BUF_SIZE 128
#define TIME_FORMAT "%a %b %d %H:%M:%S %Z\n"


void writeCurrentDateTime() {
    time_t now = time(NULL);
    struct tm local_tm;
    char time_buf[TIME_BUF_SIZE];

    //test of time() function
    if (now == (time_t)-1) {
        return;
    }
    //Timestamp converses to tm struct
    if (localtime_r(&now, &local_tm) == NULL) {
        return;
    }

    //Converses to pratical reading stringcd
    if (strftime(time_buf, TIME_BUF_SIZE, TIME_FORMAT, &local_tm) > 0) {
        writeMessageTerminal(time_buf);
    }
}
```
En définitive, les 2 commandes sont regroupées dans la fonction ```int handleCommand(const char *command)``` qui renvoie un entier indiquant le statut du terminal.
- ```CONTINUE_SHELL``` : le terminal continue de tourner (qui est la valeur par défaut)
- ```STOP_SHELL``` : le terminal s'arrête (cf Q.3)
  
Nous procédons par une disjonction de cas de ces comparaisons de chaînes de caractères.

Dans le main, la fonction ```handleCommand()``` est appelée en prenant le buffer du ```main()``` comme argument.

```C
int handleCommand(const char *command) {
    //if enter input
    //if (strnlen(command, BUFFER_SIZE) == 0) {  works too
    if (strncmp(command,"", BUFFER_SIZE) == 0) {
        writeCurrentDateTime();
        return CONTINUE_SHELL;
    }

   // if 'fortune' input
    if (strncmp(command, FORTUNE_CMD, BUFFER_SIZE) == 0) {
        writeMessageTerminal(FORTUNE_MSG);
        return CONTINUE_SHELL;
    }

    return  CONTINUE_SHELL;
}
```
Les commandes s'éxécutent correctement.

![restultq2](Rapport-TP/figure/q2resultat.png)


### Q.3 Gestion de la sortie avec la commande "exit" ou un ```<ctrl>+d```
![Sujet de la question 3](Rapport-TP/figure/q3sujet.png)

Maintenant, nous voulons quitter le shell de deux manières _en supplément du raccourci ```<ctrl>+c``` qui renvoie un signal d'interruption au processus en cours d’exécution pour l’arrêter._

### Commande ```exit```
D'une part, nous ajoutons une condition dans la fonction ```handleCommand()```
en suivant le même procédé pour la commande ```fortune```.
Cette fois ci, la valeur de retour est ```STOP_SHELL``` quittant ainsi le shell.

Ensuite, nous ajoutons une condition dans le ```main()```. Si la fonction ```handleCommand()``` renvoie ```STOP_SHELL```, nous sortons du terminal.
![restult_exit](Rapport-TP/figure/q3resultatExit.png)


### ctrl+d
D'autre part, le raccourci ```<ctrl>+d``` est exécuté, cette commande envoie ```EndOfFile``` (EOF) donc il y n'y pas d'octets à lire depuis le terminal. 
```void readCommand(buffer, BUFFER_SIZE)``` renvoie alors ```NO_STRING_EOF``` qui est ```0```, nous quittons ainsi le shell.
```C
int main(int argc, char *argv[]) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;


    // Display welcome message and exit prompt
    writeMessageTerminal(WELCOME_MSG);
    writeMessageTerminal(EXIT_PROMPT);
    

    while (1){
        //Display prompt
        writeMessageTerminal(PROMPT);
        
        //Has a steady terminal
        bytes_read = readCommand(buffer, BUFFER_SIZE);
        
        //exit of the shell is 'exit' command 
        if (handleCommand(buffer) == STOP_SHELL) {
            break;
        }
        

        // Ctrl+D sends EOF
        if (bytes_read == NO_STRING_EOF) {
            writeMessageTerminal(BYE_MSG);
            break;
        }
        
    }
    exit(EXIT_SUCCESS);

}
```
![restult_ctrl+d](Rapport-TP/figure/q3resultatCtrlD.png)

### Q.4 Affichage de code de retour(ou du signal) de la commande précédente dans le prompt.
![Sujet de la question 4](Rapport-TP/figure/q4sujet.png)

L'objectif de cette question est d'afficher dans le prompt suivant la manière dont la commande précédente s'est terminée :
son code de retour ```([exit:X])``` en cas d'arrêt normal, ou le numéro du signal ```([sign:Y])``` si elle a été interrompue.

Pour exécuter une commande externe du système, nous implémentons la fonction
```void executeExternalCommand(const char *command, int *status)``` qui exécute la commande et renvoie son statut.
- le shell crée un processus fils avec ```fork()``` et renvoie le message d'erreur ```FORK_ERROR``` en cas d'échec.
- dans le processus fils, ```execlp()``` remplace le programme courant par la commande.
- le processus père suspend son exécution jusqu'à la fin du fils et il récupère l'état de terminaison par ```status```.

```C
void executeExternalCommand(const char *command, int *status) {
    pid_t pid = fork();

    if (pid == FORK_ERROR) {
        writeMessageTerminal(ERR_FORK_MSG);
    } else if (pid == CHILD_PID) {
        execlp(command, command, (char *)NULL);
        writeMessageTerminal(ERR_CMD_MSG);
        exit(EXIT_FAILURE);
    } // Value stored in main variable
        else {
        wait(status); 
    }
}
```

Ensuite nous analysons le statuts du signal ou du code grâce à la fonction ```void writeChildTermination(int status)``` qui analyse le statuts du processus fils à l'aide les macros POSIX de ```sys/wait.h``` tels que :
- `WIFEXITED(status)`:  vérifie si le fils s'est terminé normalement. Il donne le code de retour pour afficher ```[exit:X]```.
- `WIFSIGNALED(status)`: vérifie si le fils a été tué par un signal.
		Il donne le numéro du signal pour afficher ```[sign:Y]```.
```X et Y``` sont écris avec la fonction ```void writeUInt(int number)``` qui affiche des entiers dans le terminal.
```C
void writeChildTermination(int status) {
    //code return
    //Cjeck if child process correctly executes
    if (WIFEXITED(status)) {
        writeMessageTerminal(EXIT_MSG_START);
        writeUInt(WEXITSTATUS(status));
        writeMessageTerminal(STATUS_MSG_END);

        //Signal return
        // Check if child process was killed by a signal
    } else if (WIFSIGNALED(status)) {
        writeMessageTerminal(SIGN_MSG_START);
        writeUInt(WTERMSIG(status));
        writeMessageTerminal(STATUS_MSG_END);
    }
}

```

Enfin, dans le main, nous modifions le prompt.
Il est maintenant décomposé de deux macros :
- ```#define PROMPT_START "enseash "```
- ```#define PROMPT_END "% "```

En outre, nous initialisons trois variables permettent de mémoriser l'état de la commande précédente :  
- ```last_status``` : le statut renvoyé par ```wait()``` dans ```handleCommand()``` puis dans ```executeExternalCommand()```.  
- ```is_internal_cmd``` : indique si la commande précédente était une commande interne (```fortune``` ou ```<enter>```). Le prompt affiche par défaut ```[exit:0]```.  
- ```has_previous_cmd``` : initialisé à ```0``` avant la première saisie pour afficher un prompt simple (enseash % ), puis  il passe à ```1``` dès qu'une première commande a été exécuté.  
Dans la boucle ```while()```, nous adaptons notre affichage avec la mise à jour de la fonction ```handleCommand()```.

```C
int main(int argc, char *argv[]) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    //previous command info
    int last_status = 0;
    int has_previous_cmd = 0;
    int is_internal_cmd = 0;

    // Display welcome message and exit prompt
    writeMessageTerminal(WELCOME_MSG);
    writeMessageTerminal(EXIT_PROMPT);
    

    while (1){
        //Display prompt updated with status
        writePrompt(has_previous_cmd, is_internal_cmd, last_status);
        
        //Have a steady terminal
        bytes_read = readCommand(buffer, BUFFER_SIZE);
        
        // Ctrl+D sends EOF (0) or read fails (< 0)
        if (bytes_read == 0) {
            writeMessageTerminal(BYE_MSG);
            writeMessageTerminal(RETURN_CODE_SUCCESS_MSG);
            break;
        }

        //execute commands and saves the status for the next prompt
        if (handleCommand(buffer, &last_status, &is_internal_cmd) == STOP_SHELL) {
            break;
        }
        has_previous_cmd = 1;
        
    }
    exit (EXIT_SUCCESS);

}
```
![Résultat de la question 4](Rapport-TP/figure/q4resultat.png)

## Conclusion
À l'issue de ce travail, le micro-shell est fonctionnel jusqu'à la question 4. Les fonctionnalités suivantes ont été mises en place étape par étape :
- Affichage du message d'accueil et du prompt interactif (mainq1.c).
- Lecture et exécution de commandes simples avec retour au prompt, dont la gestion de la touche <entrée> (affichage de la date et de l'heure) et de fortune (mainq2.c).
- Sortie du shell avec la commande exit ou le raccourci <Ctrl>+d (mainq3.c).
- Exécution de commandes externes via fork(), execlp() et wait(), puis affichage du code de retour ([exit:...]) ou du signal de terminaison ([sign:...]) dans le prompt suivant (mainq4.c).
