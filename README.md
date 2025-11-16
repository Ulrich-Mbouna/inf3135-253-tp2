# `tempo`: manipulation de séries temporelles

L'application `tempo` sert à manipuler des [séries
temporelles](https://fr.wikipedia.org/wiki/S%C3%A9rie_temporelle) (aussi
appelées *séries chronologiques*), c'est-à-dire « une suite de valeurs
numériques représentant l'évolution d'une quantité spécifique dans le temps ».

## Dépendances

Afin de construire l'application, il faut avoir installé les éléments suivants:

* [GCC](https://gcc.gnu.org/): le compilateur C de GNU. Celui-ci peut être
  installé à l'aide d'un gestionnaire de paquets
* [Make](https://www.gnu.org/software/make/): un outil en ligne de commande
  facilitant la mise en place de tâches automatiques. Cet outil peut aussi être
  installé à l'aide d'un gestionnaire de paquets.

L'application dépend aussi des éléments suivants, qui sont livrés dans le dépôt
afin de faciliter l'installation:

* [Bats](https://github.com/bats-core/bats-core): une suite d'application
  facilitant la mise en place de tests unitaires shell. Il n'est pas nécessaire
  d'installer Bats, qui est livré avec ce dépôt dans le répertoire `bats`

## Installation

### Construction (*build*)

Une fois les dépendances installées, on peut compiler l'application `tempo`
à l'aide de la commande `make`:

```sh
$ make
# Ou de façon équivalente
$ make build
```

Cette commande produit entre autres l'exécutable principal `tempo` dans le
répertoire `bin`.

Il est possible en tout temps de nettoyer les fichiers générés, incluant
l'exécutable, à l'aide de la commande suivante:

```sh
$ make clean
```

### Tests

On peut aussi lancer la suite de tests Bats à l'aide de `make`:

```sh
$ make test
```

Un rapport Bats est alors affiché sur la sortie standard. Le rapport est le suivant:

```
$ make -B test 
make build -C src
make[1] : on entre dans le répertoire « /home/mbou23309701/Documents/INF3135/TPs/TP2/inf3135-253-tp2/src »
gcc -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wformat=2 -Wcast-qual -Wpointer-arith -Wstrict-prototypes -Wlogical-op -Wduplicated-cond -Wduplicated-branches -Wnull-dereference -Wjump-misses-init -fanalyzer -c -o tempo.o tempo.c
gcc -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wformat=2 -Wcast-qual -Wpointer-arith -Wstrict-prototypes -Wlogical-op -Wduplicated-cond -Wduplicated-branches -Wnull-dereference -Wjump-misses-init -fanalyzer -c -o datetime.o datetime.c
gcc -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wformat=2 -Wcast-qual -Wpointer-arith -Wstrict-prototypes -Wlogical-op -Wduplicated-cond -Wduplicated-branches -Wnull-dereference -Wjump-misses-init -fanalyzer -c -o timeseries.o timeseries.c
gcc -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wformat=2 -Wcast-qual -Wpointer-arith -Wstrict-prototypes -Wlogical-op -Wduplicated-cond -Wduplicated-branches -Wnull-dereference -Wjump-misses-init -fanalyzer -c -o utils.o utils.c
gcc -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wformat=2 -Wcast-qual -Wpointer-arith -Wstrict-prototypes -Wlogical-op -Wduplicated-cond -Wduplicated-branches -Wnull-dereference -Wjump-misses-init -fanalyzer -o tempo tempo.o datetime.o timeseries.o utils.o
make[1] : on quitte le répertoire « /home/mbou23309701/Documents/INF3135/TPs/TP2/inf3135-253-tp2/src »
mkdir -p bin
cp src/tempo bin/tempo
make test -C bats
make[1] : on entre dans le répertoire « /home/mbou23309701/Documents/INF3135/TPs/TP2/inf3135-253-tp2/bats »
bats-core/bin/bats test_tempo.bats
test_tempo.bats
 ✓ tempo help shows the help
 ✓ tempo help describes a valid timeseries text stream
 ✓ tempo help mentions the describe subcommand
 ✓ tempo help mentions the help subcommand
 ✓ tempo help mentions the show subcommand
 ✓ tempo without subcommand returns an error
 ✓ tempo with unrecognized subcommand returns an error

7 tests, 0 failures

bats-core/bin/bats test_input.bats
test_input.bats
 ✓ tempo show with datetime missing the character T returns an error
 ✓ tempo show with wrong character in date returns an error
 ✓ tempo show with wrong character in time returns an error
 ✓ tempo show with wrong day returns an error
 ✓ tempo show with another wrong day returns an error
 ✓ tempo show with wrong month returns an error
 ✓ tempo show with wrong year returns an error
 ✓ tempo show with empty observation line returns an error
 ✓ tempo show with wrong character in observation returns an error
 ✓ tempo show with wrong offset format returns an error
 ✓ tempo show with wrong value format returns an error
 ✓ tempo show with negative offset format returns an error

12 tests, 0 failures

bats-core/bin/bats test_describe.bats
test_describe.bats
 ✓ tempo describe with empty timeseries displays the domain
 ✓ tempo describe with timeseries of size 1 displays the domain
 ✓ tempo describe with chronological timeseries of size 2 displays the domain
 ✓ tempo describe with antichronological timeseries of size 2 displays the domain
 ✓ tempo describe with timeseries with repeated offsets displays the domain
 ✓ tempo describe with empty timeseries displays the codomain
 ✓ tempo describe with timeseries of size 1 displays the codomain
 ✓ tempo describe with chronological timeseries of size 2 displays the codomain
 ✓ tempo describe with antichronological timeseries of size 2 displays the codomain
 ✓ tempo describe with timeseries with repeated offsets displays the codomain
 ✓ tempo describe with empty timeseries displays the size
 ✓ tempo describe with timeseries of size 1 displays the size
 ✓ tempo describe with chronological timeseries of size 2 displays the size
 ✓ tempo describe with antichronological timeseries of size 2 displays the size
 ✓ tempo describe with timeseries with repeated offsets displays the size
 ✓ tempo describe with empty timeseries displays the duration
 ✓ tempo describe with timeseries of size 1 displays the duration
 ✓ tempo describe with chronological timeseries of size 2 displays the duration
 ✓ tempo describe with antichronological timeseries of size 2 displays the duration
 ✓ tempo describe with timeseries with repeated offsets displays the duration
 ✓ tempo describe with empty timeseries displays the amplitude
 ✓ tempo describe with timeseries of size 1 displays the amplitude
 ✓ tempo describe with chronological timeseries of size 2 displays the amplitude
 ✓ tempo describe with antichronological timeseries of size 2 displays the amplitude
 ✓ tempo describe with timeseries with repeated offsets displays the amplitude

25 tests, 0 failures

bats-core/bin/bats test_show.bats
test_show.bats
 ✓ tempo show with empty timeseries works
 ✓ tempo show with timeseries of size 1 works
 ✓ tempo show with timeseries of size 1 with spaces works
 ✓ tempo show with chronological timeseries of size 2 works
 ✓ tempo show with antichronological timeseries of size 2 works
 ✓ tempo show with timeseries with repeated offsets works
 ✓ tempo show with timeseries with multiple repeated offsets works
 ✓ tempo show with year-changing timeseries works
 ✓ tempo show with month-changing timeseries works
 ✓ tempo show with day-changing timeseries works
 ✓ tempo show with hour-changing timeseries works
 ✓ tempo show with minute-changing timeseries works

12 tests, 0 failures

bats-core/bin/bats test_memory.bats
test_memory.bats
 ✓ tempo describe runs without memory problem
 ✓ tempo help runs without memory problem
 ✓ tempo show runs without memory problem on empty timeseries
 ✓ tempo show runs without memory problem on nonempty timeseries
 ✓ tempo interpolate runs without memory problem on nonempty timeseries
 ✓ tempo interpolate runs without memory problem on empty timeseries

6 tests, 0 failures

bats-core/bin/bats test_interpolate.bats
test_interpolate.bats
 ✓ tempo interpolate with timeseries of size 1 works
 ✓ tempo interpolate with 3 observations returns 11 values
 ✓ tempo interpolate with no gaps works
 ✓ tempo interpolate with linear increase works
 ✓ tempo interpolate with linear decrease works
 ✓ tempo interpolate with non-integer positive step works
 ✓ tempo interpolate with non-integer negative step work
 ✓ tempo interpolate with zero step plateau then jump at end
 ✓ tempo interpolate with mixed segments up/flat/down/zero-step works
 ✓ tempo interpolate with unordered input offsets works
 ✓ tempo interpolate with duplicate offsets -> last value wins
 ✓ tempo interpolate with negative values and sign flip
 ✓ tempo interpolate with large gap under MAX_SIZE capacity
 ✓ tempo interpolate with invalid observation format exit 2
 ✓ tempo interpolate with negative offset exit with code 2
 ✓ tempo interpolate with invalid datetime exit with code 2

16 tests, 0 failures

bats-core/bin/bats test_interpolate_with_option.bats
test_interpolate_with_option.bats
 ✓ test interpolate with option -s 2s works
 ✓ test interpolate with larger time step returns reference observation
 ✓ test interpolate with invalid time step exits with error
 ✓ test interpolate with zero time step exits with error
 ✓ test interpolate with negative time step exits with error
 ✓ test interpolate with option -s 1m works
 ✓ test interpolate with option --step 1m works
 ✓ test interpolate with option -s 10s works
 ✓ test interpolate without option uses default step 1s
 ✓ test interpolate with bad option exits with error
 ✓ test interpolate without integer in time step -s s exits with error
 ✓ test interpolate without unit in time step -s 10 exits with error
 ✓ test interpolate with option --step 2s works

13 tests, 0 failures
```

## Mise en contexte

Une *horodate* est un instant donné (en anglais, *timestamp*) et une *valeur*
est une quantité quelconque qu'on associe à cette horodate. Une paire $`(t,
v)`$, où $`t`$ est une horodate et $`v`$ une valeur, est donc appelée une
*observation*. Une *série temporelle* peut donc être vue comme un ensemble
d'observations. L'application `tempo` lit une série temporelle $`T`$ sur
l'entrée standard (`stdin`), puis affiche sur la sortie standard (`stdout`)
différentes informations sur $`T`$.

Considérons le flux de texte suivant, qui décrit une série temporelle de six
observations:

```
2025-09-01T00:00:00
0 10
28800 40
57600 15
86400 35
115200 50
144000 25
```

Plus spécifiquement:

* La première ligne du flux (`2025-09-01T00:00:00`) indique l'horodate de
  référence de la série temporelle au format `AAAA-mm-JJTHH:MM:SS`. Ce format
  est notamment reconnu par les standards
  [ISO8601](https://en.wikipedia.org/wiki/ISO_8601) et
  [RFC3339](https://datatracker.ietf.org/doc/html/rfc3339)
* Les lignes suivantes du flux de texte contiennent les observations, une
  observation par ligne
* Une observation est une ligne contenant deux valeurs, séparées par une ou
  plusieurs espaces (par exemple, `28800 40`)
* La première valeur d'une observation (par exemple `28800`) est un entier
  positif ou nul correspondant au décalage (en secondes) du moment où
  l'observation est effectuée par rapport à l'horodate de référence
  (`2025-09-01T00:00:00`)
* La seconde valeur d'une observation (par exemple `40`) est un entier
  correspondant à la valeur observée

Une représentation graphique de la série temporelle ci-haut est disponible dans
le fichier PNG suivant:
![Une série temporelle de 6 observations](doc/timeseries.png)

Plus généralement, pour être valide, un flux de texte doit respecter les
contraintes suivantes:

1. La première ligne du texte doit contenir une horodate valide respectant le
   format `AAAA-mm-JJTHH:MM:SS`
2. Chacune des autres lignes doit contenir une observation, c'est-à-dire
   qu'elle doit avoir une correspondance complète avec l'expression régulière
   étendue (ERE)
   `OFFSET[:blank:]*VALUE[:blank:]*`,
   où
    * `OFFSET` est un entier non négatif
    * `VALUE` est un entier
3. Un *entier* est une chaîne de caractères qui a une correspondance complète
   avec l'ERE `0|([-]?[1-9][0-9]*)`;
4. Un *entier non négatif* est une chaîne de caractères qui a une
   correspondance complète avec l'ERE `0|([1-9][0-9]*)`;

Des exemples de séries temporelles valides (extension `.ts`) et invalides
(extension `.invalid`) sont donnés dans le répertoire [`examples`](examples).

## Utilisation

L'application `tempo` utilise des *sous-commandes* afin de préciser
l'information qu'on souhaite afficher à propos d'une série temporelle. Pour le
moment, trois sous-commandes sont supportées:

1. `tempo describe`
2. `tempo help`
3. `tempo show`

Elles sont détaillées dans les sous-sections qui suivent.

## La sous-commande `help`

Lorsque vous lancez le programme avec la sous-commande `help`, un manuel
d'utilisation s'affiche sur la sortie standard:

```text
$ bin/tempo help
Usage: tempo SUBCOMMAND
Displays information about a timeseries.

SUBCOMMAND is mandatory and must take one of the following values:
  describe: describes the timeseries
  help: shows this message
  show: list the observations of the timeseries
  interpolate: list the observations of the timeseries and interpolate 
  missing values between observations. By default, interpolation is linear
  and time-weighted is set to 1; value-weighted is calculated between
  observations.

A timeseries is a text stream that must satisfy the following syntax:

  1. The first line must contain a valid reference datetime with format
       YYYY-mm-DDTHH:MM:SS
     where YYYY are the 4 digits for the year,
           mm are the 2 digits for the month,
           DD are the 2 digits for the day,
           HH are the 2 digits for the hour,
           MM are the 2 digits for the minutes and
           SS are the 2 digits for the seconds
  2. Each of the remaining line must contain an observation, given with the
     format
       OFFSET VALUE
     where OFFSET is a positive integer indicating the number of seconds offset
                  with respect to the reference datetime and
           VALUE is an integer
```

## La sous-commande `show`

La sous-commande `show` affiche la série temporelle sur la sortie standard dans
un format différent de celui considéré lors de la lecture. Plus précisément,
elle affiche en ordre chronologique chacune des observations, en commençant par
l'horodate de l'observation, suivie par la valeur observée, en utilisant une
espace comme séparateur.

Par exemple, si on reprend la série temporelle illustrée plus haut (voir fichier
[`examples/6.ts`](examples/6.ts)), alors on obtient ceci:

```
$ bin/tempo show < examples/6.ts
2025-09-01T00:00:00 10
2025-09-01T08:00:00 40
2025-09-01T16:00:00 15
2025-09-02T00:00:00 35
2025-09-02T08:00:00 50
2025-09-03T00:00:00 25
```

Ainsi, la commande affiche les 6 observations contenues dans la série
temporelle, en ordre chronologique, en utilisant l'espace comme séparateur.
Chaque observation est donnée par une paire d'horodate et de valeur entière.

## La sous-commande `describe`

La sous-commande `describe` affiche différentes informations à propos de la
série temporelle:

* Son *domaine* (*domain*): le plus petit intervalle temporel recouvrant toutes
  les horodates des observations
* Son *codomaine* (*codomain*): le plus petit intervalle de valeurs recouvrant
  toutes les valeurs des observations
* Sa *taille* (*size*): le nombre d'observations qu'elle contient
* Sa *durée* (*duration*): l'écart (en secondes) entre l'horodate de la
  dernière observation et l'horodate de la première observation
* Son *amplitude* (*amplitude*): l'écart entre la plus grande valeur observée
  et la plus petite valeur observée

Toujours avec l'exemple précédent:

```
$ bin/tempo describe < examples/6.ts
Domain: [2025-09-01T00:00:00, 2025-09-03T00:00:00]
Codomain: [10, 50]
Size: 6
Duration: 172800
Amplitude: 40
```

## La sous-commande `interpolate`

La sous-commande `interpolate` affiche la série temporelle sur la sortie
standard dans le même format que la sous-commande `show`, mais en interpolant
les
valeurs manquantes entre les observations. Par défaut, l'interpolation est
linéaire
et le poids temporel est fixé à 1 ; le poids de la valeur est calculé entre
deux observations consécutives.

Par exemple, si on prend la série temporelle suivante (voir fichier
[`examples/3_10s.ts`](examples/3_10s.ts)) :

```
2025-09-01T09:00:00
0 10
5 20
10 15
```

Premièrement, on peut afficher la série temporelle sans interpolation:

```
$ bin/tempo show < examples/3_10s.ts
2025-09-01T09:00:00 10
2025-09-01T09:00:05 20
2025-09-01T09:00:10 15
```

Ensuite on interpole linéairement les valeurs manquantes entre les observations
`09:00:00` et `09:00:05`(en allant de `10` à `20`, par bonds de `2`), puis
ensuite on interpole les valeurs entre `09:00:05` et `09:00:10`(en allant de
`20` à `15`, par bonds de `-1`).

On obtient alors ceci:

```
$ bin/tempo interpolate < examples/3_10s.ts
2025-09-01T09:00:00 10
2025-09-01T09:00:01 12
2025-09-01T09:00:02 14
2025-09-01T09:00:03 16
2025-09-01T09:00:04 18
2025-09-01T09:00:05 20
2025-09-01T09:00:06 19
2025-09-01T09:00:07 18
2025-09-01T09:00:08 17
2025-09-01T09:00:09 16
2025-09-01T09:00:10 15
```

Si la série temporelle est vide ou ne contient qu'une seule observation, aucune
interpolation n'est effectuée et la série temporelle est affichée telle quelle.

### Options de la sous-commande `interpolate`

Il est possible de spécifier des options à la sous-commande `interpolate` afin
de modifier son comportement et la façon dont l'interpolation est effectuée.
Actuellement, une seule option est supportée pour définir le pas de temps entre
les observations interpolées.
Les options acceptées sont `--step TIME_OPTION` ou `-s TIME_OPTION`, où
`TIME_OPTION` est une chaîne de caractères formée par un entier suivi d'une
unité `N[smh]`, où l'entier N est un entier strictement positif et l'unité est `s`
pour secondes, `m` pour minutes ou `h` pour heures. Par exemple, `10s` signifie
un pas de temps de 10 secondes, `5m` signifie un pas de temps de 5 minutes et `
2h` signifie un pas de temps de 2 heures.

Par exemple, si on prend la série temporelle suivante (voir fichier
[`examples/3_10s.ts`](examples/3_10s.ts)) :

``` 
2025-09-01T09:00:00
0 10
5 20
10 15
```

On peut interpoler les valeurs manquantes entre les observations avec un pas de
temps de 2 secondes comme suit :

```
$ bin/tempo interpolate --step 2s < examples/3_10s.ts
2025-09-01T09:00:00 10
2025-09-01T09:00:02 14
2025-09-01T09:00:04 18
2025-09-01T09:00:05 20
2025-09-01T09:00:07 18
2025-09-01T09:00:09 16
2025-09-01T09:00:10 15
```
#### Gestion des erreurs
Si une option non reconnue est fournie à la sous-commande `interpolate`, un
message d'erreur est affiché sur la sortie d'erreur standard (`stderr`) et le
programme se termine avec un code de sortie non nul. On peut illustrer ceci en
fournissant une option invalide, comme suit:

- Options non reconnue
```
$ bin/tempo interpolate --unknown-option 10s < examples/3_10s.ts
error: unrecognized subcommand option '--unknown-option'
$ echo $?
1
```
- Valeur de l'option manquante
```
$ bin/tempo interpolate --step < examples/3_10s.ts
error: error: unrecognized option value ' ' for -s/--step
$ echo $?
1
```
- Valeur de l'option invalide
```
$ bin/tempo interpolate --step 0x10 < examples/3_10s.ts
error: error: unrecognized option value '0x10' for -s/--step
$ echo $?
1
```
- Valeur de l'option avec unité invalide
```
$ bin/tempo interpolate --step 10x < examples/3_10s.ts
error: error: unrecognized option value '10x' for -s/--step
$ echo $?
1
```
- Valeur de l'option avec entier négatif
```
$ bin/tempo interpolate --step -5s < examples/3_10s.ts
error: error: unrecognized option value '-5s' for -s/--step
$ echo $?
1
``` 
- Valeur de l'option avec entier nul
```
$ bin/tempo interpolate --step 0s < examples/3_10s.ts
error: error: unrecognized option value '0s' for -s/--step
$ echo $?
1
```
- Valeur de l'option avec partie entière manquante
```
$ bin/tempo interpolate --step s < examples/3_10s.ts
error: error: unrecognized option value 's' for -s/--step
$ echo $?
1
```
- Valeur de l'option avec partie unité manquante
```
$ bin/tempo interpolate --step 10 < examples/3_10s.ts
error: error: unrecognized option value '10' for -s/--step
$ echo $?
1
``` 
## Auteur
Mbouna Songwa Ulrich Stanislas (MBOU23309701)

## Dépendances de l'application

Pour la réalisation et le bon fonctionnement de ce projet, les dépendances
suivantes ont été utilisées :

- **GCC (GNU Compiler Collection)** : Un compilateur C utilisé pour compiler
  le code source du projet. [Lien officiel](https://gcc.gnu.org/)
- **Make** : Un outil d'automatisation de la compilation qui utilise le
  fichier `Makefile` pour gérer le processus de construction du projet.
  [Lien officiel](https://www.gnu.org/software/make/)
- **Bats (Bash Automated Testing System)** : Un framework de test pour
  Bash qui permet d'écrire et d'exécuter des tests automatisés pour le
  programme. [Lien officiel](https://github.com/bats-core/bats-core)

## Références

Dans l'optique de se documenter sur certaines structures de donnée et leurs
spécifications, les références suivantes ont été utilisées :

- [The C Programming Language - Brian W. Kernighan and Dennis M. Ritchie](https://www.amazon.com/C-Programming-Language-2nd/dp/0131103628)
- [C Standard Library - cplusplus.com](http://www.cplusplus.com/reference/clibrary/)
- [C Programming - GeeksforGeeks](https://www.geeksforgeeks.org/c-programming-language/)
- [C Programming Language - Tutorialspoint](https://www.tutorialspoint.com/cprogramming/index.htm)
- [ChatGPT - OpenAI](https://chat.openai.com/) Pour des questions spécifiques
  sur la syntaxe du langage C et des exemples d'utilisation.

## État du projet

Indiquez toutes les tâches qui ont été complétés en insérant un `X` entre les
crochets. Si une tâche n'a pas été complétée, expliquez pourquoi.

* [x] Le nom du dépôt GitLab est exactement `inf3135-253-tp2`
* [x] L'URL du dépôt GitLab est exactement (remplacer `utilisateur` par votre
  nom identifiant GitLab)
  `https://gitlab.info.uqam.ca/utilisateur/inf3135-253-tp2`
* [x] Les utilisateurs `blondin_al` et `guite-vinet.julien` ont accès au projet
  en mode *Maintainer*
* [x] Le dépôt GitLab est un *fork* du gabarit fourni
* [x] Le dépôt GitLab est privé
* [x] Le dépôt contient au moins un fichier `.gitignore`
* [x] Les sections incomplètes de ce fichier (`README.md`) ont été complétées
* [x] Toutes les fonctions du fichier `tempo.c` sont documentées (*docstring*)
