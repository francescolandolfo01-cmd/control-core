# NOTES

Diario del percorso S0 + 12 settimane (21/10/2026 - 17/01/2027): cosa ho imparato, cosa blocca, regole da ricordare.

## 2026-10-21 (mer) · S0

**Fatto**
- Setup Ubuntu 24.04 in WSL2, g++ 13, CMake.
- Missing Semester lezioni 1–2 (The Shell, Shell Tools and Scripting): esercizi marco/polo e "esegui finché non fallisce".
- Chiave SSH su GitHub.
- Repo `control-core`: CMakeLists con libreria INTERFACE C++17, GoogleTest via FetchContent, test smoke, GitHub Actions verde, badge CI nel README, primo merge via PR (#1).

**Da rivedere**
- Teoria delle lezioni 1–2; esercizi 4–5 della lezione 2 rimasti indietro (fatti il 22/10).

## 2026-10-22 (gio) · S0

**Fatto**
- Ripasso lezioni 1–2: script `~/bin/conta.sh` corretto (conta gli `.html` sotto una cartella).
- Missing Semester L2, es. 4: zip ricorsivo degli `.html` con nomi con spazi:
  `find . -type f -name '*.html' | xargs -d '\n' zip html.zip`
  (variante: `find … -print0 | xargs -0 …`).
- Missing Semester L2, es. 5: `~/bin/recent.sh [N]`, gli N file modificati più di recente:
  `find . -type f -printf '%T@ %p\n' | sort -nr | head -n "$n" | cut -d' ' -f2-`
- ROS 2 Jazzy + Gazebo Harmonic installati e verificati in WSL2: talker C++ / listener Python, `gz sim shapes.sdf`.
  - RTF Gazebo: ~95–96 % con `shapes.sdf`.
  - Rendering: motore di default (ogre2), nessun workaround necessario in WSLg.

**Da rivedere**
- `while IFS= read -r -d '' f` con `find -print0`: non ancora chiaro del tutto.

### Regole da ricordare

**Variabili e sostituzioni**

| Scrivi | Bash vede |
|---|---|
| `n` | il testo "n" |
| `$n` | il valore della variabile `n` |
| `$(cmd)` | l'output del comando `cmd` |
| `1` / `$1` | il testo "1" / il primo argomento dello script |

- Assegnazione senza spazi: `nome=valore`. Con `nome = valore` bash esegue il comando `nome`.
- Assegnare una variabile non basta: va letta con `"$nome"` dove serve (shellcheck SC2034 = variabile mai usata).
- `[` è un comando: `[ "$n" -eq 0 ]`, con gli spazi.
- Chiudere `if`/`for` dove finisce il ramo (`fi`, `done`), non in fondo al file.
- Ogni `'` aperto va chiuso; dentro gli apici `\` è letterale. Prompt `>` = apice o virgoletta non chiusi → Ctrl+C.

**find, xargs, sort, cut**
- `find` è già ricorsivo (niente `-r`). Le opzioni hanno il trattino, i valori no: `-type f -name '*.html'`. Una parola senza trattino è presa come cartella di partenza.
- Il separatore deve essere lo stesso ai due lati della pipe: `\n` ↔ `xargs -d '\n'`; `-print0` ↔ `xargs -0` / `read -d ''`.
- Mai `for f in $(find …)`: spezza i nomi sugli spazi.
- `sort` di default confronta testo carattere per carattere (`1000` < `999`); per i numeri serve `-n`.
- In `man`, le parole maiuscole (`N`, `FILE`) sono segnaposti. `cut -f2-` = dal campo 2 fino alla fine.

**Ambiente**
- Codice e repo sotto `~` (filesystem Linux), non in `/mnt/c`: lì è lento, `chmod` non si comporta come su Linux e gli editor Windows possono salvare con fine riga CRLF (`file script.sh` per controllare).
- `No such file or directory` su uno script → percorso sbagliato: controllare con `ls -l` e guardare il prompt (`~$` vs `/mnt/c/...$`).
- Errori su stderr con `>&2`; stati di uscita: 0 ok, 1 nessun risultato, 2 uso sbagliato.

## 2026-10-23 (ven) · S0

**Fatto**
- Missing Semester L5 (Command-line Environment): job control (`Ctrl+Z`, `jobs`, `bg`, `fg`, `kill %1`), segnali e `trap`.
  - `~/bin/ferma.sh`: a Ctrl+C stampa i giri fatti ed esce con 0 (`trap '…' INT`).
  - `pidwait` in `~/.bashrc`: aspetta un PID con `kill -0 "$1"`; test `sleep 5 & pidwait $!; echo finito`.
- tmux: sessione `lab`, pannelli, detach/attach; ssh: `~/.ssh/config` per GitHub, `ssh -T git@github.com` (uscita 1 = ok, niente shell). Alias `gs='git status'`.
- control-core: flusso completo da solo (branch → PR → check build → Rebase and merge → pull → pulizia branch). NOTES aggiornato a S0 + 12 settimane.
- `~/git-conflitti`: conflitto di merge (marcatori, `git add`, `git commit`), conflitto di rebase (`git add`, `git rebase --continue`), giro a memoria.
- `git stash`: pop senza conflitto, pop con conflitto (+ `git stash drop`), `stash -u` per i file non tracciati.

**Da rivedere**
- Durante un rebase "ours" = main e "theirs" = il mio commit (inverso rispetto al merge).
- Dopo Rebase and merge l'hash su main cambia: `git branch -d` può rifiutarsi anche se il contenuto è già su main.
- Gli stash si accumulano a pila: `pop` prende solo l'ultimo.

### Regole da ricordare (23/10)

**Shell**
- Un file scritto da solo sulla riga di comando viene eseguito (`~/.bashrc` → Permission denied). Per modificarlo `nano`, per caricarlo `source`.
- Modificare `~/.bashrc` non cambia il terminale aperto finché non faccio `source ~/.bashrc`.
- `kill %1` = job 1, `kill 1` = PID 1 (stessa trappola di `n` vs `$n`). `$!` = PID dell'ultimo processo in background.
- Mai cancellare la cartella in cui mi trovo: prima `cd ~`, poi `rm -rf`. `Unable to read current working directory` = sono in una cartella cancellata → `cd` con il percorso completo.

**Git**
- Ogni comando Git inizia con `git` (`pull` da solo non esiste).
- Dopo il merge su GitHub: prima `git switch main`, poi `git pull`. Mai `pull` sul branch della PR già cancellato.
- Prima di `git branch -D`: `git diff main <branch>` deve essere vuoto. Poi `git fetch --prune` per i branch remoti vecchi.
- Conflitto: cancellare tutti e tre i marcatori e tenere da ciascun lato le righe giuste. Controllo: `grep -c '<<<<<<<' file` = 0.
- Rebase in conflitto: `git add` + `git rebase --continue`, non `git commit`.
- `git stash` senza `-u` lascia i file non tracciati ma prende le modifiche ai file tracciati: prima guardare `git status`. Dopo `pop`, `git stash list` deve essere vuoto.
- Conventional commits: tipo minuscolo (`fix:`, non `FIX:`).

## 2026-10-24 (sab) · S0

**Fatto**
- learncpp capitoli 1 (C++ Basics), 2 (Functions and Files), 4 (Fundamental Data Types), esercizi in `~/cpp-lab`.

**Da rivedere**
- nomi, esercizi, per ora poca roba

## 2026-10-26 (lun) · S1

**Fatto**
- Quiz di ripasso S0 a memoria: 1 giusta su 6 senza aiuto, 3 con un indizio, 2 a metà.

**Da rivedere**
- `$nome` = valore della variabile, `$(cmd)` = output del comando, `nome` = testo.
- Rebase in conflitto: `git add` + `git rebase --continue`, mai `git commit`.
- Dopo il merge su GitHub: `git switch main`, poi `git pull`.
- `kill %1` = job 1, `kill 1` = PID 1.

## 2026-10-27 (mar) · S1

**Fatto**
- learncpp 8.12 + quiz 8.x es. 1–2 (isPrime, con variante).
- ROS 2 turtlesim: nodi, `ros2 node list/info`, remap `__node:=`, servizio `/spawn` da rqt (stringhe tra apici).
- PR docs/s1-plan mergiata; conflitto di rebase in `~/git-lab/rebase-27` risolto con `git add` + `git rebase --continue`.
- `~/cpp-lab/primo_ordine`: ZOH vs Eulero vs analitica; con Ts > 2τ Eulero diverge, ZOH no.
- learncpp 5.1–5.6: variabili `const`, letterali, sistemi numerici, regola as-if, espressioni costanti, `constexpr` (usato in `primo_ordine`).

**Da rivedere**
- learncpp 8.13–8.15 + quiz 8.x es. 3 (Hi-Lo): rimandati a sabato 31/10.
- isPrime: condizione del `for` scritta al contrario e caso `x < 2` dimenticato.
- `std::exp(-Ts / tau)`, non `e exp(1 - Ts/tau)`. ZOH: a = e^(−Ts/τ), b = K·(1 − a): K fuori dall'esponenziale.
- Passare `k * Ts` (il tempo), non `k` (l'indice).
- Copiare solo i comandi, mai il testo descrittivo sulla stessa riga.
- `git diff main <branch>`: righe `-` non bloccano la cancellazione, righe `+` sì.

## 2026-10-28 (mer) · S1

**Fatto**
- Ripasso a memoria: ciclo `for`, correzione `zohA`/`zohB`, `~/bin/quanti.sh`, job control, lettura di `git diff`, comandi dopo il merge.
- ROS 2 Understanding topics: `ros2 topic list/echo/info/pub/hz`, `ros2 interface show`, rqt_graph (togliere la spunta Hide: Debug per vedere `/_ros2cli_…`). `/turtle1/pose` a 62,5 Hz = timer di 16 ms.
- learncpp cap. 6 (operatori) + `~/cpp-lab/confronti`: `approxEqual` assoluto + relativo (6.7). `0.1 + 0.2 == 0.3` → false; `a1 == a2` → true con Ts = 0.1, ma per caso.
- `git revert` con conflitto in `~/git-lab/revert-28b`.
- CMake: primo `CMakeLists.txt` in `~/cpp-lab/primo-cmake`; `cmake -S . -B build` (configura) e `cmake --build build` (compila).
- `~/cpp-lab/primo-multi`: `primo.h` / `primo.cpp` / `main.cpp`, `namespace primo`, CMake con due `.cpp`. ZOH errore 0 rispetto all'analitica; Eulero con Ts = 2.5 diverge a segno alterno (a = −1.5).

**Da rivedere**
- `$PATH` è una variabile di sistema, non il primo argomento (`$1`).
- `'…'` = tutto letterale; `"…"` = le variabili vengono sostituite. Percorsi sempre tra virgolette: `"$1"`.
- `git diff main` confronta main con la cartella; `git diff main <branch>` confronta i due branch. Prima di `-D` servono due nomi.
- Revert in conflitto: `git add` + `git revert --continue`, mai `git commit` (primo tentativo chiuso con `git commit -m "Fixed Ki"`).
- `git status` dice quale operazione è in corso e se `git add` è già fatto.
- Tra double mai `==`: confronto con tolleranza.
- `*.cpp` prende tutti i `.cpp`: con più versioni (più `main`) si compila un file alla volta.
- Un blocco `cat > file << 'EOF'` si incolla nel terminale, non dentro nano.
- `std::max(x, y)` vuole due argomenti; per il valore assoluto si usa `std::abs`.
- Il C++ distingue maiuscole e minuscole: `k` ≠ `K`.
- Errori del compilatore: leggere solo le righe `error:` (file:riga:colonna), le `note:` dopo.
- CMake ricompila solo se il file è salvato davvero: controllare l'orario con `ls -l`.

**Rimandato**
- Quiz learncpp cap. 7 al ripasso del 29/10; finire di leggere 7.1–7.5.
- learncpp 8.13–8.15 + Hi-Lo: sabato 31/10.

## 2026-10-29 (gio) · S1

**Fatto**
- Ripasso a memoria: `approxEqual` con `std::abs`, previsione di `x++`, `~/bin/righe.sh`, `find … -print0 | xargs -0 wc -l`, job control (`kill %1`), revert in conflitto in `~/git-lab/ripasso-29`, lettura di `git diff main <branch>`.
- learncpp 7.1–7.5 + quiz 7.x in `~/cpp-lab/cap7`; `scope.cpp` con `-Wshadow`.
- ROS 2 Understanding services: `ros2 service list -t`, `ros2 interface show turtlesim/srv/Spawn`, `/spawn` di `tartaruga2`, `topic pub --once` su `/tartaruga2/cmd_vel`, `/clear`.
- Tag in `~/git-lab/tag-29`: `v0.1.0` annotato su `HEAD~1`, tag leggero `prova`.
- learncpp 12.1–12.6 (riferimenti) + `~/cpp-lab/riferimenti`: `zohCoeffs` e `passo` con `double&`, `x(5) = 1.99991`, `errMax = 2.2e-16` (= eps, ZOH esatto); `passoCopia` lascia `xc = 0`.

**Da rivedere**

*C++*
- `std::max(x, y)` = il più grande tra due valori; `std::abs(x)` = distanza da zero (seconda volta).
- `x++` restituisce il valore vecchio, `++x` quello nuovo; `x` viene incrementata subito.
- Shadowing: la variabile esterna è nascosta, non persa. `-Wshadow` avvisa del rischio di modificare quella sbagliata.
- Dichiarazione (`.h`) = firma con `;`. Definizione (`.cpp`) = firma senza `;` seguita da `{ … }`.
- Una funzione `void` non fa `return valore;`: il risultato esce assegnandolo al parametro `&`.
- A un `double&` si passa una variabile, mai un numero (`1.0` è un rvalue). `const T&` accetta tutto.
- Tipi fondamentali per valore; `const T&` per i tipi costosi da copiare; `T&` se la funzione deve modificare l'argomento.
- Il tempo è indice × Ts: `(k + 1) * Ts`, non `k + 1` (seconda volta).
- Un file per ruolo: `main.cpp` per il `main`, `primo.cpp` per le definizioni.

*CMake*
- Il nome in `add_executable(NOME …)` va ripetuto identico in ogni `target_…(NOME …)`.
- `CMakeLists.txt` con la L maiuscola: Linux distingue maiuscole e minuscole.
- `Cannot find source file` = il file non c'è o ha un altro nome: `ls -l`.

*Shell*
- `[ "$1" ]` è vero se l'argomento c'è; per "manca" serve `[ -z "$1" ]`.
- `exit 2` = stato di uscita; `>&2` = output su stderr; `>2` = scrive in un file chiamato `2`.
- `wc -l < "$1"` dà solo il numero; `wc -l` senza file legge dalla tastiera.
- `xargs` è un comando, senza trattino. `.` = cartella corrente come argomento; `pwd` = comando che la stampa.

*Git*
- `git revert` vuole un hash o `HEAD~N`, mai il messaggio del commit. `git log --oneline -1` mostra solo l'ultimo.
- `fatal: not a git repository` = cartella sbagliata: guardare il prompt.
- `git tag -a NOME -m "MESSAGGIO" COMMIT`: prima il nome del tag nuovo, il messaggio solo con `-m`.
- Un commit prima = `HEAD~1` (tilde, AltGr + ì), non `HEAD-1`.

*ROS 2*
- Topic = flusso continuo, un verso, senza risposta (come una linea di segnale in Simulink). Servizio = richiesta → risposta, una volta (come chiamare una funzione).

**Rimandato**
- Pro Git 2.6 (Tagging) + compiti 3–5 sui tag (`git tag -n`, `git diff v0.1.0 HEAD`, cancellare `prova`): ven 30/10.
- learncpp 8.13–8.15 + Hi-Lo: sabato 31/10.

## 2026-10-30 (ven) · S1

**Fatto**
- Ripasso a memoria: previsione `x++`/`++x`, `zohStep` con `double&` (x(1) = 1.72933, errore < 1e-12), `~/bin/controlla.sh` (stderr + `exit 2`), job control, `git revert HEAD~N` in `~/git-lab/ripasso-30`, ours/theirs nel rebase.
- ROS 2 Understanding parameters: `ros2 param list/get/set/dump`, `background_r` = 150, `~/ros2-lab/turtlesim.yaml`, riavvio con `--ros-args --params-file`.
- learncpp 16.1–16.6, 16.8 (`std::vector`, `std::size_t`, range-based for) + `~/cpp-lab/vettori`: `media` = −0.166667, `maxAbs` = 4.
- Pro Git 2.6 Tagging + compiti 3–5 in `~/git-lab/tag-29`: `git tag -n`, `git diff v0.1.0 HEAD`, `git tag -d prova`.
- `~/cpp-lab/simula-vettori` (`sim.h`/`sim.cpp`/`main.cpp`, namespace `sim`, CMake con `-Wall -Wextra -Wshadow`): `tempi`, `simula`, `analitica`, `errMax`.
  - Ts = 0.1, N = 50: x(5) = 1.99991, errMax ZOH = 2.2e-16, errMax Eulero = 0.0804.
  - Eulero con orizzonte 5 s: N = 25/50/100/200 → 0.1787 / 0.0804 / 0.0384 / 0.0188 (si dimezza con Ts: primo ordine).

**Da rivedere**

*C++*
- Dopo il passo k lo stato è x[k+1], al tempo `(k + 1) * Ts` (terza volta, corretto da solo).
- Nel `.cpp` niente `;` dopo la firma della definizione (terza volta).
- Un'operazione da fare una volta (dividere per n) va dopo il ciclo, non dentro.
- In un "massimo di |…|" si confronta e si salva la stessa quantità: `std::abs(v[j])`, non `v[j]`.
- `std::vector<double> x(N)` crea N elementi: tra tonde va la lunghezza totale (`u.size() + 1`, non `1`).
- Il ciclo che riempie un vettore usa `v.size()` di quel vettore (`k < n` lasciava `t[n] = 0` → errMax = valore finale).
- `v` = vettore intero, `v[k]` = un elemento: `std::cout` vuole un elemento, `errMax`/`simula`/`analitica` il vettore.
- Range-based for: il tipo è quello dell'elemento (`double&` per modificare), il nome è libero e vive solo nel ciclo.
- Ciclo a indice se serve la posizione `k`; range-based for se serve solo l'elemento.
- Dentro un ciclo usare solo le variabili del giro (`NB`, `tB`), non quelle del blocco precedente.
- Una variabile locale non prende il nome della funzione (`media` dentro `media`).

*Errori del compilatore e a runtime*
- `expected ';' before X` → manca il `;` nella riga prima di X.
- `expected unqualified-id before '{'` → `;` di troppo dopo la firma nella riga sopra.
- `no match for 'operator<<' … std::vector` → sto stampando un vettore intero.
- Con un muro di `note:` leggere solo la prima riga `error:`.
- `malloc(): corrupted …` = scrittura fuori da un vettore fatta prima di quel punto; `-g -fsanitize=address` dà la riga.

*Shell*
- `syntax error near unexpected token 'fi'` → manca `then`, o il `;` prima di `then`, o gli spazi in `[ … ]`.
- Shebang `#!/bin/bash` sulla riga 1, senza spazi prima.
- `cd: No such file or directory` → la cartella non esiste: `mkdir -p`.

*Git*
- Rebase: ours = main (dove Git è seduto), theirs = il mio commit; nel merge è il contrario (seconda volta).
- Prima di modificare: `git status` → main pulito → `git pull` → `git switch -c NOME`.
- `git diff A B`: due nomi (branch, tag, hash, `HEAD~N`), mai tre; `git` + spazio + sottocomando.
- Tag annotato = oggetto con autore, data, messaggio; tag leggero = solo puntatore. `git push origin NOMETAG` o `--tags`.
- Prima di `git tag -d` rileggere il nome (cancellato `v0.1.0` per sbaglio, ricreato su `HEAD~1`).

*ROS 2*
- Parametro = configurazione del nodo (il K del blocco Gain); topic = segnale che scorre; servizio = richiesta → risposta.
- `ros2 param dump` stampa YAML (redirect `>` per salvarlo); `param load` = nodo già avviato; all'avvio `--ros-args --params-file FILE`.

**Rimandato**
- learncpp 8.13–8.15 + Hi-Lo: sabato 31/10.

## 2026-10-31 (sab) · S1

**Fatto**
- Ripasso: `~/bin/esiste.sh FILE` (stderr + `exit 2` se manca l'argomento, `0` se il file esiste, `1` se no); messaggio conventional per il commit del 30/10: `docs(notes): add 30 Oct log`.
- learncpp 8.13–8.15 (`Random.h`) + `~/cpp-lab/random/dado.cpp`: 6000 tiri, conteggi ~1000 per faccia.
- Quiz 8.x es. 3 Hi-Lo in `~/cpp-lab/hilo`: 7 tentativi, `playAgain` con `do-while`.

**Da rivedere**

*Shell*
- Prompt `~/bin/esiste.sh$` = sono dentro una cartella con quel nome. Gli script si creano con `nano ~/bin/nome.sh`, non con `mkdir`.
- `ls -l` su un file = una riga; su una cartella = `total` + contenuto.
- `rmdir` cancella solo cartelle vuote. `mv A B` con `B` cartella mette `A` dentro `B`, non lo rinomina.
- `source` solo per `~/.bashrc`: su uno script con `exit` chiude il terminale (ero finito in PowerShell, `wsl` per tornare).
- `>&2` = stderr; `>2` = crea un file chiamato `2` (seconda volta).
- `[ … ]` e `test …` sono lo stesso comando: mai insieme.
- I segnaposti maiuscoli di `man` (`FILE`) si sostituiscono con il valore vero, qui `"$1"` (seconda volta).
- `nano nome` apre il file nella cartella corrente; se non c'è ne crea uno vuoto. Per modificare uno script in `~/bin`: `nano ~/bin/nome.sh`.
- `which nome` vuoto = file mancante, non eseguibile, o cartella non nel `PATH`.
- `bash -x script argomenti` mostra ogni riga con le variabili sostituite: primo strumento quando il risultato è sbagliato.

*C++*
- `… has not been declared` = dichiarazione non vista: controllare `#include "File.h"` e che il `.h` non sia vuoto (`touch` crea file vuoti, `wc -l` per controllare).
- `do { … } while (condizione);`: `;` solo alla fine, un solo `while` dopo la `}`.
- Con più errori correggo solo il primo e ricompilo. `expected X before Y` = l'errore è appena prima di Y.
- `if`/`else` senza graffe controllano una sola istruzione: `return true;` fuori dalle graffe veniva eseguito sempre. L'indentazione non conta.
- `std::cin >> ch` con `char` legge un carattere alla volta: `76` = due risposte.
- Caratteri tra apici singoli: `'y'` è un `char`, `"y"` una stringa.

*Git*
- Conventional commit = `tipo(scope): descrizione`; per NOTES sempre `docs(notes): …`. L'hash lo genera Git.
- Senza modifiche `git commit` risponde `nothing to commit`: prima `git status`.

**Rimandato**
- learncpp 13.1, 13.7–13.10 (struct) + `~/cpp-lab/struct-zoh`: dom 1/11, insieme a NOTES e PR.

## 2026-11-03 (mar) · S2

**Fatto**
- Ripasso a memoria: `tempo.cpp`, previsione `for` senza graffe (`-Wmisleading-indentation`), `righe2.sh`, `mv`, `source` vs `bash`, tag annotato `v0.2.0` su `HEAD~1`, ours/theirs nel rebase.
- ROS 2 Understanding actions: `ros2 action list -t/info/send_goal --feedback`, `interface show turtlesim/action/RotateAbsolute`.
- learncpp 13.1, 13.7–13.10 + `~/cpp-lab/struct-zoh`: a = 0.818730753, b = 0.362538494, x(5) = 1.9999092.
- Eigen 3.4.0 installato (`libeigen3-dev`).

**Da rivedere**
- Senza graffe `for`/`if`/`else` comandano una sola istruzione: graffe sempre (seconda volta).
- `source` esegue nel terminale corrente (un `exit` lo chiude); `bash script.sh` in un processo figlio.
- `mv ORIGINE DESTINAZIONE`: due argomenti, niente parole in più.
- Azione: goal e result = servizi, feedback = topic. Cancel = lo chiede il client; abort = lo decide il server.
- I tasti del teleop vanno premuti nel pannello del teleop; `f` cancella la rotazione.
- Struct: i valori tra `{ }` riempiono i membri nell'ordine di dichiarazione; i restanti prendono il default.
- Passare una struct per `const Nome&`; `Nome&` solo per modificarla. Con `Nome p;` senza `{}` i membri senza default non sono inizializzati.
- L'output deve seguire il formato atteso (ordine dei membri, spazi).

## 2026-11-04 (mer) · S2

**Fatto**
- Ripasso a memoria: struct + `for` senza graffe, `maxAbsErr` (2.5), `~/bin/conta-righe.sh` (exit 2/1/0), quoting `'…'` vs `"…"`, sequenza dopo il merge, revert in conflitto.
- ROS 2 logging: livelli FATAL → DEBUG, `/rosout` (topic), rqt_console, `--ros-args --log-level WARN`.
- learncpp 14.1–14.5 + `~/cpp-lab/classe-zoh`: classe `FirstOrder` con `step`, `state() const`, membri `private`. a = 0.818730753, b = 0.362538494, x(5) = 1.9999092, errore 0.
- Pro Git 7.7 Reset Demystified + `~/git-lab/reset-03`: `--soft`, `--mixed`, `--hard`, squashing, `git reset FILE`.
- learncpp 14.9–14.11: costruttore con member initializer list in classe-zoh; prova `-Wreorder` (b = −4e+214 con l'ordine sbagliato).

**Da rivedere**

*Git*
- soft = HEAD; mixed = HEAD + index; hard = HEAD + index + cartella. `git reset HASH` senza opzione = `--mixed`.
- Dopo `--mixed` serve di nuovo `git add` prima del commit.
- `--hard` distrugge le modifiche non committate: prima `git status`.
- Prima di `branch -d`/`-D`: `git diff main <branch>`. Il branch remoto si cancella su GitHub; `fetch --prune` pulisce solo i riferimenti locali.
- In un'operazione in corso: `git add FILE` + `git <operazione> --continue`, mai `git commit`.

*Shell*
- `"feat: riga $4"` → `$4` è il 4° argomento (vuoto): il testo si scrive senza `$` (terza volta).
- Il percorso di un file è relativo alla cartella del prompt.
- Tilde: se AltGr + ì non funziona, `HEAD^`, hash o `$HOME`.

*C++*
- Le funzioni membro si chiamano sull'oggetto (`sys.step()`), non sulla classe.
- La classe tiene lo stato, chi la usa tiene la storia (vettore nel `main`).
- Dichiarato un costruttore, il costruttore di default sparisce.
- I membri si inizializzano nell'ordine di dichiarazione, non della lista: `-Wreorder` e `-Wuninitialized` non si ignorano.
- L'etichetta di una stampa dice cosa si stampa (errore ≠ analitica).

*ROS 2*
- `/rosout` è un topic: senza risposta = topic (seconda volta). "Feedback" solo per le azioni.

**Rimandato**
- struct-zoh: formato di stampa e riga `q{2.0}`.

## 2026-11-05 (gio) · S2

**Fatto**
- Ripasso: C++ 1–2, `mv`, `source` vs `bash`, `git reset HEAD^`.
- GoogleTest Primer: Basic Concepts, Assertions, Simple Tests, `EXPECT_NEAR`.
- `FirstOrderZoh` in control-core (`include/control_core/first_order_zoh.h`) + 2 test gtest, 3/3 ctest, PR mergiata (`6db9ab0`).

**Da rivedere**

*C++*
- `TEST(Suite, Nome)`: prima la suite, poi il nome del test.
- Funzioni membro sull'oggetto (`g.apply`), non sulla classe (seconda volta).
- Una variabile dichiarata nel `for` non esiste dopo la `}`: la stampa va dentro il ciclo.
- Il nome dell'argomento passato non deve coincidere con quello del parametro.
- `x++` restituisce il valore vecchio, `++x` quello nuovo (seconda volta).

*Shell / Git*
- I file di test vanno in `tests/`: controllare la cartella del prompt prima di `nano`.
- Il messaggio di commit non è un nome di file.
- `git log` funziona solo dentro il repo giusto.

**Rimandato**
- ROS 2 launch e NOTES 5/11: ven 6/11.

## 2026-11-06 (ven) · S2

**Fatto**
- Ripasso: `k++`/`++k`, `gain.cpp` (oggetto vs classe, scope del `for`), `mv`, `primo-arg.sh`, `git reset HEAD^` = `--mixed` (corretto senza aiuto).
- ROS 2 Launch (Concepts + tutorial): `ros2 launch turtlesim multisim.launch.py`, due turtlesim in namespace diversi.
- learncpp 11.6, 11.7, 11.9 + `~/cpp-lab/template-zoh`: `quadrato<T>`, `simulaN<N>`, x(1) = 1.72933, x(5) = 1.99991.
- Pro Git 2.3 Viewing the Commit History: `-p`, `--stat`, `--since`, `-S`, `-- percorso`.
- PR NOTES 5/11 mergiata (`d0129bb`).
- Eigen: The Matrix class + Matrix and vector arithmetic. Van Loan su carta per il doppio integratore (M³ = 0).
- `~/cpp-lab/eigen-doppio` (CMake + `find_package(Eigen3)`): x(5) = [12.5; 5], errori 7e-15 e 2e-15.

**Da rivedere**

*C++ / Eigen*
- Dopo k passi il tempo è `k * Ts` (e `N * Ts`), non `k`/`N` (terza volta).
- `x(i)` in Eigen = elemento i-esimo, non "x al tempo i": la soluzione analitica è una formula a parte.
- Tra `< >` vanno i valori noti in compilazione (`simulaN<50>`), tra `( )` gli argomenti a runtime.

*Git*
- `git switch -d` = detach, non delete. Per cancellare: `git branch -d`/`-D`. `HEAD detached` → `git switch main`.
- Dopo Rebase and merge l'hash cambia: `git diff main <branch>` vuoto → `git branch -D`.
- `--` da solo = separatore tra opzioni e percorsi; `--stat` = opzione lunga.

*ROS 2*
- Nome del topic = namespace + nome (`/turtlesim1/turtle1/cmd_vel`). `pub`/`echo`/`list` sono verbi di `ros2 topic`.
- Launch file: Python, XML, YAML.

## 2026-11-07 – 2026-11-09 · S2/S3

- 7/11 riposo (piano non fatto). 8–9/11: learncpp 13.13 (class templates).

## 2026-11-10 (mar) · S3

**Fatto**
- Ripasso: prevedi10 (k*Ts, x(1) = velocità), zoh10 (-Wreorder, oggetto vs classe, graffe), `firma.sh`, `mv`, `git reset --mixed HEAD~1`, `switch -d` + stash.
- Eigen: Block operations + `MatrixBase::exp()`; `~/cpp-lab/vanloan`: Ad = [1 0.1; 0 1], Bd = [0.005; 0.1].
- ROS 2 rosbag2: record/info/play su turtlesim (`tartaruga2`: cmd_vel 82 msg, pose ~64 Hz).
- Pro Git 5.3 cherry-pick + `~/git-lab/cherry-10`.
- `StateSpace<Nx,Nu>` con ZOH Van Loan in control-core, Eigen in CMake e CI, 2 test doppio integratore (5/5), PR mergiata.

**Da rivedere**

*Git*
- `HEAD~1` (tilde) o `HEAD^`, mai `HEAD-1` (seconda volta).
- `git reset X` = torna su X (destinazione); `git revert X` = annulla X.
- `git switch -d` = detach, non delete (seconda volta).
- Con modifiche non committate Git può rifiutare lo switch: prima `git status`, poi commit o stash.
- Cherry-pick crea un commit nuovo (hash diverso: padre diverso). Conflitto: `git add` + `git cherry-pick --continue`.

*Shell*
- `source` con `exit` chiude il terminale; gli script con `bash` o con il loro nome (terza volta).

*C++ / Eigen / CMake*
- `.block(i, j, p, q)`: inizio + dimensione, indici da 0.
- Van Loan: il blocco I nasce da u̇ = 0 (ZOH), non da y = u.
- `.exp()` e le operazioni Eigen sono espressioni pigre: risultato in `Eigen::Matrix<…>`, mai `auto`.
- `(A * B).exp()` ≠ `A * B.exp()`: parentesi.
- `template <int Nx, int Nu>`: tra `< >` vanno numeri, non tipi.
- `add_executable(NOME tests/file.cpp)`: il sorgente con l'estensione.
- Un argomento vuole un valore, non un tipo: `Eigen::Matrix<double, 2, 1>::Zero()`.
- Copiando una riga controllare che sia arrivata intera fino al `;`.

*ROS 2*
- Teleop = un messaggio per tasto, solo con la sua finestra attiva.
- `record` si ferma con Ctrl+C; `play` finisce da solo e pubblica lui i messaggi.

**Rimandato**
- Test contro scipy (`tools/ref_state_space.py`): dom 15/11 se possibile, altrimenti lun 16/11.
- RK4 e cart-pole: S4.

## 2026-11-16 (lun) · S4

**Fatto**
- Ripasso a memoria: `blocco.cpp` (`.block`), `errori.cpp` (3 errori), `~/bin/esci.sh` (source vs bash), `~/bin/conta-ext.sh` (find | wc -l), commit su main senza branch riparato in `~/git-lab/main-16`, `git switch -d HEAD~1`.
- Van Loan su carta per A = [0 1; -2 -3], B = [0; 1]: Mᵏ = [Aᵏ Aᵏ⁻¹B; 0 0], e^{At} con Cayley–Hamilton, Bd = ∫₀ᵀ e^{Aτ} dτ B. Ts = 0.1: Ad(0,1) = Bd(1) = 0.0861066649579777, Bd(0) = 0.0045279585030314.
- `tools/ref_state_space.py` (scipy `cont2discrete`, zoh) + test `MatchesScipyZoh` e `StepResponseMatchesAnalytic` (x(5) = [0.4932847530; 0.0066925471], tol 1e-10). 7/7 ctest.

**Da rivedere**

*C++ / Eigen*
- Si inizializza con un valore, non con un tipo: `Eigen::Matrix<double, 2, 2>::Zero()`, con `::`, `Zero` senza s e `()` (terza volta).
- `template <int N>`: tra `< >` un numero (`2`), non un tipo (`double`) (seconda volta).
- `auto` su un'espressione Eigen = espressione pigra, non matrice; il tipo degli elementi non c'entra. Sempre `Eigen::Matrix<…>` (seconda volta).
- `extended character … is not valid in an identifier` = carattere non ASCII copiato (`−`, `“ ”`). Cercarlo con `grep -nP '[^\x00-\x7F]' FILE`. Il segno meno si riscrive a mano.

*Test*
- Copiando un test si cambiano per primi i dati (A, B, Ts) e i commenti.
- Test fallito: leggere i valori in `evaluates to` (Ad = [1 0.1; 0 1] = doppio integratore).
- Valori di riferimento = costanti nel test + commento con lo script che li genera.

*Shell*
- Se la domanda chiede cosa stampa un comando, rispondere con l'output esatto (`ciao`, `3`) (quarta volta).
- `|` = l'output diventa input del comando dopo; `$(cmd)` = l'output diventa testo nella riga di comando.
- `wc -l` senza argomenti conta le righe dalla pipe; `wc -l FILE` quelle di FILE (seconda volta).
- Per contare file non serve `-exec`. `find .` scende anche in `build/`.

*Git*
- `git reset X` sposta il branch su cui sono: prima vado sul branch da correggere, X = destinazione (seconda volta).
- Commit su main senza branch: `switch -c NOME` → `switch main` → `reset --hard origin/main` → `switch NOME` → `push`.

*Matematica*
- ∫₀ᵀ e^{-aτ} dτ = (1 - e^{-aT})/a, positivo per a > 0; il segno del coefficiente resta davanti.

**Consolidati** (1 volta su 2 senza indizi): `.block`, `HEAD~1`, `switch -d`.

**Rimandato**
- rosbag record/play e piano S4 in NOTES: mar 17/11.

## 2026-11-17 (mar) · S4

Giornata ridotta (colloquio di lavoro).

**Fatto**
- Ripasso: `zeri.cpp` (`::Zero()`, `template <int>`), `blocco17`, `wc -l`, grep non ASCII, commit su main spostati su `feat/x`, rosbag a parole.
- learncpp 20.6 Introduction to lambdas.

**Da rivedere**

*C++ / Eigen*
- `::Zero()` con `::`, non `.` (quarta volta).
- `template <int N>`: si chiama con un numero (`<3>`), non con un tipo (terza volta).

*Shell*
- `wc -l` conta i `\n`: `printf 'a\nb\nc'` → 2 (terza volta).
- `grep -nP '[^\x00-\x7F]' FILE` è una ricetta da copiare, non da sapere a memoria.

*Git*
- `git reset` sul branch da correggere, con destinazione `HEAD~N` o hash, mai un messaggio di commit.
- `HEAD~2` con la tilde; per spostare anche i file serve `--hard`.
- `git switch -c` solo per un branch nuovo, senza spazio tra `-` e `c`.

*ROS 2*
- rosbag `record`/`play` invertiti (seconda volta).

**Rimandato**
- learncpp 20.7, lambda-17, amend + reflog, RK4: fatti il 18/11.

## 2026-11-18 (mer) · S4

**Fatto**
- Ripasso: `zeri18.cpp` (3 errori corretti), `blocco18` (`.block` giusto), `wc -l` con e senza `\n` finale, `echo "righe: $(cat FILE | wc -l)"` (alternativa: `wc -l < FILE`), `~/git-lab/main-18` (`switch -c feat/y` → `switch main` → `reset --hard HEAD~2`, al primo colpo).
- learncpp 20.7 Lambda captures + `~/cpp-lab/lambda-17`: per valore 0.1073741824, per riferimento 0.3486784401.
- Pro Git 7.6 Changing the Last Commit + 7.1 RefLog Shortnames + `~/git-lab/amend-18` (amend del messaggio, amend con `--no-edit`, recupero con `HEAD@{1}`).
- `rk4Step<Nx,Nu>` in control-core (`include/control_core/rk4.h`) + 3 test: `ScalarDecayOneStep` (0.9048375, tol 1e-15), `FourthOrderConvergence` (rapporto ≈ 16.7), `MatchesStateSpaceZoh` (tol 1e-9). 10/10 ctest, PR mergiata.
- Cart-pole su carta: Lagrange, equazioni non lineari, equilibri (θ = 0, π; x qualsiasi), linearizzazione: A(2,3) = -0.981, A(4,3) = 21.582, B = [0; 1; 0; -2], autovalori 0, 0, ±4.646.

**Da rivedere**

*C++ / Eigen*
- Una funzione passata come parametro si chiama: `h*f(x)`, non `h*f`.
- Integrazione: lo stato è input e output del passo, `x = passo(x)`; x0 serve solo a inizializzare (due volte oggi).
- `f{…}` inizializza, `f(…)` chiama: `std::exp(-1.0)`.
- `x(0)` di una matrice Eigen è un `double`: gli scalari vanno in `double`, non in `Matrix<1,1>`.
- Una variabile `const` non si assegna con `<<`: si dichiara senza `const`, poi `<<`.
- In `<<` si separa solo con virgole; il `;` chiude l'istruzione (non è MATLAB).
- `Matrix<…> v{}` in Eigen NON azzera: valori casuali. Per gli zeri si usa `::Zero()`.
- `sys.state()(0)`: prima la chiamata, poi l'indice.
- Le dimensioni delle lambda vanno controllate: `u` è `<1,1>`, `x` è `<2,1>`.
- Lambda con Eigen: tipo di ritorno esplicito `-> Eigen::Matrix<…>`, altrimenti restituisce un'espressione pigra.
- `Eigen::Matrix<…> x = 1.0;` non compila: si dichiara, poi `x << 1.0;`.

*Shell*
- Pipe: il comando che produce l'output va a sinistra di `|`, `wc -l` a destra.

*Git*
- `git switch -d HEAD~1` stacca HEAD (non il commit); si torna con `git switch main`, non con `reset` (terza volta).
- `switch` sposta HEAD, `reset` sposta il branch.
- Dopo `git add` serve l'amend (o il commit): verificare con `git show --stat`.
- `reset --hard` cancella anche lo staging; il reflog recupera solo i commit.
- `~` va indietro nella storia; per tornare a un commit perso si usa `HEAD@{n}` o l'hash dal reflog.

*ROS 2*
- `record` = ascolta e registra, si ferma con Ctrl+C; `play` = pubblica e finisce da solo (terza volta).

**Consolidati**: `.block` (2 su 2 senza indizi), `HEAD~N` nel reset.

**Rimandato**
- `cart_pole.h` in C++ + test equilibrio e linearizzazione: gio 19/11.
- S4 in ritardo: smart pointer, move, optional/variant, DARE/LQR, Kalman, LESO, Python/pybind11 da ripianificare.


## 2026-11-19 (gio) · S4

**Fatto**
- Ripasso: `euler19.cpp` (3 errori, terzo con indizio), `scalare19.cpp`, `echo "header: $(find include … | wc -l)"` = 3, `.cpp` in `.` vs `tests` (7 vs 4), `~/git-lab/ripasso-19` (`switch -d` + ritorno su main, recupero con `HEAD@{1}`).
- learncpp 7.9 (inline), 12.7–12.10 (puntatori), 19.1 (new/delete) + `~/cpp-lab/puntatori-19`: x(5) = 1.99991, `nullptr` gestito, leak di 24 byte visto con ASan senza `delete`.
- Pro Git 7.10 (File Annotation, Binary Search): `git blame -L 24,24` e `git log -S` su `state_space.h` → `fa5199d`.
- `cart_pole.h` (dinamica non lineare + linearizzazione in alto) + 4 test: equilibri in alto/in basso (tol 1e-12), A e B contro differenze centrali (ε = 1e-6, tol 1e-6), energia con RK4 (h = 1e-3, 1 s, tol 1e-8). 14/14 ctest, PR mergiata.

**Da rivedere**

*C++ / Eigen*
- Lambda con Eigen: sempre `-> Eigen::Matrix<…>`, altrimenti restituisce un'espressione pigra come `auto` (terza volta, con indizio).
- `x0 << 1.0, 2.0;` su una riga è corretto: l'a capo non conta, il comma initializer riempie riga per riga.
- Un ingresso solo letto si passa per `const Tipo&`: il `const` non è un errore.
- `xp(j)` è uno scalare, `xp` il vettore; `j` è l'indice, non la perturbazione: `xp(j) = xp(j) + eps`.
- Su una matrice servono due indici `A(i, j)`; `A(j)` = indice lineare per colonne (solo la colonna 0 per j < 4).
- Un test che passa può non controllare niente (`Bn` a zero, `A(j)`): farlo fallire apposta una volta.
- Gli argomenti si abbinano per posizione: `invalid initialization of reference of type X from Y` = ordine sbagliato.
- `unused variable` su variabili delle formule = la formula non le usa: rileggerla.
- `X has not been declared` per un namespace = manca `namespace … { }` nell'header (o si chiude troppo presto).
- Le variabili locali di una funzione non esistono fuori (`c` di `cartPoleDynamics`).
- Puntatori: `p->metodo()` = `(*p).metodo()`; controllare `nullptr` prima; ogni `new` con il suo `delete`, altrimenti ASan: `detected memory leaks`.

*Shell*
- `-type f`: trattino sull'opzione, non sull'argomento.
- `paths must precede expression` → `find PERCORSO -opzione ARGOMENTO`, `'*.h'` subito dopo `-name`.
- `find .` scende anche in `build/`: dare la cartella precisa (seconda volta).
- Prima di `nano` guardare la cartella del prompt: file del ripasso creati dentro control-core (seconda volta).

*Git*
- `git blame` = ultimo commit di ogni riga che c'è oggi; `git log -S 'testo'` = commit che aggiungono o tolgono il testo, anche se oggi non c'è più.
- `-L 24,24` per una riga; con un solo numero va fino in fondo al file.

**Consolidati** (prima volta giusta senza indizi, se ripetuto escono): `h * f(x)`, stato aggiornato nel ciclo, `HEAD@{1}` dopo un reset.

**Rimandato**
- learncpp 22.1–22.5 + `~/cpp-lab/unique-19`: ven 20/11.
- Include guard in `rk4.h`: `fix(core): add include guard to rk4.h`.

## 2026-11-20 (ven) · S4

**Fatto**
- Ripasso a memoria: `lambda20.cpp` (2 errori corretti), previsione `A(1)` / `A(0, 1)` / `A(1, 0)` = `3 2 3`, `echo "test: $(find ./tests -type f -name '*.cpp' | wc -l)"` = 5, `~/bin/conta-cpp.sh` (stderr + `exit 2`, verificato con `2>/dev/null`), blame vs log -S, reset vs revert.
- learncpp 22.1–22.5 (smart pointer, r-value reference, move, `std::move`, `std::unique_ptr`) + `~/cpp-lab/unique-20`: x(5) = 1.99991, `p1` nullo dopo il move, `p2 = p1` → `use of deleted function`.
- Pro Git 7.2 Interactive Staging + `~/git-lab/patch-20`: due commit separati con `git add -p`.
- `fix(core)`: include guard in `rk4.h` e `cart_pole.h`, più `#include <Eigen/Dense>` e `<cmath>` in `cart_pole.h`. PR mergiata.
- DARE su carta: dimensioni (K 1×4, S 1×1), autovalori di A_d = e^{λTs}: 1, 1, 1.0974, 0.9113.
- `tools/ref_dare.py` (scipy `solve_discrete_are`): cart-pole, Ts = 0.02, Q = diag(1, 1, 10, 1), R = 0.1 → diag(P) = [90.973, 86.567, 1280.164, 55.355], K = [-2.7194, -4.9479, -41.6098, -9.3753].
- `dlqr<Nx,Nu>` in `include/control_core/dlqr.h` (iterazione di Riccati, `ldlt().solve`) + 3 test: `MatchesScipyDare` (P tol 1e-8, K tol 1e-10), `SatisfiesDare` (residuo < 1e-8), `ClosedLoopConverges` (‖x‖ < 1e-9 dopo 1000 passi). 17/17 ctest, PR mergiata.
- Fallimento apposta con R = 1: falliscono `MatchesScipyDare` e `ClosedLoopConverges` (‖x‖ = 7.6e-8, max |λ| = 0.984); `SatisfiesDare` passa.

**Da rivedere**

*C++ / Eigen*
- `no match for call to (…lambda(TIPI ATTESI)…) (TIPI PASSATI)`: confrontare le due liste una posizione alla volta (`u` `<2,1>` invece di `<1,1>`, seconda volta).
- Risultato sbagliato: guardare una componente alla volta e stampare i suoi ingressi prima di toccare la formula.
- `p1` = puntatore, `*p1` = oggetto, `p1->metodo()` = metodo dell'oggetto. Una funzione che vuole `Tipo&` riceve `*p1`.
- `std::move` è solo un cast: lo spostamento lo fa chi riceve (costruttore o `operator=` con `T&&`). Dopo il move un `unique_ptr` è `nullptr`.
- I commenti dello scheletro sono matematica: `ᵀ` → `.transpose()`, spazio tra fattori → `*`.
- P e K sono parametri `&`: si assegnano, non si ridichiarano (shadowing, seconda volta).
- K = (R + BdᵀPBd)⁻¹ BdᵀPAd con il P finale in entrambi i fattori: ricalcolare S.
- Continue e discrete in variabili diverse: `A`/`B` locali, `Ad = ss.Ad();` / `Bd = ss.Bd();` nei parametri.
- In un'espressione come A⁻¹·b non si calcola l'inversa: `S.ldlt().solve(b)` (`ldlt` per matrici simmetriche definite positive).
- `(Pn - P).cwiseAbs().maxCoeff()` = massimo |·| senza cicli; il risultato è un `double`.
- Vettore riga `(1, N)`: il primo indice è sempre 0 (`K(0, j)`, non `K(j, j)`).

*Test*
- Il riferimento viene da uno strumento indipendente (scipy), mai dall'output del codice testato.
- `ASSERT_…` per le condizioni senza cui il test non ha senso, `EXPECT_…` per i valori.
- Ogni `TEST` è una funzione separata: quello che scrivo in uno non vale negli altri.
- Test di coerenza (residuo ≈ 0) = errori nell'algoritmo; test contro un riferimento = anche errori nei dati. Servono tutti e due.

*Git*
- `blame` = righe che ci sono oggi; `log -S 'testo'` = commit che aggiungono o tolgono il testo (seconda volta).
- Commit solo locale → `reset`; commit già pushato su `main` → `revert`.
- `git diff` = cartella vs staging; `git diff --staged` = staging vs HEAD.
- Dopo `git add -p`, sempre `git diff --staged` prima del commit: se è vuoto o contiene troppo, non committare.

*Shell*
- `echo "$(cmd)"` = `cmd`: `echo` serve solo per aggiungere testo.

*Matematica*
- Stabilità discreta: |λ| < 1. Se A ha autovalore λ, A_d = e^{A·Ts} ha e^{λ·Ts}.

**Consolidati**: `A(j)` indice lineare per colonne, `find` con la cartella precisa, `-type f`.

**Rimandato**
- Ripianificazione di S4: Kalman, LESO, optional/variant, Python/pybind11.

## 2026-11-21 (sab) · S4

Riposo. Il piano del 21 è stato fatto il 22.

## 2026-11-22 (dom) · S4

Recupero del piano di sabato.

**Fatto**
- Ripasso a memoria: `ripasso21.cpp` (3 errori, 2 con indizio) → stampa `3`; `unique21.cpp` (previsione `1 5` / `7`); `find ~/control-core/include/control_core -type f -name "*.h" | wc -l` = 5; `wc -l` con e senza `\n` finale (2 e 1); `git diff` vs `git diff --staged` in `~/git-lab/diff-21`; `git log -S '#include <cmath>'` → `93b6084` (con 2 indizi).
- LQR sul cart-pole non lineare (`tests/test_dlqr.cpp`): `StabilizesNonlinearCartPole` (θ₀ = 0.1, 1000 passi Ts = 0.02, 10 sotto-passi RK4 h = 0.002, u₀ = 4.160979870, ‖x(20 s)‖ < 1e-9) e `NonlinearCloseToLinearForSmallAngle` (5 s, 1e-5 < max|θ − θ_lin| < 1e-3; NumPy: 2.19e-4). 19/19, PR mergiata.
- Fallimento apposta con θ₀ = 1.2: u₀ = 49.9318 (= 41.6098 · 1.2), `x.norm()` = `nan`, perché il K lineare non regge l'angolo grande.
- Pro Git 3.5 Remote Branches + `~/git-lab/remote-22` (server bare + due cloni): `push -u`, `fetch`, `branch -r`, `branch -vv` con `ahead 1`, `push origin --delete`, `fetch --prune`.
- Kalman su carta: caso scalare A = C = Q = R = 1 → a regime P⁻² − P⁻ − 1 = 0, P⁻ = φ, P⁺ = L = 1/φ = 0.6180339887; un passo da x₀ = 0, P₀ = 1, y = 3 → P⁻ = 2, L = 2/3, x⁺ = 2, P⁺ = 2/3.
- `KalmanFilter<Nx,Nu,Ny>` in `include/control_core/kalman.h` (predict/update, `S.ldlt().solve`) + `tests/test_kalman.cpp`: `OneStepByHand` (tol 1e-15), `ScalarConvergesToGoldenRatio` (100 passi, tol 1e-12). 21/21.
- Fallimento apposta con `- m_Rn`: x = 6, P = −2, L = 2; nel secondo test P va in un ciclo di periodo 3 e non converge.

**Da rivedere**

*C++ / Eigen*
- Un parametro `&` si assegna, non si ridichiara: `Tipo K{};` dentro la funzione = shadowing, errore (terza volta).
- `auto g = [](…) -> … { … };` è corretto: l'`=` non è un errore.
- Tipi attesi vs passati nella lambda: `u` `<2,1>` invece di `<1,1>` (terza volta).
- Dopo `std::move(p1)`, `p1 == nullptr` è vero → stampa `1` (seconda volta).
- `expected unqualified-id before 'for'` → guardare la riga sopra: `,` invece di `;` alla fine della dichiarazione.
- Parametri della lambda solo letti: `const Tipo&`, altrimenti non si legano ai temporanei come `x + h*k1/2`.
- Tutto quello che sta nella libreria ha il prefisso `control_core::` (`rk4Step`).
- Copiando un ciclo si cambiano subito il nome del contatore e i limiti (`k`/1000 → `i`/10).
- `EXPECT_…(…)` finisce con `;`.
- Membri con il nome dello stato, non del valore iniziale: `m_x{ x0 }`, `m_P{ P0 }`, non `m_x0`.
- Copia-incolla nella lista di inizializzazione: cambiare anche il nome del membro (`m_Bd` ripetuto).
- `ᵀ` → `.transpose()`: `m_Ad*m_P*m_Ad.transpose()`. Con matrici quadrate l'errore compila lo stesso (terza volta).
- Il C++ distingue maiuscole e minuscole: `S`, non `s`.
- Riportare tutti i fattori della formula: `(I − L C) P`, il `P` finale mancava.
- `update(u)` invece di `update(y)`: con tipi uguali (`<1,1>`) lo scambio compila, e lo trova solo un test con valori diversi da zero.
- Un membro calcolato dentro la classe (`m_L`) si inizializza nella lista con `::Zero()`, perché non è un parametro.

*Shell*
- (nessun errore)

*Git*
- `git log -g` = reflog; `git log -S 'testo'` = commit che aggiungono o tolgono il testo (terza volta, con indizi).
- `-u` = push + imposta l'upstream; il branch remoto può non esistere prima.
- `git add` vuole un file cambiato, non la cartella del repo.
- Prima del commit guardare il branch in `git status`: commit fatto su `main` invece che su `feat/x`, riparato con `switch -c` / `switch main` / `reset --hard origin/main` / `switch`.
- Verso il server `origin NOME` con lo spazio; `origin/NOME` è la foto locale (`log`, `reset`).
- `origin/main` si sposta con `fetch`, `pull` e `push`, mai con un commit.
- `branch -vv`: ahead/behind rispetto all'ultimo fetch.

**Consolidati**: `K(0, j)` su vettore riga, `find` con la cartella precisa + `wc -l`, `wc -l` conta i `\n`, `diff` vs `diff --staged`, `push origin --delete`, `fetch --prune`.

**Rimandato**
- Tag di Git (già studiati il 29–30/10): nel ripasso di lunedì 23/11.
- Kalman sul cart-pole contro scipy (DARE duale), LESO, optional/variant, Python/pybind11: piano di S5, lunedì 23/11.

## 2026-11-23 (lun) · S5

**Fatto**
- Ripasso a memoria: `cov23.cpp` (shadowing, `;` mancante, `A` invece di `Aᵀ`, tutti e 3 senza indizi) → `6 3` / `3 3`; `move23.cpp` (previsione `1 0` / `8` giusta); `echo "TEST: $(grep -r 'TEST(' ~/control-core/tests | wc -l)"` = 21; `~/bin/ntest.sh` (stderr + `exit 2`, `exit 1` se zero file); tag annotato `v0.1.0` in `~/git-lab/tag-23` (prima leggero, rifatto); `git log -S 'ldlt().solve' --oneline -- include/control_core/dlqr.h` → `c34db3a`.
- DARE duale su carta: a = Adᵀ, b = Cᵀ, q = Qn, r = Rn → X = P⁻; L = P⁻Cᵀ(CP⁻Cᵀ + Rn)⁻¹, P⁺ = (I − LC)P⁻; `dlqr(Adᵀ, Cᵀ, Qn, Rn)` dà Kᵀ = Ad·L (guadagno del predittore).
- `tools/ref_kalman.py`: C misura x e θ, Qn = 1e-4·I, Rn = 1e-3·I → L(0,0) = 0.2842066473, L(3,1) = 0.8120211506, diag(P⁺) = [2.842e-4, 5.320e-3, 3.104e-4, 1.077e-2].
- Fallimento apposta in Python con `a = Ad`: `LinAlgError: Failed to find a finite solution` (modo con λ_d = 1 non stabilizzabile da Cᵀ, rank 3 invece di 4).
- `Kalman.CartPoleMatchesScipyDualDare` (1000 passi, y = u = 0, L tol 1e-10, diag P⁺ tol 1e-12): con (I − LC)P fallisce, L(0,0) = 1 e P fino a 2.6e26.
- Forma di Joseph in `kalman.h`: P⁺ = (I − LC)P⁻(I − LC)ᵀ + L Rn Lᵀ → 22/22, test scalari compresi.

**Da rivedere**

*C++ / Eigen*
- `std::cout` stampa un `bool` come `1` (vero) / `0` (falso); `std::boolalpha` per `true`/`false`.
- Il `return` di `main` è lo stato di uscita: `0` = successo, come `exit 0` e `$?`. Non è un `bool`.
- Dopo `std::move(p1)` la proprietà passa a `p2`: `p1 == nullptr` è vero (terza volta, spiegazione invertita).
- `&` va nei parametri, non nelle variabili locali: `declared as reference but not initialized`.
- Errore Eigen lungo: cercare `required from here` (riga del mio codice) e `Dst`/`Src` (le due dimensioni). `YOU_MIXED_MATRICES_OF_DIFFERENT_SIZES` = dimensioni diverse.
- Copiando una riga (Qn → Rn) si cambia subito anche la dimensione (`Identity()` 4×4 su Rn 2×2).
- `P = A*P*A.transpose()` funziona (il prodotto usa un temporaneo); `P = P.transpose()` no → `P.transposeInPlace()`.
- Dopo una modifica: salvare, `cmake --build build`, poi `ctest`. Output identico alla cifra = codice vecchio.

*Python*
- D ha le righe di C e le colonne di B (`(2, 1)` con C 2×4).
- Ogni variabile va definita: identità = `np.eye(n)`.
- `f"{x:.17f}"` vale per un numero; per gli array `np.set_printoptions(precision=17)`.

*Shell*
- `[ "$num" -eq 0 ]`: `$` per leggere la variabile e operatore separato da spazi. `[ num=0 ]` è sempre vero (terza volta).
- In `echo` le variabili, non testo fisso: `"$1: $num"`.
- Dentro le virgolette ogni spazio viene stampato (`tests : 7`, `21 `).

*Git*
- `git tag NOME` crea un tag leggero; per una release `git tag -a NOME HASH -m "…"`. `git show` deve mostrare `Tagger:`.
- Tag già pushato da correggere: `git tag -d NOME` + `git push origin --delete NOME`, poi ricrearlo.
- Sul server `git tag` non distingue leggero da annotato: controllare con `git show`.
- `git log -S 'testo'` vuole il testo esatto; una riga per commit = `--oneline`; dopo `--` uno spazio e il file relativo al repo (quarta volta).

*Matematica*
- (Xᵀ)ᵀ = X: trasponendo un prodotto, un fattore già trasposto torna normale.
- DARE duale: a = Adᵀ, b = Cᵀ. Il DARE dà P⁻; `gain()` usa P⁻, `covariance()` dopo `update()` è P⁺.
- P e L non dipendono da y e u: nel test si usa y = u = 0.
- (I − LC)P è simmetrica solo con L esatto; gli arrotondamenti rompono la simmetria e il modo instabile (|λ| = 1.0974) la amplifica. Joseph = X P Xᵀ + L Rn Lᵀ è simmetrica e semidefinita positiva per qualsiasi L. In 1×1 il problema non si vede.

**Consolidati**: shadowing del parametro `&` (corretto senza indizi), `grep -r … | wc -l` dentro `$(…)`, `exit 2` su stderr, `push origin --delete`.

**Piano S5 rivisto** (si tiene tutto)

| Giorno | Contenuto |
|---|---|
| Mar 24 | LESO + learncpp 12.15 `std::optional` |
| Mer 25 | learncpp 25.1–25.4, 25.7 + interfaccia `Controller` (virtual vs template) |
| Gio 26 | Python: NumPy for MATLAB users, dataclasses, typing, pytest, pyproject → `tools/` come pacchetto |
| Ven 27 | pybind11: binding di `dlqr` + pytest contro `solve_discrete_are` |
| Sab 28 | MPC condensato in NumPy + OSQP Python come riferimento |
| Lun 30 + mar 1/12 | MPC C++ su OSQP + benchmark, CI (sanitizer, clang-tidy, clang-format), release v0.1.0 |
| Mer 2/12 | Inizio P2 (ROS 2); recupero sab 5/12 |
| S12 | iLQR/DDP in NumPy come primo task, prima di Nav2 (prima se in anticipo) |

**Rimandato**
- LESO e `std::optional`: mar 24/11.

## 2026-11-24 (mar) · S5

Giornata ridotta (colloquio).

**Fatto**
- Ripasso a memoria: `move24.cpp` (previsione `1 false` / `8` giusta); `fix24.cpp` (riferimento `&` su un'espressione, `Identity()` 3×3 su una matrice 2×2, `;` mancante; il `const` del parametro segnalato per sbaglio) → `1 4` / `4 5`; `~/bin/contatest.sh` (2 errori: `grep` senza file, `-l`) → `test_kalman.cpp: 3 test`, `exit 1`, `exit 2`; `echo "header: $(find … -name '*.h' | wc -l)"` = 6; `git log -S 'IKC' --oneline` → `b5c8c45` (senza `-- percorso`); `~/git-lab/tag-23`: `v0.1.0` non esisteva, `ok` = tag leggero, `v0.1.0` annotato ricreato su `HEAD`.
- learncpp 12.15 `std::optional` + `~/cpp-lab/optional-24` (3 errori: risultato scartato, `'\n'` mancante, contatore da 0) → `3`, `nessuna radice`, `44`, `-1`, `-1`.
- LESO su carta (indizi sui passi 3 e 4): Φ e Γ esatti (A³ = 0), e⁺ = (Φ − LC)e, l₁ dal coefficiente di λ², l₂ e l₃ da somma e differenza delle altre due equazioni, limite T → 0 = T·[3ω₀, 3ω₀², ω₀³].
- `tools/ref_leso.py` (Ackermann): β = 0.951229424500714, L = [0.14631172649785792, 7.07770501325522, 116.00418067888495], differenza con la formula chiusa 1.42e-14.
- `Leso` in `include/control_core/leso.h` (3 errori: `beta` e `C` non dichiarate, `const` prima del tipo invece che dopo le parentesi) → `3712f90` su `main`.
- `tests/test_leso.cpp`: `DiscretizationMatchesStateSpace` (1e-12), `GainMatchesAckermann` (1e-10), `ErrorMatrixHasTriplePole` (< 1e-12). 25/25.
- Branch `feat/leso` "out-of-date" dopo Rebase and merge: nuovo branch `feat/leso-tests` da `main` + `cherry-pick` del commit dei test (`25ff70a`), PR #31 chiusa, `feat/leso` cancellato in locale e sul server.

**Concetti chiave**
- LESO: ẍ = d + b₀u, z = [x, ẋ, d]. Φ = [1 T T²/2; 0 1 T; 0 0 1], Γ = [T²/2; T; 0]. Predittore: ẑ⁺ = Φẑ + Γb₀u + L(y − Cẑ); con y = Cz l'errore è e⁺ = (Φ − LC)e, senza u.
- Polo triplo in β = e^{−ω₀T}: l₁ = 3(1 − β), l₂ = (1 − β)²(5 + β)/(2T), l₃ = (1 − β)³/T². Per T → 0: L ≈ T·L_c, con L_c = [3ω₀, 3ω₀², ω₀³].
- Ackermann (osservatore): L = φ(Φ) O⁻¹ [0 0 1]ᵀ, con O = [C; CΦ; CΦ²]. Polo triplo verificato con (Φ − LC − βI)³ = 0, non con `eigenvalues()`.
- `std::optional<T>`: `return std::nullopt;` (o `return {};`) = nessun valore, `has_value()`, `*r`, `value_or(x)`. Equivale a `[]` + `isempty` in MATLAB.

**Da rivedere**

*C++ / Eigen*
- Una funzione che restituisce un valore non modifica i suoi argomenti: `f(x);` butta via il risultato, serve `Tipo r{ f(x) };` (come `r = f(x)` in MATLAB).
- Contatore "k-esimo passo" (1..N): `for (int k{ 1 }; k <= N; ++k)`. Con `k{ 0 }; k < N` i giri sono N lo stesso, ma `k` vale uno in meno (43 invece di 44).
- Variabile nuova = tipo + nome (`double beta{ … };`, `Eigen::Matrix<double, 1, 3> C;` + `<<`); senza tipo è un'assegnazione a qualcosa che non esiste.
- Metodo che non modifica l'oggetto: `Tipo nome() const { … }`, con `const` DOPO le parentesi. `const Tipo nome()` rende const solo il valore restituito.
- Oggetto con nome: `control_core::Leso leso(50.0, 2.0, 0.001);`. Senza nome è un temporaneo distrutto a fine riga.
- `const Tipo&` nel parametro è una promessa della funzione, non un requisito per chi chiama: un argomento non `const` si passa sempre a un `const&`; il contrario no.
- Un riferimento non `const` non si lega a un'espressione come `A + A.transpose()`; `&` va nei parametri, non nelle variabili locali (seconda volta).
- `YOU_MIXED_MATRICES_OF_DIFFERENT_SIZES` → `required from here` e le due dimensioni (seconda volta).
- `;` mancante: l'errore compare sulla riga dopo.
- Dopo `std::move(p1)`, `p1 == nullptr` è vero; `std::boolalpha` resta attivo su `std::cout` fino a `std::noboolalpha`, anche nelle istruzioni successive.
- `*r` su un `optional` vuoto è comportamento indefinito: prima `has_value()` (nel test `ASSERT_TRUE`, poi `EXPECT_EQ(*r, …)`).

*Test*
- Il riferimento del test è `L` di Ackermann, non `L_formula`: mai dalla formula che si sta testando.
- Le ultime cifre di un riferimento possono cambiare con l'ordine delle operazioni: la tolleranza (1e-10) ne tiene conto.

*Shell*
- `grep PATTERN` senza file legge da stdin e resta in attesa: il file va dopo il pattern (`"$1"`).
- `grep -l` = nomi dei file che contengono il pattern; senza `-l` = le righe. Per contare: `grep … | wc -l`.
- `[ "$N" -eq 0 ]`: virgolette anche se N è sempre un numero.

*Git*
- Dopo "Rebase and merge" il branch è chiuso: GitHub riscrive i commit con hash nuovi, quindi altri commit sullo stesso branch lo rendono "out-of-date". Lavoro nuovo = branch nuovo da `main` aggiornato. Se è già successo: branch nuovo + `cherry-pick`, chiudere la PR vecchia, `git branch -D` sul branch vecchio (`-D` perché Git non lo vede mergiato).
- Non cliccare "Update branch" (merge commit nel branch).
- `fatal: ambiguous argument 'NOME': unknown revision` = NOME non esiste: prima `git tag` / `git branch` per vedere i nomi veri. Non inventare opzioni (`-lw`).
- `git tag -n` non distingue leggero da annotato: `git show NOME` e la riga `Tagger:`. Senza hash, `git tag -a` va su `HEAD`.
- `git log -S 'testo' --oneline -- percorso/relativo`: il `-- percorso` limita al file (quinta volta).

**Consolidati**: `grep … | wc -l` dentro `$(…)`, `find` con la cartella precisa + `-type f`, `exit 1` / `exit 2` su stderr, previsione `std::move` + `nullptr`.

**Rimandato**
- Test `Leso.EstimatesConstantDisturbance` e `Leso.FirstStepWithinTolerance` (`firstStepWithin` con `std::optional`, attesi 252 e nessun valore entro 200) + fallimento apposta con `/T` in l₂: mer 25/11.
- Pro Git 7.1 Commit Ranges + `~/git-lab/range-24`: mer 25/11.

**Domani**: test 4–5 del LESO, poi learncpp 25.1–25.4, 25.7 e interfaccia `Controller` (virtual vs template).

## 2026-11-25 (mer) · S5

**Fatto**
- Ripasso a memoria: `fix25.cpp` (`sum` senza tipo, `const int value()`, risultato di `doubled` scartato trovati da solo; contatore 1..N con indizio) → `13 20`; `pred25.cpp` (previsione `true 3` / `false -1` giusta); `~/bin/contaexpect.sh` (argomenti di `grep` invertiti) → `tests/test_leso.cpp: 10 EXPECT`, `exit 1`, `exit 2`; `echo "file con matrici 3x: $(grep -r -l … ~/control-core/tests | wc -l)"` = 1 (prima con `find | grep -r`: 20); `git log -S 'std::exp(-omega0*Ts)' --oneline -- include/control_core/leso.h` → `3712f90`; `~/git-lab/amend-25`: `reset --hard HEAD@{1}` → `4d146cc` "B originale".
- learncpp 24.1–24.5, 24.7 (ereditarietà) + 25.1–25.2 + `~/cpp-lab/virtual-25`: senza `virtual` → `5 8 8`, con `virtual` → `5 8 5`.
- Pro Git 7.1 Commit Ranges + `~/git-lab/range-25`: `main..feat` = D C, `feat..main` = E, `--left-right main...feat` = `< E`, `> D`, `> C`, `^main feat` = `feat --not main`.
- `tools/ref_leso.py` con d = −3, u = 0.5: primo passo con |d̂ − d| < 1e-3 = 252, max|ẑ − z| a 1000 passi = 3.44e-13; con 200 passi `None` (errore 8.48e-3).
- `Leso.EstimatesConstantDisturbance` (1000 passi, tol 1e-9) e `Leso.FirstStepWithinTolerance` (`firstStepWithin` con `std::optional`: 252 con 1000 passi, nessun valore con 200). 27/27, `9b83cfb` su `main`.
- Fallimento apposta con `(2*Ts*Ts)` in l₂: falliscono 4 test (l₂ = 7077.7, `(N³)` = 5e4, stime `nan`, `r1` vuoto).

**Concetti chiave**
- Derivata: `class D : public B`, costruttore `D(…) : B{ … }, m_x{ … } {}`. Si costruisce prima la base, poi la derivata; si distrugge al contrario. I `private` della base non si vedono: si usano i getter (`k()`, senza oggetto davanti dentro un metodo).
- Senza `virtual` decide il tipo del riferimento (statico, in compilazione); con `virtual` decide il tipo dell'oggetto (dinamico, a run time). La firma è la stessa in base e derivata.
- LESO con d costante: e⁺ = (Φ − LC)e, polo triplo in β = e^{−ω₀T} = 0.9512; |d̂ − d| < 1e-3 al passo 252 (≈ 12.6/ω₀). Con l₂ sbagliato |λ(Φ − LC)| = 2.816 > 1 → instabile.
- Range: `A..B` = raggiungibili da B ma non da A; `A...B` = da uno solo dei due. `origin/main..HEAD` = cosa entra in `main` con la PR; `main..origin/main` dopo `fetch` = cosa porta `pull`.

**Da rivedere**

*C++*
- Costruttore della base nella lista di inizializzazione: `: Gain{ k }`, poi i membri della derivata.
- Funzione non-`void`: ogni percorso finisce con `return` (`control reaches end of non-void function`).
- `;` mancante: l'errore compare sulla riga dopo (`expected ',' or ';' before …`) (seconda volta).
- Ogni `TEST` dichiara le sue costanti: `d` di `firstStepWithin` non esiste nel test.
- Copiando una riga si cambia subito il nome (`r1` → `r2`) (terza volta).
- `double` ed `Eigen::Matrix<double, 1, 1>` sono tipi diversi: `u` per `leso.step`, `uv` per `plant.step`.
- Stato esteso z = [x, ẋ, d]: d è `z(2)`. Con `x0(1) = d` il test passava, ma verificava la cosa sbagliata.
- Contatore 1..N: `k{ 1 }; k <= N`; cambiando l'inizio si cambia anche la condizione (terza volta).
- `std::optional` vuoto = `std::nullopt`; "nullo" (`nullptr`) si dice dei puntatori.

*Test*
- Un test verde va controllato leggendo i valori: `./build/test_X --gtest_filter=…` mostra lo `std::cout` che `ctest` nasconde.

*Python*
- `@` = prodotto matriciale (`*` di MATLAB); con gli scalari `*` (`.*` di MATLAB).

*Shell*
- `./` = cartella corrente, `~/` = home, solo all'inizio del percorso. Lavorare sotto `~`, non in `/mnt/c`.
- `grep PATTERN FILE`: prima il pattern, poi il file (terza volta).
- `grep -r PATTERN CARTELLA` cerca nel contenuto; `find … | grep` cerca nei nomi. `grep -r` senza cartella cerca in `.` (anche `build/`).

*Git*
- `git log -S 'testo' --oneline -- percorso` (sesta volta; giusto al secondo tentativo).
- `git reflog` senza argomenti per la lista completa; i numeri `HEAD@{n}` si spostano a ogni operazione.

**Consolidati**: `grep -l` + `wc -l` dentro `$(…)`, `exit 1` / `exit 2`, `reset` dal reflog.

**Rimandato**
- learncpp 25.3, 25.4, 25.7 e interfaccia `Controller` (virtual vs template): da ricollocare.

**Domani**: Python oltre la base (NumPy for MATLAB users, dataclasses, typing, pytest, pyproject) → `tools/` come pacchetto con pytest.

## 2026-11-26 (gio) · S5

**Fatto**
- Ripasso a memoria: `fix26.cpp` (`;` dopo `m_lim{}` trovato da solo; costruttore della base `: Gain{ k }` e `return y;` con indizi) → `3 5 -5`; `pred26.cpp` previsto `6 5 -1` invece di `3 5 -1` (risultato di `doubled(a)` scartato), con `k{ 0 }; k < N` → `4` giusto; `grep 'TEST(' … | wc -l` = 5; `grep -r -l 'std::optional' … | wc -l` = 1 (senza `-l`: 3 righe); `~/control-core/build/test_leso` lanciato da `/tmp` (con indizi); `git log -S 'ldlt' --oneline -- include/control_core/dlqr.h` → `c34db3a` al primo colpo; `git log --oneline HEAD~3..HEAD` (dato da Claude).
- NumPy for MATLAB users + `~/py-lab/np-26/np26.py`: 6 traduzioni giuste dopo correzioni (`solve` con indizi, stampe dopo la vista, `np.zeros((3, 3))`, assegnazione del blocco `M[0:2, 1:3] = …`).
- Python tutorial 9.3, `dataclasses`, cheat sheet di mypy + `dc26.py`: `__repr__`, `s.A[0, 0] = 5.0` permesso con `frozen`, `Ts="ciao"` accettato, `FrozenInstanceError` su `s.Ts = 1.0`.
- pytest Get Started + `assert_allclose` + `test_np26.py` (2 passed, dopo aver corretto A nei dati del test).
- Pro Git 2.2 Ignoring Files / Removing Files + `~/git-lab/ignore-26`: `.gitignore`, `git rm --cached` (`-r` per le cartelle), commit sistemato con `--amend` → `d9080b0`, `git ls-files` = `.gitignore`, `a.py`.
- Pacchetto `ccref`: `pyproject.toml` (setuptools, `where = ["python"]`), venv `.venv`, `pip install -e '.[test]'` (pytest 9.2, NumPy 2.5), `.gitignore` aggiornato prima del primo `git add`.
- `LinearSystem` (dataclass frozen, controllo delle dimensioni in `__post_init__`), `cart_pole_upright`, `zoh` (Van Loan con `expm`, giusto al primo colpo), `dlqr`, `leso_gain` + `leso_gain_ackermann`. `env -u PYTHONPATH pytest -v`: 9 passed (zoh vs `cont2discrete` 1e-12, K vs test C++ 1e-10, residuo DARE < 1e-9, |λ| max < 1, LESO vs Ackermann 1e-10, limite T → 0 con rtol 1e-4).

**Concetti chiave**
- NumPy ↔ MATLAB: indici da 0, nelle slice l'inizio scende di 1 e la fine resta uguale (`1:2` → `0:2`); `@` = `*` di MATLAB, `*` = `.*`; `np.linalg.solve(A, b)` = `A\b`; elemento = `K[i, j]`. Una slice è una vista (`.copy()` per una copia); a sinistra dell'`=` scrive, a destra legge.
- `@dataclass` genera `__init__`, `__repr__`, `__eq__`; `__post_init__` gira dopo `__init__`. `frozen=True` vieta di riassegnare i campi, non di modificare il contenuto di un array. I tipi annotati non vengono controllati a run time.
- Van Loan: e^{[A B; 0 0]·Ts} = [Ad Bd; 0 I]. DARE: P = Q + AᵀPA − AᵀPB(R + BᵀPB)⁻¹BᵀPA, K = (R + BᵀPB)⁻¹BᵀPA. LESO per T → 0: L/T → [3ω₀, 3ω₀², ω₀³].
- `.gitignore` vale solo per i file non tracciati: un file già tracciato si toglie con `git rm --cached` (resta sul disco). `dir/` = solo cartelle, `/x` = solo nella radice.
- venv: su Ubuntu il Python di sistema è di apt (PEP 668), quindi `pip` solo nel venv. `source .venv/bin/activate` perché modifica la shell corrente. Con ROS attivo, `PYTHONPATH` fa caricare a pytest i plugin di ROS → `env -u PYTHONPATH pytest`.

**Da rivedere**

*Python*
- Indentazione: 4 spazi, mai tab (`TabError`); il corpo di `def`/`if` va più a destra della riga sopra. `~/.nanorc` con `tabstospaces`.
- `if …:` con i due punti; una funzione senza `return` restituisce `None`.
- Ogni funzione e ogni test usa solo le sue variabili (`Ad_ref`, `Bd`, `beta` non definiti) — copia-incolla dei nomi (quarta volta).
- I test vengono raccolti solo se il nome inizia con `test_`: controllare `collected N items`.
- `np.exp` per gli scalari, `scipy.linalg.expm` per le matrici.
- Residuo = lato destro − lato sinistro: segni come nella formula e `- P` finale.
- `K[0, j]`, non `K[[0][0]]`; meglio confrontare la matrice intera con `assert_allclose(K, K_ref, rtol=0, atol=…)`.
- `assert_allclose`: tolleranza = atol + rtol·|desired|; con i default, vicino a 0 vale 0 → sempre `rtol=0, atol=…`.
- `np.zeros((3, 3))` per una matrice; numeri decimali (`1.0`) per array `float`. Il meno copiato da un testo deve essere `-` (ASCII).
- `@dataclass` va importato: `from dataclasses import dataclass`.

*C++*
- Costruttore della base nella lista di inizializzazione: `: Gain{ k }, m_lim{ lim }`; `virtual` riguarda le chiamate, non la costruzione.
- Funzione non-`void`: ogni percorso finisce con `return` (seconda volta).
- `doubled(a);` butta via il risultato; `a` passato per valore non cambia (seconda volta).

*Shell*
- `grep -l` = nomi dei file; senza `-l` = righe.
- Un eseguibile si lancia con il suo percorso: `./nome` dalla cartella corrente, `~/control-core/build/test_leso` da altrove. `ls` guarda, `mv` sposta.

*Git*
- Range: `git log --oneline HEAD~3..HEAD` — il più recente a destra, tilde attaccata al nome, nessuna opzione.
- `git commit -m "…" FILE` committa solo FILE; senza percorso, tutto l'indice.
- `--amend` sostituisce l'ultimo commit (hash nuovo): solo se non pushato.

**Consolidati**: `grep PATTERN FILE | wc -l`, `log -S … --oneline -- percorso` (primo colpo, da confermare la prossima volta).

**Rimandato**
- Blocco 9: `tools/ref_dare.py` riscritto con `ccref` + `diff` con l'output vecchio: ven 27/11 mattina.
- learncpp 25.3, 25.4, 25.7 + interfaccia `Controller`: ven 27/11.

**Domani**: `ref_dare.py` con `ccref`, learncpp 25.3–25.7 + `Controller`, poi pybind11 (binding di `dlqr` testato con pytest contro `ccref.dlqr`).

## 2026-11-27 (ven) · S5

**Fatto**
- Ripasso a memoria: `fix27.cpp` (costruttore della base `: Offset{ c }`, `;` mancante, `return` finale trovati da solo; valore del `return` = `c()` con spiegazione) → `2.5 1 0`; `pred27.cpp` → `6 1 5 -1` (valori giusti, `true` invece di `1`; `r2` = optional vuoto, `std::nullopt`); `grep 'zoh(' … | wc -l` = 5, `grep -l 'import numpy' …/*.py | wc -l` = 4 (con `-r` superfluo); `~/control-core/build/test_dlqr` lanciato da `~/py-lab` al primo colpo (5 test); `git log HEAD~4..HEAD` (giusto, senza `--oneline`); `~/git-lab/amend-27`: `git add b.py` + `git commit --amend --no-edit` → `9706b7b` con 2 file (con indizi: prima pensato a editor e `reset`).
- learncpp 25.3, 25.4, 25.7 + 3 domande (corrette: meccanismo di `override`, motivo del distruttore virtuale, `Controller` per valore).
- `~/cpp-lab/controller-27`: interfaccia `Controller`, `PController`/`PIController` `final` con `override`, `runVirtual` e `runTemplate` → `0.666667 0.958434`, `1.01652` senza `reset()`, `0.958434` dopo `reset()`. Fallimenti apposta: tipo astratto (con `note` delle virtuali pure), `const` → `marked 'override', but does not override` + `PController` astratta a cascata, `cannot derive from 'final' base`.
- Pro Git 7.3 Cleaning your Working Directory + `~/git-lab/clean-27`: `-n` → `note.txt`; `-n -d` → `+ tmp/`; `-n -d -x` → `+ build/`, `mod.so`; `-f -d` → restano `a.py build mod.so`, `status` vuoto.
- Pulizia branch locali `gone` (verifica con `git log --oneline main | grep '<messaggio>'` → `cb8ceff`): cancellati con `-D` `docs/notes-22`, `feat/kalman`, `feat/leso-tests`, `test/lqr-nonlinear`. Branch `feat/pybind-dlqr` da `main`.
- `tools/ref_dare.py` con `ccref` (`zoh`, `cart_pole_upright`, `dlqr`): `diff` con l'output vecchio vuoto.
- pybind11 (Installing, First steps, Building with CMake, Eigen, Python types) + 3 domande (risposte date da Claude).
- Modulo `ccref._cc`: pybind11 3.1.0, Python 3.12.3 del venv; opzione `CONTROL_CORE_BUILD_PYTHON` (OFF di default, CI invariata), `.so` in `python/ccref/`, `*.so` in `.gitignore`. `dlqr_cart_pole(Ad, Bd, Q, R, max_iter=100000, tol=1e-12)` → `(ok, P, K)`; doc con forme `"[4, 4]"`, `"[4, 1]"`, `"[1, 1]"`.
- `tests_py/test_bind_dlqr.py`: `test_binding_matches_ccref` (K atol 1e-10 dopo `reshape(1, 4)`, P atol 1e-8), `test_wrong_shape_raises` (A 3×3 → `TypeError`), `test_not_converged` (`max_iter=10` → `ok` falso). `pytest`: 12 passed; `ctest`: 27/27.
- Fallimento apposta con `tol = 1e-2` di default: fallisce solo `test_binding_matches_ccref`, errore massimo su K = 4.1e-3 (relativo 4.9e-4).

**Concetti chiave**
- `override` = il compilatore verifica che la funzione sovrascriva una virtuale della base con la stessa firma (`const` compreso), altrimenti errore. Senza, nasce una funzione nuova in silenzio e tramite `Base&` parte quella della base. `final` sulla classe vieta di derivare, sul metodo vieta di sovrascrivere.
- Distruttore: `virtual ~Base() = default;` (o `{}`, non tutti e due). Senza `virtual`, `delete` tramite `Base*` / `unique_ptr<Base>` chiama solo `~Base()`: comportamento indefinito, la parte derivata non viene distrutta (leak dei suoi membri).
- Classe astratta = almeno una virtuale pura `= 0`; interface class = solo virtuali pure, nessun membro, distruttore virtuale. `Controller&` sì (si lega a un oggetto derivato esistente), `Controller` per valore no (non si istanzia).
- virtual = una sola funzione, `compute` scelta a run time (vtable). template = una copia per ogni tipo usato (qui 1: `runTemplate<PIController>`), scelta in compilazione.
- pybind11: il nome in `PYBIND11_MODULE(_cc, m)` genera `PyInit__cc` e deve coincidere con `pybind11_add_module(_cc …)`, che dà il nome al `.so`. NumPy → `const Eigen::Matrix<…, N, M>&` fissa: copia con controllo della forma (`TypeError`). I vettori Eigen tornano 1-D (`K.shape == (4,)`). Un template si espone solo istanziato (`dlqr<4, 1>`).
- `git clean`: `-n` prova a vuoto, `-f` cancella (obbligatorio), `-d` anche le cartelle non tracciate, `-x` anche gli ignorati. Tocca solo i file non tracciati: i file committati non vengono mai cancellati.
- `tol` sulla differenza tra due iterate di Riccati ≠ errore finale su K: con `tol = 1e-2`, K sbaglia di 4e-3.

**Da rivedere**

*C++*
- Funzione non-`void`: dopo una serie di `if` con `return` serve il `return` finale per il caso "nessun `if`" (quarta volta).
- Derivata: intestazione `class D final : public B`; ogni membro usato nel costruttore va dichiarato in `private` con `{}`.
- Più parametri = **un** costruttore `(kp, ki, Ts)` con `: m_kp{ kp }, m_ki{ ki }, m_Ts{ Ts }`; tre costruttori `(double)` hanno la stessa firma.
- Membro con valore iniziale fisso (`m_integral`): `double m_integral{};`, non va nel costruttore.
- Variabile locale: tipo + nome (`double e{ r - y };`).
- Una derivata che non fa override di tutte le virtuali pure resta astratta.
- `const` va dopo la lista dei parametri di un **metodo**; un costruttore non può essere `const` (`constructors may not be cv-qualified`).
- In una cascata di errori si corregge il **primo**.
- `'…'` = un carattere, `"…"` = stringa; un nome in un commento non è una variabile (`converged` → `ok`).
- Parametri della funzione al posto dei numeri scritti a mano (`maxIter`, `tol`), altrimenti `unused parameter`.
- `cout << bool` stampa `1`/`0`.

*pybind11 / CMake*
- `py::arg("Ad")`: il nome tra virgolette.
- `pybind11_add_module(_cc sorgente.cpp)`: prima il nome, poi i sorgenti; le parole dei commenti dello scheletro non vanno ricopiate.

*Python*
- `np.diag([1.0, 1.0, 10.0, 1.0])`: un solo array; `R = np.array([[0.1]])`, non una lista.
- Negazione: `not ok` (non `!`); `and`, `or`.
- `pytest.raises(TypeError)` nel `with`, la chiamata indentata dentro; non passare l'eccezione ad altre funzioni.
- Nomi uguali a quelli dichiarati (`K_ref`, non `Kref`): copia-incolla dei nomi (quinta volta).

*Shell*
- `grep -r` solo con una cartella; con un glob di file basta `grep -l`.

*Git*
- `--amend` prende l'**indice**: prima `git add`, poi `git commit --amend --no-edit` (tiene il messaggio). Solo se non è pushato.
- `git log --oneline` per una riga per commit.
- `git clean -d` = cartelle, `-x` = ignorati.
- Dopo ogni merge su GitHub: `git switch main`, `git pull`, `git branch -D <branch>`. Verifica con il messaggio: `git log --oneline main | grep '<messaggio>'`.

**Consolidati**: eseguibile lanciato con il percorso completo da un'altra cartella, `grep -l … | wc -l` dentro `$(…)`, sintassi del range `HEAD~4..HEAD`.

**Domani**: sabato, MPC lineare condensato in NumPy sul cart-pole + OSQP Python come riferimento.

## 2026-11-28 (sab) · S5

**Fatto**
- Ripasso a memoria: `fix28.cpp` (`const` mancante nella firma con `override`, `return u;` finale; trovati da solo) → `2 3 -3`; `pred28.cpp` previsione `2 10 20` / `1` giusta (spiegazione da correggere: riferimento, non puntatore; `f` virtuale segue l'oggetto); `echo "test Python: $(grep … | wc -l)"` = 12 (con `-r` superfluo); `grep -l 'np.linalg.solve' …/*.py | wc -l` = 2; `git log -S 'PYBIND11_MODULE' --oneline -- python/bindings/bind_dlqr.cpp` → `e395519` al primo colpo; `~/git-lab/amend-28`: `git add b.py` + `git commit --amend --no-edit` senza indizi (2 file, 1 commit); `git clean -n -d` (prima con un percorso per file).
- `main` aggiornato, `feat/pybind-dlqr` cancellato; branch `feat/mpc-ref`; `osqp` 1.1.3 nel venv e in `pyproject.toml`.
- Teoria: slide di Bemporad "Linear MPC" 36–41 (caso senza vincoli, forma condensata, QP) e 76–77 (MPC = LQR); OSQP Solver + interfaccia Python. 3 domande: 1 in parte giusta, 2 e 3 spiegate da Claude.
- `python/ccref/mpc.py`: `prediction_matrices`, `condensed_cost`, `mpc_unconstrained`, `mpc_box_osqp`.
- `tests_py/test_mpc.py`: predizione vs simulazione (1e-12), u₀ = −Kx₀ = 4.160979870360416 (1e-10), OSQP = senza vincoli con u_max = 10 (1e-6), u_max = 2: |U| ≤ 2 e u₀ = 2. 4 passed. Con u_max = 2 i primi 8 ingressi sono saturi, u₈ = 1.68797697.

**Concetti chiave**
- X = S_x x₀ + S_u U, S_x = [A; …; A^N], blocco (r, j) di S_u = A^{r−j}B per j ≤ r (0 sopra la diagonale). Q̄ = blkdiag(Q, …, Q, P), R̄ = blkdiag(R, …, R). H = 2(S_uᵀQ̄S_u + R̄), F = 2S_uᵀQ̄S_x, U* = −H⁻¹Fx₀.
- H dipende solo da A, B, Q, R, P, N ed è costante; nel ciclo cambia solo q = Fx(t): `setup` una volta, poi `update(q=…)` + `solve`. Warm start = OSQP parte dalla soluzione del passo prima. La `P` di OSQP è la nostra H, non il P della DARE.
- Con P = soluzione della DARE (x_NᵀPx_N = costo ottimo da N a ∞) la ricorsione di Riccati resta in P: u₀* = −Kx₀ per ogni N. x₀ᵀQx₀ è costante rispetto a U: cambia il valore del minimo, non il punto.
- OSQP: min ½zᵀPz + qᵀz, l ≤ Az ≤ u; P = solo triangolo superiore in CSC (`sparse.triu`); box su u con A = I. Precisione ~eps_abs/eps_rel, non di macchina: test con atol 1e-6. OSQP 1.x: `polishing` (non `polish`), `solve(raise_error=False)` + controllo di `res.info.status`.

**Da rivedere**

*Python / NumPy*
- Nel ciclo interno l'indice che cambia deve comparire nella slice: colonne di S_u con `j*nu:(j+1)*nu`, non `r` (altrimenti si scrive sempre il blocco diagonale).
- Funzioni di NumPy con il prefisso: `np.kron`, `np.linalg.matrix_power` (`NameError: name 'kron' is not defined`).
- Una funzione senza `return` restituisce `None` → `cannot unpack non-iterable NoneType object` (seconda volta; in C++: `return` finale, quinta volta).
- `np.diag([1.0, 1.0, 10.0, 1.0])`: decimali, altrimenti array di interi.
- Prima di lanciare pytest: `ls tests_py` per vedere che il file esiste (era stato chiuso senza salvarlo).
- Un test verde va controllato: il test deve contenere l'`assert`, non solo il commento.

*C++*
- Il `const` dopo le parentesi fa parte della firma: senza, `override` non trova la funzione.
- Tramite `Base&`: funzione virtuale → tipo dell'oggetto; non virtuale → tipo del riferimento (`b.g()` = 10, `d.g()` = 20). `b` è un riferimento, non un puntatore.

*Shell*
- `grep -r` solo con una cartella; con `*.py` basta `grep` / `grep -l` (seconda volta).
- Dentro le virgolette anche un a capo viene stampato.
- `python: command not found` = venv non attivo: `source .venv/bin/activate` in ogni terminale nuovo.

*Git*
- `git clean -n -d` senza percorsi considera tutti i file non tracciati; un percorso limita la pulizia.
- Dopo `git branch -D` il branch nuovo va creato: `git switch -c NOME`, poi `git branch` per verificare.

**Consolidati**: `log -S … --oneline -- percorso` (secondo primo colpo), `--amend` partendo dall'indice, `grep -l … | wc -l`.

**Rimandato**
- `simulate_mpc_box` (ciclo chiuso con `update(q=…)`, 250 passi, ‖x‖ ≈ 7.49e-3) + `test_closed_loop_box`: lun 30.
- Fallimento apposta senza P terminale (u₀ ≈ 1.977 invece di 4.161): lun 30.

**Domani**: lunedì 30 (3 h): ciclo chiuso e fallimento apposta, poi teoria MPC sparso vs condensato e API C di OSQP.

## 2026-11-30 (lun) · S6 (recupero S5)

**Fatto**
- Ripasso a memoria: `fix30.cpp` (`const` mancante con `override`, `;` dopo `m_umax{}`, `return u;` finale) → `2 -2 1.5`; `pred30.py` (vista: `[1. 9. 2. 2.]`; `kron` → `[[2. 0.] [0. 2.]]`); `grep 'def test_' tests_py/*.py | wc -l` = 16; `grep -l 'import osqp' python/ccref/*.py` (con indizio: un solo comando, senza `wc`); `git log -S 'raise_error' --oneline -- python/ccref/mpc.py` → `a8d3771`; `~/git-lab/cached-30`: `echo "build/" > .gitignore` + `git rm -r --cached build` + commit (comandi dati da Claude) → `ls-files` = `.gitignore`, `a.py`, `out.o` ancora sul disco.
- `main` aggiornato al README modificato dal sito (`2a845e1`), `feat/mpc-ref` cancellato, branch `feat/mpc-closed-loop`.
- `simulate_mpc_box`: `setup` una volta, `update(q=F @ x)` a ogni passo, u₀ applicato e resto scartato. `test_closed_loop_box` (250 passi): forma (251, 4), |U| ≤ 2, U[0] = 2, ‖x₂₅₀‖ = 7.49e-3, 8 ingressi saturi.
- Fallimento apposta con Q come costo terminale: u₀ = 1.977042 invece di 4.16098 (scarto 2.18), fallisce solo `test_unconstrained_first_input_is_lqr`.
- OSQP *Examples → MPC*: costruzione di P_qp, q, Ax, Bu, Aeq, Aineq spiegata da Claude con N = 2; 3 domande (risposte date da Claude).
- `mpc_box_osqp_sparse` = condensato entro 2.5e-9 (`test_sparse_matches_condensed`), U₈ = 1.68797698. `pytest`: 6 passed in `test_mpc.py`.

**Concetti chiave**
- Orizzonte mobile: a ogni passo si risolve il QP, si applica solo u₀ e si scarta il resto. Condensato: H fissa, cambia solo q = F x(t) → `setup` una volta, `update(q=…)`.
- Sparso: z = [x₀…x_N; u₀…u_{N−1}] (104 variabili con N = 20), P_qp = 2·blkdiag(Q, …, Q, P, R, …, R), q = 0. Dinamica come uguaglianze: −x₀ = −x̄₀ e A xₖ − xₖ₊₁ + B uₖ = 0 (l = u). A_eq = [kron(I_{N+1}, −I) + kron(I_{N+1}^{(−1)}, A), kron([0; I_N], B)]. Nel ciclo cambiano solo `l[:nx]` = `u[:nx]` = −x, non q.
- Condensato: gli stati sono eliminati a mano (X = S_x x₀ + S_u U), quindi x₀ entra nel costo come termine lineare q = F x₀. Sparso: gli stati sono variabili, x₀ entra nei vincoli.
- Crescita con N: condensato H densa, Nnᵤ(Nnᵤ + 1)/2 non-zeri (210 → 820 da N = 20 a 40), fattorizzazione ∝ (Nnᵤ)³. Sparso: P_qp 5N + 10 (110 → 210), A_qp 20N + 4 (404 → 804), lineari.
- Senza P terminale = DARE il costo è troncato a N passi e u₀ ≠ −Kx₀.
- `.gitignore` non tocca i file già tracciati: `git rm -r --cached build` li toglie dall'indice e li lascia sul disco.

**Da rivedere**

*Python / NumPy*
- `np.zeros(n)` = vettore, `np.zeros((n, m))` = matrice; somma delle lunghezze per un vettore concatenato.
- Tupla di un elemento: `(20,)`; `(20)` è il numero 20.
- `.shape` è un attributo, senza `()` (`'tuple' object is not callable`).
- `==` confronta, `=` assegna (`SyntaxError` dentro `assert`).
- Norma: `np.linalg.norm(v)`; gli array non hanno `.norm()`.
- Array 1-D: un solo indice (`res.x[0]`, slice `res.x[i:]`); `res.x[0, 1]` → `IndexError`.
- I metodi che modificano sul posto (`prob.update`) restituiscono `None`: niente `prob = …`.
- Prefissi: matrici sparse con `sparse.` (`sparse.kron`, `sparse.eye`, `sparse.block_diag`), vettori con `np.` (`np.hstack`, `np.ones`); `sparse.hstack` su vettori dà una matrice 1×n.
- `for …:` con i due punti (seconda volta); `return` finale (terza volta in Python).
- Copiando da un'altra funzione si porta dietro codice e nomi che lì non esistono (ciclo, `F`, `U`, `X`): copia-incolla dei nomi (sesta volta).
- Indentazione: 4 spazi per livello, anche sotto `if` prima di `raise`.

*C++*
- `const` dopo le parentesi fa parte della firma: senza, `override` non trova la funzione e la derivata resta astratta.
- `;` dopo un membro con `{}`: l'errore compare sulla riga dopo.

*Shell*
- Contare = `grep … | wc -l`; elencare i file = solo `grep -l` (un comando).
- Chiudere il terminale non perde file né stato di Git; si rifanno solo `cd` e `source .venv/bin/activate`.

*Git*
- `.gitignore` + `git rm -r --cached DIR` per smettere di tracciare una cartella già committata.
- Dopo una modifica dal sito: `git switch main`, `git pull`, poi `git switch -c` per il branch nuovo.

**Domani**: martedì 1/12, OSQP C da sorgente con CMake, MPC condensato in C++ in control-core (Eigen, nessuna allocazione nel loop) con test contro `ccref`, benchmark condensato vs sparso.

## 2026-12-01 (mar) · S6 (recupero S5)

Giornata corta (inizio a mezzogiorno): box QP su OSQP in C++ spostato a mercoledì 2/12.

**Fatto**
- Ripasso a memoria: `pred01.cpp` → `20 6` / `1 -1 0` (previsto `1` per `has_value()` dell'optional vuoto); spiegazione di `std::nullopt` (detto "class function template" e "situazioni che i puntatori non gestiscono", corretta). `pred01.py`: `(3, 1)` invece di `(3,)`, il resto giusto; `'tuple' object is not callable` proposto con `s.shape` (è `a.shape()`). Shell: `grep -r -l` sulle cartelle prende anche i `.pyc` di `__pycache__`; contare con `grep … | wc -l` = 6 dopo `grep -l … | wc -l` = 1. `~/git-lab/cached-01`: `.gitignore` con `*.so` + `git rm --cached` + commit, al primo colpo. Flusso reale: `git pull` lanciato in `cached-01` (nessun remoto), `git log` senza `main`, `feat/mpc-closed-loop` già cancellato, `switch -c feat/mpc-cpp` ok.
- Teoria: OSQP C interface, sorgenti, CSC (Wikipedia), learncpp 15.4 + 4 domande: `p` del CSC capito dopo l'esempio 3×3 (esercizio [0 5; 6 7] giusto al primo colpo), triangolo superiore e `&solver` spiegati da Claude, distruttore giusto (mancava "alla `}`").
- OSQP v1.0.0 da sorgente in `~/osqp`, installato in `/usr/local`. In v1.0.0 la funzione è `OSQPCscMatrix_set_data` (non `csc_set_data`, errore del piano), trovata con `grep` sull'header. `~/cpp-lab/osqp-01/demo.cpp`: con `Pp = {0, 2, 3}` → `0.667 0.333 maximum iterations reached`; con `Pp = {0, 1, 3}` → `0.301376 0.698396 solved` (eps 1e-3), `0.3 0.7` con eps 1e-9.
- Pro Git 3.6 Rebasing + 3 domande (1 e 2 giuste; 3: `branch -d` confuso con `switch -d`). `~/git-lab/rebase-01` al primo colpo: `feature work` da `b6b89fc` a `8f15807`, merge fast-forward, storia lineare.
- `include/control_core/mpc_condensed.h`: `CondensedMpc<Nx, Nu, N>` (S_x, S_u, Q̄, R̄ locali nel costruttore; `m_H`, `m_F`; `unconstrained` con `ldlt`). `tests/test_mpc_condensed.cpp`: U(0) = 4.1609798703603058 = −(Kx₀)(0) (Python 4.160979870360416, tol 1e-9), H simmetrica. `ctest`: 29/29. Fallimento apposta con Q terminale: U(0) = 1.9770416724762487 (come Python), fallisce solo `UnconstrainedFirstInputIsLqr`.

**Concetti chiave**
- CSC m×n: `x` = non-zeri in fila colonna per colonna (come `nonzeros(M)` in MATLAB), `i` = riga di ognuno, `p[j]` = posizione in `x` dove inizia la colonna j; `p[0] = 0`, `p[n] = nnz` (n+1 elementi), non-zeri della colonna j = `p[j+1] − p[j]`. A OSQP si passa triu(P) perché P è simmetrica.
- MPC condensato: blocco riga r ↔ x_{r+1}, blocco colonna j ↔ u_j. S_x(0) = A, S_x(r) = A·S_x(r−1); S_u(r, r) = B, S_u(r, j) = A·S_u(r−1, j) per j < r, 0 sopra la diagonale. Q̄ = blkdiag(Q, …, Q, P), R̄ = blkdiag(R, …, R), H = 2(S_uᵀQ̄S_u + R̄), F = 2S_uᵀQ̄S_x, U* = −H⁻¹Fx₀. H non dipende da x₀.
- API C: `osqp_setup(&solver, …)` riceve l'indirizzo del puntatore perché deve scrivere nella **mia** variabile (per valore cambierebbe una copia), non per il costo. Distruttore = automatico alla `}` (anche con `return` anticipato) → posto giusto per `osqp_cleanup` (RAII).
- OSQP si ferma a `eps_abs`/`eps_rel` (default 1e-3): `solved` non vuol dire precisione di macchina. `maximum iterations reached` con dati sbagliati = controllare prima il CSC.
- Rebase = ricrea i commit sopra una base nuova: l'hash cambia perché dipende anche dal genitore. Mai rebase di commit già condivisi. Dopo il rebase `main` è antenato di `feature` → merge fast-forward, nessun commit di merge.

**Da rivedere**

*C++ / Eigen*
- In un `if`, `==` confronta, `=` assegna (`if (r = 0)`: ciclo infinito + `suggest parentheses`).
- Due casi alternativi: `if { … } else { … }`; senza `else` la seconda riga gira sempre (blocco r − 1 con r = 0).
- Le istruzioni stanno nel corpo di una funzione o di un costruttore, mai direttamente nel namespace.
- Una variabile del `for(int r…)` esiste solo dentro quel `for`.
- Metodo `H()` ≠ membro `m_H`: nel costruttore si assegna il membro.
- Membro `const` = solo lista di inizializzazione; se calcolato nel corpo del costruttore non può essere `const`.
- Stato = colonna `<Nx, 1>`, guadagno = riga `<Nu, Nx>`; copiando una dichiarazione controllare le dimensioni del tipo (`x0` e `U` dichiarati 1×4).
- Errori Eigen: cercare `required from here` sul proprio file; il nome dell'assert (`MIXED_…_SIZES`, `INVALID_…_PRODUCT`) dice cosa, `Dst`/`Src` con quali dimensioni.
- I valori di riferimento valgono solo con lo stesso setup (θ₀ = 0.1, non 1.0).
- `std::optional`: `value_or(x)` restituisce x se vuoto ⇔ `has_value()` = `false` → `cout` stampa `0`.
- `;` dopo una dichiarazione (`mpc(…)`): l'errore compare sulla riga dopo.

*CSC*
- `Pp` si calcola sulla matrice passata davvero (triu(P)), non su P intera.

*Python / NumPy*
- `np.zeros(n)` → forma `(n,)` (1-D, a differenza di MATLAB); `(n, 1)` è una matrice colonna.
- Attributo (`.shape`) senza `()`, metodo con `()`; "not callable" = `()` dopo qualcosa che non è una funzione.

*Shell*
- Contare righe = `grep … | wc -l` (senza `-l`); file = `grep -l`. `-r` solo con una cartella; con `__pycache__` meglio il glob `*.py` (quarta volta).
- `nano` non crea le cartelle: prima `mkdir -p` e `cd`.

*Git*
- Guardare nel prompt in che repo sono prima di `git pull` (`~/git-lab` = solo locale, nessun remoto).
- Verificare un commit in main: `git log --oneline main | grep '…'`, con `main`.
- `switch -d` = detach; `branch -d` / `-D` = cancella (`-D` forza). Dopo "Rebase and merge" gli hash in main sono nuovi → `-d` dice `not fully merged` → verifica con il messaggio e `-D`.

**Consolidati**: `rm --cached` con `.gitignore`, rebase + fast-forward.

**Domani**: mercoledì 2/12, `BoxQpOsqp<Nz>` (CSC di triu(H) e di I, `osqp_cleanup` nel distruttore, opzione CMake `CONTROL_CORE_WITH_OSQP`) con test u_max = 10 → senza vincoli, u_max = 2 → U(0) = 2, U(8) = 1.68797697; poi ciclo chiuso senza allocazioni e benchmark.

## 2026-12-02 (mer) · S6 (recupero S5)

**Fatto**
- Extra sera 1/12: branch `feat/mpc-osqp`, primo ciclo CSC di triu(H) in `mpc_osqp.h`.
- Ripasso a memoria: rifatto per sbaglio `fix28.cpp` (`fix02.cpp` saltato); `pred02.cpp` → `4 -1` / `1 0` giusto (`4.0` invece di `4`: solo formato); `pred02.py` giusto (`(3,)`, `(3, 1)`; virgola in più nel `print`); `grep 'TEST(' tests/*.cpp | wc -l` = 29; `grep -r -l 'osqp' python/ccref/*.py` (`-r` superfluo); `git switch main | git log -S 'condensed'` (10 righe) → `git log --oneline main | grep 'condensed'` = 5 dopo la spiegazione; `rebase-01`: `git switch -d HEAD~1` (con indizio), `git rm` proposto per un branch → `git branch -d feature` (`was 8f15807`).
- learncpp 14.14 (copy constructor, `= delete`) + 16.2 (`v(n)` vs `v{n}`) + 3 domande: 1 a metà (doppio `osqp_cleanup` spiegato da Claude), 2 giusta (mancava "1 elemento che vale 10"), 3 spiegata da Claude.
- `feat/mpc-osqp` era già allo stesso commit di `main` (`9303e2c`): rebase non necessario.
- `include/control_core/mpc_osqp.h`: `BoxQpOsqp<Nz>` con CSC di triu(H) e di I e q, l, u locali al costruttore; `m_flag = osqp_setup(&m_solver, …)` una volta; `solve(q)` = `osqp_update_data_vec` + `osqp_solve` + controllo `status_val`; `solution()`; `osqp_cleanup` nel distruttore; copia e assegnazione `= delete`. File riordinato da Claude dopo gli errori di struttura.
- CMake: opzione `CONTROL_CORE_WITH_OSQP` (OFF), `osqp::osqpstatic`, build in `build-osqp/` (`build-*/` in `.gitignore`).
- `tests/test_mpc_osqp.cpp`: u_max = 10 → uguale a `unconstrained` entro 1e-6; u_max = 2 → z(0) = 2, z(8) = 1.68797697; `ClosedLoopBox` (250 passi): u₀ = 2, 8 saturi, ‖x₂₅₀‖ = 7.490646654e-3 come `ccref`. `ctest`: 32/32. Fallimento apposta con u_max = 1.5: u₀ = 1.4999999999, n_sat = 0 (soglia fissa 2), ‖x₂₅₀‖ = 1.09e-2.
- Pro Git 7.5 Searching + 3 domande (1 in parte, 2 vaga, 3 quasi giusta). `git grep -n ldlt` (trova anche `NOTES.md`), `git grep -l OSQP` attuale vs `HEAD~5`, `-S 'ldlt'` = `-G 'ldlt'` (8 commit: `ldlt` sempre aggiunto). `git log -L :unconstrained:…` → `no match`.
- learncpp 18.4 (`Timer`, `steady_clock`) + 3 domande (1 in parte, 2 sbagliata, 3 giusta).
- Benchmark, 250 passi: C++ (solo `solve`) N = 20 media 18.9 µs / max 47.9 µs, N = 30 35.4 / 102.5 µs; Python (passo intero) N = 20 41.0 µs, N = 30 58.2 µs.

**Concetti chiave**
- QP del passo k: min ½UᵀHU + qₖᵀU, qₖ = F xₖ, −u_max ≤ U ≤ u_max; uₖ = U*(0), xₖ₊₁ = A_d xₖ + B_d uₖ. Con u_max grande il vincolo non è attivo → U* = −H⁻¹F xₖ.
- `osqp_setup` alloca, copia i dati e fattorizza la KKT → una volta nel costruttore; nel ciclo solo `osqp_update_data_vec` (q) + `osqp_solve`, warm start dalla soluzione salvata nel solver; `osqp_cleanup` una volta nel distruttore. Cleanup dopo ogni `solve` → puntatore pendente; setup a ogni passo → rifattorizzazione e niente warm start.
- CSC di triu(H) densa: per la colonna j le righe 0…j → nnz = Nz(Nz+1)/2 (210 con Nz = 20, 465 con 30); identità: x = 1, i[j] = j, p[j] = j, p[Nz] = Nz.
- Classe che possiede un puntatore liberato nel distruttore: copia `= delete`, altrimenti due oggetti con lo stesso indirizzo → doppio free.
- Eigen fisso sullo stack, limite 128 KB: Q̄ con N = 40 (160×160 double = 204 800 B) non compila; N = 30 (115 200 B) sì.

**Da rivedere**

*C++ / Eigen*
- Firma con corpo senza `;`; le istruzioni solo dentro una funzione, mai nel corpo della classe; ogni funzione chiusa dalla sua `}` prima della successiva.
- Un membro si dichiara solo in `private`; scrivere il tipo davanti nel costruttore (`OSQPSolver* m_solver{…}`) crea una locale che lo nasconde.
- Copiando da una demo controllare ogni numero (dimensioni, nnz, m, n) e cosa va nel costruttore e cosa in `solve`.
- Costanti senza virgolette: `OSQP_SOLVED`, non `"OSQP_SOLVED"`.
- Salvare il valore restituito da `osqp_setup` (`m_flag`).
- q, l, u per OSQP = vettori di lunghezza Nz, non scalari.
- `std::vector<T> v(n)` = n elementi; `v{n}` = 1 elemento che vale n.
- Variabile nuova = tipo alla prima assegnazione (`double u{ … }`, due volte oggi).
- `ASSERT_*` / `EXPECT_*` solo nei test; in un programma `if` + messaggio + `return`.
- `unused variable` con `-Werror` = manca il controllo che avevo in mente.
- Dentro un template su N tutte le dimensioni dell'orizzonte con `N` (`BoxQpOsqp<20>` in `bench<N>` → `MIXED_SIZES` con N = 30).
- `double` → `EXPECT_NEAR` con tolleranza; interi → `EXPECT_EQ`.
- s → µs: × 1e6; la media si divide per il numero di campioni, il massimo no (massimo ≥ media).
- `std::cout` stampa `4`, non `4.0`.
- `Timer::elapsed()` = secondi dall'ultimo `reset()` (tempo di esecuzione, non di compilazione); `steady_clock` è monotono, `system_clock` si può spostare.

*Python*
- `print(a, b)` separa con uno spazio, non con una virgola.
- `*` nel titolo di nano = file non salvato.

*Shell*
- `grep -r` solo con una cartella; con `*.py` basta `grep` / `grep -l` (quinta volta).
- `|` passa il testo da un comando all'altro, non li mette in fila: due comandi vanno su due righe.

*Git*
- Titoli dei commit: `git log --oneline main | grep '…'`; `-S` cerca nel codice.
- `git rm` = file; `git branch -d` = branch.
- `git grep` = file tracciati, anche in un commit (`git grep X HEAD~5`); non vede non tracciati e ignorati.
- `-S` = numero di occorrenze cambiato; `-G` = riga del diff che corrisponde alla regex.
- `-L :nome:file` solo per funzioni non rientrate; per i metodi `-L '/regex/,+N:file'`. Percorso completo con estensione.

**Rimandato**
- `fix02.cpp`; benchmark condensato vs sparso; OSQP nella CI (la CI compila con l'opzione OFF).

**Domani**: giovedì 3/12, CI con ASan/UBSan e clang-format, OSQP nella CI, release control-core v0.1.0; poi ROS 2 (pagina Concepts di Jazzy).

## 2026-12-03 (gio) · S6 (recupero S5)

**Fatto**
- Ripasso a memoria: `fix03.cpp` (`Buffer b{ 5 }` creduto sbagliato; prima correzione `: m_data{n}` → `1`, poi `(5)` cambiato in `main`, infine `: m_data(n)` → `5`; uscita originale `0` spiegata da Claude); `pred03.py` giusto; `grep 'TEST' tests/test_mpc_*.cpp | wc -l` = 5; `grep -r -l 'osqp' python/ccref/*.py` (`-r` superfluo, sesta volta); `~/git-lab/tag-03`: tag annotato al primo colpo (`cat-file -t` → `tag`); `git log -L` con `-G`, `:solve:`, `+N`, senza `/…/` → `'/bool solve(/,+5:…'` → `a3f90ef`.
- Teoria sanitizer (ASan, UBSan) + 3 domande (ASan giusta; UBSan "tutti gli UB" e indici di array corretti; `-g` spiegato da Claude; `-fno-sanitize-recover` trovato con aiuto). `~/cpp-lab/asan-01`: senza sanitizer `2` / `-2147483648`, nessun errore; ASan → `heap-buffer-overflow` riga 8, exit 1 (correzione proposta prima sul `print`, poi `i < 3`); UBSan → `signed integer overflow`, exit 0; con `-fno-sanitize-recover=all` exit 1. Heap vs stack spiegato da Claude.
- Teoria clang-format (risposte con aiuto) + `~/cpp-lab/fmt-01`.
- Pro Git 2.6 + GitHub Releases: domanda 1 giusta, 2 in parte, 3 spiegata. `tag-03`: `v0.0.2`, `tag -n`, `tag -d v0.0.1` (`was 528288b` = oggetto tag, non commit).
- CMake `CONTROL_CORE_SANITIZE` (`add_compile_options` / `add_link_options`): `build-asan/` Debug + OSQP 32/32. Benchmark con ASan quasi uguale (N = 20: 21.5 / 46.2 µs) perché OSQP non è instrumentato. Fallimento apposta in `test_smoke` → `heap-buffer-overflow` a `test_smoke.cpp:8`, `0 bytes after 12-byte region`; riga vuota rimasta → `git restore`.
- CI (PR #43): OSQP v1.0.0 da sorgente nel job `build` (mancava `-` in `-DCONTROL_CORE_WITH_OSQP`), job `sanitize`; 4 check verdi (push + pull_request).
- clang-format: `.clang-format` (LLVM, 4 spazi, Allman), `clang-format -i` su 20 file (+406/−441), 32/32 invariati, commit `style:` separato, job `format`. Main a `bc655bb`.
- Release `v0.1.0`: tag annotato + GitHub Release (note scritte da Claude), etichetta None, Latest.
- ROS 2 Basic concepts (nodi, topic, servizi, parametri, CLI): 3 domande giuste; `talker`, `ros2 node list`, `topic list -t`, `topic info`, `topic hz` ≈ 1 Hz.

**Concetti chiave**
- ASan controlla gli accessi alla memoria (heap/stack overflow, use-after-free, leak). UBSan controlla operazioni non definite (overflow di interi con segno, divisione intera per zero, shift). Tutti e due vedono solo il codice **eseguito** e **compilato con le loro flag** (OSQP in `/usr/local` no).
- UBSan di default segnala e continua con exit 0 → in CI `-fno-sanitize-recover=all`. `-g` = `file:riga` nel report, `-fno-omit-frame-pointer` = stack trace completo.
- Stack = variabili locali di dimensione nota al compilatore, liberate alla `}`. Heap = memoria chiesta a runtime (`std::vector`, `MatrixXd`, `osqp_setup`). L'oggetto `v` sta sullo stack, i suoi elementi sullo heap → `heap-buffer-overflow`.
- `add_compile_options` vale per i target creati **dopo** → prima di `include(CTest)` e di GoogleTest. clang-format: `--dry-run --Werror` = controllo (exit ≠ 0), `-i` = correzione; `.clang-format` cercato risalendo dalle cartelle del file.
- Tag annotato = oggetto con autore, data e messaggio, per le versioni pubbliche; leggero = segnalibro. `git push` non invia i tag → `git push origin v0.1.0`. Release = pagina di GitHub attaccata a un tag (note + archivi), non viaggia con `clone`. ROS 2: topic = flusso pub/sub anonimo molti-a-molti (segnale Simulink); servizio = richiesta/risposta (chiamata di funzione, mai nel loop veloce); parametro = del nodo, vive quanto il nodo.

**Da rivedere**

*C++*
- Dopo il nome di una **mia classe**, `{ }` chiama il costruttore (`Buffer b{ 5 }` è giusto). Dopo `std::vector`, `{ n }` = lista di 1 valore, `(n)` = n elementi. Va corretto dove si costruisce il **vettore**, nella lista di inizializzazione.
- Tipo davanti a un nome di membro nel costruttore = variabile locale che lo nasconde.
- n elementi → indici 0…n−1 → `i < n`, mai `i <= n`.
- Un errore di memoria lo segnala ASan da solo: nei test di crash non servono `EXPECT_*`.

*Shell*
- `grep -r` solo con una **cartella**; con `*.py` la shell ha già espanso i file → `grep -l` (sesta volta).
- Pattern preciso: `'TEST('`, non `'TEST'`.

*Git*
- `-L` segue righe di un file, `-G` cerca nel diff di tutto il repo. Regex tra barre: `git log -L '/regex/,+5:percorso/file.h' --oneline`; `N` nei comandi è un segnaposto.
- `git diff` deve essere vuoto dopo una prova: anche una riga vuota conta → `git restore FILE`.

*CMake / CI*
- Le opzioni hanno il trattino: `-DNOME=ON`, non `DNOME=ON`.
- YAML: solo spazi, job allo stesso livello di `build:`; il check obbligatorio si chiama `build`, non rinominarlo.
- Benchmark mai con i sanitizer né in Debug.

**Consolidati**: tag annotato, forme NumPy (`a[0]` → `(3,)`).

**Rimandati a sabato 5/12**: `fix02.cpp`, benchmark condensato vs sparso, clang-tidy.

**Domani**: venerdì 4/12, ROS 2 client libraries: workspace `colcon`, pacchetto `ament_python`, publisher/subscriber in rclpy dal tutorial Jazzy; poi lo stesso in rclcpp.


## 2026-12-04 (ven) · P2a – ROS 2 programmazione

Giornata corta (inizio alle 11:30, piano corretto): niente ripasso completo, niente Git nuovo.

**Fatto**
- Ripasso: solo `--amend` in `~/git-lab/tag-03` (riga aggiunta a un file tracciato, stesso messaggio, hash nuovo).
- Teoria ROS 2 Jazzy: *About client libraries*, *Using colcon*, *Creating a workspace*, *Creating a package* + 3 domande (1: `source` nella shell corrente giusto, underlay/overlay spiegati da Claude; 2: file dei pacchetti spiegati da Claude; 3: `rcl` giusto, "Python convertito in C" corretto). Letto per sbaglio prima il tutorial pub/sub C++.
- Workspace `~/ros2_ws`, pacchetto `cartpole_py` (`ament_python`, `rclpy`, `std_msgs`) in `src/cartpole-ros2`. Comando di `ros2 pkg create` del piano sbagliato (nome dopo `--dependencies`).
- `fake_plant`: `[0, 0, θ, θ̇]` su `/cart_pole/state` (`Float64MultiArray`) a 100 Hz, θ = 0.1 sin(πt). `state_monitor`: θ in gradi a 1 Hz (`throttle_duration_sec`), WARN oltre 5°. Verifiche: `topic hz` ≈ 100 Hz, `echo --once`, WARN, `rqt_graph` `/fake_plant` → `/cart_pole/state` → `/state_monitor`.
- learncpp 22.6 (`std::shared_ptr`), 20.1 (`std::function`), 20.2 (stack e heap) + 3 domande (1 giusta e completa, 2 a metà, 3 spiegata da Claude).
- `~/cpp-lab/sp-04/sp04.cpp`: `FakeTopic` con `subscribe`/`publish` e lambda `[log1]` → `1 2 1 2`, `x = 1.5`, `x = 2.5`, `2`. Previsione 4 sbagliata (1, "per valore = nessuna copia"), le altre giuste.
- Repo locale `~/ros2_ws/src/cartpole-ros2` (`main`): primo commit con 3 `__pycache__/*.pyc` dentro → `.gitignore` con `__pycache__/` + `git rm -r --cached` + `--amend --no-edit` → `3773031`, 12 file.

**Concetti chiave**
- Underlay = `/opt/ros/jazzy`, overlay = `~/ros2_ws/install` (i miei pacchetti, prioritari): `source install/setup.bash` in ogni terminale nuovo e dopo un build che aggiunge pacchetti. colcon dalla radice del workspace, venv disattivato.
- `package.xml` sempre (nome, dipendenze); `setup.py` (Python, `console_scripts` = comandi di `ros2 run`) o `CMakeLists.txt` (C++). `setup.py` lo esegue colcon, non io. `--symlink-install`: `.py` senza rebuild, `setup.py` con rebuild.
- rclpy e rclcpp chiamano `rcl` (C) tramite binding; i tipi `.msg` generano codice per ogni linguaggio e DDS li serializza uguali → Python e C++ sullo stesso topic. Processi diversi si scambiano solo messaggi, non oggetti.
- `shared_ptr`: le copie condividono un contatore, oggetto distrutto a `use_count` = 0; `make_shared` evita due contatori sullo stesso puntatore. Nodo rclcpp = `SharedPtr` perché `main` ed executor lo possiedono insieme.
- `std::function` contiene qualsiasi chiamabile con la firma giusta, anche lambda con catture; puntatore a funzione no. Cattura per valore di uno `shared_ptr` = copia = `use_count` + 1, e la lambda salvata tiene vivo l'oggetto.

**Da rivedere**

*ROS 2 / Python*
- `ros2 pkg create NOME …`: opzione con `[X ...]` (`--dependencies`) prende tutte le parole dopo → nome del pacchetto prima.
- `colcon` da solo = manca il verbo (`build`, `test`).
- Copiando dal tutorial: cambiare nome del topic, tipo e contenuto del messaggio (`'topic'`, stringa formattata in `Float64MultiArray.data`): copia-incolla dei nomi (settima volta).
- `math.sin`, `math.cos`, `math.pi`: in Python servono il modulo davanti.
- Indice dallo stato `[p, ṗ, θ, θ̇]`: θ = `data[2]`, non `data[0]`.
- Elementi di una lista con la virgola: due stringhe senza virgola diventano una sola → "`setup()` was never called".
- `def main` e `if __name__` alla colonna 0, fuori dalla classe.

*C++*
- Assegnazione: destinazione a sinistra (`m_cb = cb`, non `cb = m_cb`).
- Chiamare la callback = nome della variabile (`m_cb(x)`); chiamare il metodo in cui sono (`publish(x)`) = ricorsione infinita.
- Variabile dichiarata in `{ }` non esiste dopo la `}` (`log2`).
- Lambda: `[cattura](parametri) { corpo }`, senza virgole; `;` dopo `subscribe(…)`.
- Nome di tipo ≠ oggetto: `log1->count`, non `Logger.count`. `.` per i metodi dello `shared_ptr` (`use_count()`), `->` per i membri dell'oggetto.
- Cattura per valore di uno `shared_ptr` = copia (+1), per riferimento = nessuna copia.

*Git*
- Togliere dall'indice e tenere sul disco = `git rm -r --cached CARTELLA`; `git clean -n` / `-f` = cancella dal disco i non tracciati (proposto `git commit -n -f`).
- Pacchetto Python con `--symlink-install`: `__pycache__/` nel `.gitignore` prima del primo commit; controllare `git status` prima di committare.

**Consolidati**: `--amend --no-edit` partendo dall'indice.

**Domani**: sabato 5/12, rimandati (`fix02.cpp`, benchmark condensato vs sparso in C++, clang-tidy) + servizio e client in rclpy, parametri nel codice di `fake_plant`.


## 2026-12-05 (sab) · P2a – ROS 2 programmazione (recupero)

**Fatto**
- Ripasso a memoria: `fix02.cpp` → uscita `4` con warning `unused variable 'm_size'`; `m_size` locale corretto dopo il warning (`m_size = n;`), `m_data{ n }` e `i <= m_size` corretti con spiegazione; prima `12` uscito per caso (UB), poi verificato con ASan. Previsione `use_count`: `2` giusto con indizio, `4` giusto, `g()` previsto `4` invece di `3`. `grep -l 'Eigen::Matrix' include/control_core/*.h | wc -l` = 8 al primo colpo, senza `-r`. `git log -L '/cartPoleLinearUpright/,+4:include/control_core/cart_pole.h' --oneline` → `91462fd`, `e1d7e39` al primo colpo. `git clean -d -n` giusto; `git rm --cached build-tidy/` senza `-r`.
- clang-tidy: teoria (domanda 1 in parte, 2 e 3 spiegate da Claude). `.clang-tidy` (bugprone, performance, modernize-use-override, braces, senza easily-swappable-parameters; `HeaderFilterRegex` su `include/control_core/`), `build-tidy/` con `CMAKE_EXPORT_COMPILE_COMMANDS`. 7 warning: 3 braces in `mpc_osqp.h` corretti (32/32); 3 braces in test e bench lasciati; `bugprone-unchecked-optional-access` in `test_leso.cpp:128` falso positivo (`ASSERT_TRUE` alla riga prima). `CMakelists.txt` creato per sbaglio e cancellato.
- Recap MPC scritto da Claude: idea dell'orizzonte recedente, derivazione della condensata (predizione, costo, H, F, soluzione libera = LQR con P = DARE, KKT con i vincoli), formulazione sparsa (vincoli di uguaglianza, Kronecker, costati → Riccati), condizionamento.
- Autovalori di A_d: |λ| = 1, 1, 1.0974, 0.9113 → fattore 1.0974⁴⁰ ≈ 41 ogni 20 passi.
- `tools/bench_sparse_py.py`, µs per chiamata (setup + solve), sparso / condensato: N = 20 2467 / 583, N = 40 2896 / 1059, N = 60 4754 / 930, N = 80 5433 / `RuntimeError: maximum iterations reached`. cond(H): 1.40e2, 7.38e3, 3.19e5, 1.32e7 (rapporti 52.7, 43.2, 41.5 → 41.1). Diff U_c − U_s: 2.5e-9, 1.1e-5, 4.9e-5.
- Benchmark sparso in C++ tolto dal piano (non serve per il portfolio).
- Tutorial Jazzy: servizio/client Python, parametri in una classe (domande saltate, risposte date da Claude).
- `cartpole_py`: parametro `amplitude` (0.1) letto nel timer, servizio `/fake_plant/reset` (`std_srvs/Trigger`, azzera `t`), nodo `reset_client` (`create_client`, `wait_for_service`, `call_async` + `spin_until_future_complete`). Verifiche: `service list`, `service call` → `success=True, message='t = 0'`, `param set` 0.05 → niente WARN, nome non dichiarato → `Setting parameter failed`, client → `success=True, message=t = 0`. Commit locali `477bb79`, `22830c3`.

**Concetti chiave**
- clang-format = forma del codice; clang-tidy = analisi statica, compila ogni `.cpp` con le flag di `compile_commands.json` e mostra i warning degli header solo se passano `HeaderFilterRegex`.
- Condensato: H = 2(S_uᵀQ̄S_u + R̄) ⪰ 2R̄, ma cond(H) ≥ H₀₀ / H_{N−1,N−1} cresce come |λ_max(A)|^{2N} per un sistema instabile → OSQP perde precisione e a N = 80 non converge. Sparso: P_qp = 2·blkdiag(Q, …, P, R, …), la dinamica sta nei vincoli A x_k − x_{k+1} + B u_k = 0 → niente potenze di A, nnz lineare in N. x̄₀ entra in q (condensato) oppure nei primi n elementi di l e u (sparso).
- In Python lo sparso è più lento perché a ogni chiamata ricostruisce le matrici con scipy e fa il setup di un problema più grande; il benchmark misura setup + solve, non il ciclo online.
- Servizio rclpy: `create_service(Tipo, nome, callback)`, la callback riceve `(request, response)`, riempie e restituisce `response`. Client: `create_client(Tipo, nome)` con lo stesso nome, `call_async` → future, `spin_until_future_complete`. Parametro: `declare_parameter` con default, `get_parameter(…).value` a ogni giro → modificabile a runtime.

**Da rivedere**

*C++*
- `std::vector`: `{ n }` = 1 elemento che vale n, `( n )` = n elementi (terza volta).
- n elementi → `i < n`, mai `i <= n`.
- Un'espressione nel `return` (`*p + 1`) non modifica niente: solo `=`, `+=`, `++`.
- Un risultato giusto non prova che il codice sia giusto: con UB può uscire il valore atteso → ASan.

*Python / ROS 2*
- `for`, `while`, `if`, `def` finiscono con `:`; `not` invece di `!`.
- Misura del tempo: `t0` prima del `for`, `dt` subito dopo, fuori dal ciclo; nel ciclo solo la chiamata.
- Valori da confrontare calcolati nello stesso giro dello stesso `for` (forme `(20,)` e `(80,)`).
- `self` solo dentro i metodi; in `main` il nodo è `node`.
- `get_logger().info()` vuole una sola stringa → f-string `f'x={x}'`.
- Nome del client = nome del servizio. `setup.py` cambiato → rebuild + `source`; `.py` con `--symlink-install` → niente rebuild.

*Shell / nano*
- Riga mancante in `setup.py` e `CMakelists.txt` creato per sbaglio: aprire i file con il percorso completo e controllare che l'asterisco sparisca dopo Ctrl+O.
- Un comando lento non è bloccato: con `2>/dev/null` non si vede l'avanzamento, aspettare il prompt.

*Git*
- Cartella → `git rm -r --cached CARTELLA`; file → `git rm --cached FILE`.

**Domani**: lunedì 7/12 (giornata piena), pacchetto `ament_cmake`, publisher/subscriber e servizio in rclcpp, interfacce custom (msg/srv), file launch Python, Pro Git 7.6 Rewriting History (`rebase -i`).


## 2026-12-07 (lun) · P2a – ROS 2 programmazione

**Fatto**
- Ripasso a memoria: `pred07.cpp` (`vector{ 3 }` vs `( 3 )`); `pred07b.cpp` → `2 7 7`, giusto (precisato da Claude: la cattura per valore copia il puntatore, non l'`int`); `grep -l 'create_' …/*.py | wc -l` = 3 al primo colpo, senza `-r`. `cached-07`: preparazione incompleta (niente `build/`, niente `git init`) → commit `chore: initial` finito nel repo di `~/git-lab`; `git pull` in un repo senza remote; `rm --cached build/` senza `-r`, corretto da solo; `git reset --mixed HEAD~1` lanciato prima di guardare il log (il reflog conferma `26922d0` annullato).
- Teoria: tutorial Jazzy pub/sub C++, servizio C++, *Creating custom msg and srv files*, learncpp 15.1 (`this`) + 3 domande (1 giusta nella sostanza, 2 a metà: thread unico non saputo, callback bloccante giusta; 3 spiegata da Claude).
- `cartpole_interfaces` (`ament_cmake`, `rosidl_generate_interfaces`): `msg/CartPoleState` (`x`, `x_dot`, `theta`, `theta_dot`), `srv/GetMaxAngle` (richiesta vuota → `max_theta_deg`, `samples`). Primo build: `Could not find separator '---'` per uno spazio dopo `---`, trovato con `cat -A`.
- `cartpole_py`: `fake_plant` e `state_monitor` passati a `CartPoleState`. `topic echo` → `The message type … is invalid` in un terminale senza `source` (in `/mnt/c`); `fake_plan` invece di `fake_plant`. Controllo (θ/A)² + (θ̇/(Aπ))² = 1 ok.
- `cartpole_cpp/state_monitor_cpp` (rclcpp, scheletro più pieno su richiesta): sottoscrive `/cart_pole/state`, pubblica θ in gradi su `/cart_pole/theta_deg`, servizio `~/get_max_angle`. `topic hz` = 100.00 Hz, periodo 8–11 ms, dev. std. 0.37 ms (timer Python di `fake_plant`). Servizio: 5.7296° (= 0.1 rad); `samples` 4141 → 6145 → 1977, coerenti con i timestamp (61.5 s, 19.8 s).
- `launch/monitor.launch.py` scritto da me: `fake_plant` con `amplitude` 0.05 + `state_monitor_cpp` → 2.8648° (= 0.05 rad), 3218 campioni.
- Pro Git 7.6 Rewriting History + 3 domande (1 e 2 a metà, 3 sbagliata e spiegata da Claude). `~/git-lab/rebase-i-07`: `fixup` e riordino giusti; `reword` scritto al posto del messaggio, poi corretto.
- Commit locali in `cartpole-ros2`: `feat(cartpole_interfaces)`, `refactor(cartpole_py)`, `feat(cartpole_cpp)` ×2.

**Concetti chiave**
- Nodo rclcpp = classe derivata da `rclcpp::Node`; `create_publisher/subscription/service` restituiscono `SharedPtr` da tenere come membri: in una locale vengono distrutti alla `}` del costruttore e la callback non arriva mai (bug silenzioso). `spin(node)` = executor a thread singolo nel thread del `main`: una callback alla volta; una callback lenta blocca le altre e la coda *keep last 10* scarta i messaggi più vecchi.
- `[this]` cattura il puntatore all'oggetto (come `obj` in un metodo MATLAB) → la lambda chiama i metodi privati e modifica i membri. Messaggio: `.campo` sull'oggetto; `->` su `shared_ptr` (`m_pub->publish(out)`, `response->samples`).
- `rosidl_generate_interfaces` è una funzione CMake → pacchetto di interfacce sempre `ament_cmake`, separato e usato da Python e C++. `CartPoleState.msg` → `cart_pole_state.hpp` / `from cartpole_interfaces.msg import CartPoleState`. Un topic ha un solo tipo: cambiarlo = cambiare tutti i publisher e subscriber.
- Launch: `LaunchDescription([Node(package=…, executable=…, parameters=[{'nome': valore}]), …])`; in un pacchetto C++ `install(DIRECTORY launch DESTINATION share/${PROJECT_NAME})` + `exec_depend ros2launch`; con `--symlink-install` modifiche al `.launch.py` senza rebuild.
- `rebase -i HEAD~N`: gli ultimi N commit, il più vecchio in alto, `HEAD~N` escluso. Si cambia l'azione (prima parola) e l'ordine delle righe; il testo dopo l'hash è ignorato. `squash` unisce al commit sopra e combina i messaggi, `fixup` tiene solo quello sopra. Riscrive gli hash → solo su commit non pushati.

**Da rivedere**

*C++ / ROS 2*
- Maiuscole nei nomi (`OnState` ≠ `onState`); `;` dopo `RCLCPP_INFO(...)`.
- Dopo un copia-incolla, per ogni topic: chi pubblica e chi riceve (subscription sul proprio topic di uscita, ottava volta).
- Salvare la stessa quantità che si confronta (`m_maxDeg = std::abs(deg)`).
- Ordine in un servizio: riempire la risposta → log → azzerare.
- Parametri di un nodo nel launch: `parameters=[{'amplitude': 0.05}]`, non `amplitude=0.05`.
- `The message type … is invalid` = manca `source install/setup.bash` in quel terminale; `Unknown topic` = nessun nodo avviato.
- Spazi invisibili nei file `.srv`: `cat -A` (`--- $`).

*Shell*
- Terminale nuovo: `cd ~` e `source ~/ros2_ws/install/setup.bash` (due volte in `/mnt/c` oggi).
- `ros2 pkg executables PACCHETTO` per i nomi esatti (`fake_plan`).

*Git*
- Esercizio in cartella nuova: `git status` deve dire `No commits yet` prima del primo commit.
- `git pull` solo con un remote (`git remote -v`); `not a git repository` = cartella sbagliata (`~/ros2_ws` non è il repo).
- Prima di `reset` / `rebase`: `git log --oneline -3`.
- `rebase -i`: `HEAD~N` escluso; azione al posto di `pick`, non del messaggio.

**Consolidati**: `grep -l … *.py | wc -l` senza `-r` (secondo primo colpo).

**Domani**: martedì 8/12 festa. Mercoledì 9/12 colloquio Oversonic: solo ripasso leggero (1 h) di ROS 2. Giovedì 10/12: concorrenza C++ (`std::thread`, `std::mutex`, `std::atomic`), executor e callback group, QoS; plant cart-pole in rclpy + LQR in rclcpp a 500 Hz.


## 2026-12-09 (mer) · P2b – Pinocchio (priorità colloqui 15–17/12)

Mattina: primo colloquio Oversonic. Pomeriggio: programma del 10/12 anticipato.

**Fatto**
- Ripasso: `~/git-lab/rebase-i-10`, `fixup` di `fix: typo in B` in `feat: B` (proposto `HEAD~3`, corretto in `HEAD~2`); `topic echo` senza `source` e senza publisher.
- `pin` e `mujoco` installati nel venv di `control-core`; test di importazione ok.
- Teoria Pinocchio: documentazione, cheat sheet, `examples/overview-urdf.py` + 4 domande (1 a metà, 2 non saputa, 3 sbagliata, 4 a metà; spiegate da Claude).
- `~/pin-lab/dp01/double_pendulum.urdf`: doppio pendolo piano (asse y, masse puntiformi m₁ = 1 a l₁ = 1, m₂ = 0.5 a l₂ = 0.8, frame `tip` con giunto `fixed`); `nq = nv = 2`.
- Formule a mano con Lagrange: p_tip, J_lin, M(q) (passo 3 controllato con Claude), g(q), C(q,q̇)q̇ (passo 5 controllato con Claude).
- `dp01.py`: p_tip, J_lin, M, g, h da Pinocchio uguali alle formule (differenze 0 e 1.1e-16) con q = (0.3, 0.5), q̇ = (1.0, 0.5): M = [[2.52206605, 0.67103302], [0.67103302, 0.32]], g = (7.16348514, 2.8149053), h = (6.92377237, 3.00667552). In pin 4.x `crba` restituisce M piena.

**Concetti chiave**
- `Model` = parametri costanti, condivisibile; `Data` = buffer dei risultati allocato una volta (`createData`), uno per thread → niente allocazioni nel loop.
- `rnea(q, v, a)` = M(q)a + h(q, v): con a = 0 dà h (gravità compresa), con v = a = 0 dà g(q), non 0. `crba` = M (fino alla 3.x solo il triangolo superiore → `np.triu(M) + np.triu(M, 1).T`).
- Giunto continuo: nq = 2 (cos θ, sin θ), nv = 1 → si integra con `pin.integrate`, non con `q + v*dt`. Base flottante: nq = 7, nv = 6. In MuJoCo un `hinge` ha nq = 1.
- `forwardKinematics(q[, v[, a]])` aggiorna i giunti (`oMi`); i frame (`oMf`) solo con `updateFramePlacements`. `getFrameJacobian(…, LOCAL_WORLD_ALIGNED)[:3]` → ṗ_tip = J q̇.
- M(q) dai coefficienti di T = ½q̇ᵀMq̇ (termine misto senza ½); g = ∂U/∂q; Cq̇ è quadratico in q̇, unico come vettore ma non come matrice C.

**Da rivedere**

*Pinocchio / dinamica*
- `rnea(q, 0, 0)` = g(q): la gravità resta sempre.
- ∂U/∂q₁: q₁ compare in **tutti** i link successivi (termine m₂g l₂sin(q₁+q₂) dimenticato).
- Ogni elemento di C(q,q̇) contiene una velocità; dopo una copia controllare segno e indice (`v[0]`/`v[1]`).
- Le funzioni di Pinocchio si cercano con `dir(pin)` e `help(pin.nome)`.

*Python*
- Una funzione restituisce solo ciò che segue `return`.
- `np.array([a, b])` → (2,); `[[a], [b]]` → (2, 1), e `(2,) − (2, 1)` dà una 2×2 senza errore.
- `np.sin`, non `sin`; `[q]` nella documentazione = argomento opzionale, non va scritto.
- Una variabile si usa solo dopo averla calcolata (`M_pin` nel punto 4 prima del punto 3).

*URDF*
- Ogni `link` dichiarato una sola volta (`tip` duplicato); il giunto `fixed` ha solo `parent`, `child`, `origin`.

*Git / ROS 2*
- `rebase -i HEAD~N`: N = numero di commit da modificare; `HEAD~N` è la base ed è escluso.
- `colcon build` costruisce; `source install/setup.bash` attiva l'overlay in ogni terminale nuovo. `does not appear to be published` = manca il nodo publisher.

**Domani**: giovedì 10/12, teoria MuJoCo (MJCF, `mjModel`/`mjData`, `mj_step`, attuatori, contatti); URDF e MJCF del WIP planare (M(q)q̈ + h = Sτ, S = [1; −1]); confronto di M e h tra Pinocchio e MuJoCo (`mj_fullM`, `qfrc_bias`).


## 2026-12-10 (gio) · P2b – MuJoCo + WIP planare (priorità colloqui 15–17/12)

**Fatto**
- Ripasso: `rnea(q, 0, 0)` = g(q) giusto; forma di (2,) − (2, 1) detta (2, 1) invece di (2, 2) (seconda volta); `rebase -i HEAD~2` giusto.
- Teoria MuJoCo: Overview, Computation (equazione del moto, tabella), XML Reference, Python Bindings; 3 domande spiegate da Claude.
- `~/mj-lab/pend01`: pendolo in MJCF, M = 0.2501 e `qfrc_bias` = 1.44952661 = m g l sin q (errori 1e-16 e 0). MuJoCo 4.1: `d.qM` non esiste più (→ `d.M`), `mj_fullM(m, d, M)`.
- Parametri dalla tesi (`WIPDDPMPCPPdef_craneX7pickplacedef.m`): r = 0.075, m_b = 88.1, l = c_b = 0.264, I_b = 7.504334; `p.m_w`, `p.I_w` sono per ruota (`2*Kw`) → ruota equivalente m_w = 2.42, I_w = 1.046e-2.
- `~/wip-mujoco-wbc` (locale, `git init`): `models/wip_planar.urdf` (world → cart → chassis → wheel, giunti x, theta, psi revolute con limiti, nq = nv = 3) e `models/wip_planar.xml` (slide + hinge nello stesso body, motor `tau` su psi, nq = nv = 3, nu = 1).
- `scripts/compare.py` con q_r = (0.4, 0.3), v_r = (1.0, −0.5): Pinocchio vs MuJoCo 5e-15 su M e 3e-14 su h; M_r = TᵀMT e h_r = Tᵀh vs Lagrange a mano 2e-16 e 1e-14; M_r = [[0.519635, 1.666470], [1.666470, 13.644552]], h_r = (−0.128875, −67.427340); `qfrc_actuator` = (0, 0, 1) → S = (1, −1).
- Prova di caduta (3e) spostata all'11/12.

**Concetti chiave**
- MuJoCo: M v̇ + c = τ + Jᵀf; `qfrc_bias` = c = `rnea(q, v, 0)` di Pinocchio. Si scrivono `d.qpos` e `d.qvel`, si chiama `mj_forward`, poi si leggono M (sparsa in `d.M` → `mj_fullM`), `qfrc_bias`, `qfrc_actuator`. mjModel/mjData = Model/Data di Pinocchio, ma lo stato sta in mjData.
- Più giunti nello stesso body MJCF si applicano in ordine; `pos` e `axis` sono nel frame del body. Con `inertiafromgeom="false"` le geom sono solo grafica e collisione.
- Rotolamento puro: q = (x, θ, ψ) = T (φ, θ), T = [[r, 0], [0, 1], [1, −1]] costante → M_r = TᵀMT, h_r = Tᵀh; la forza del pavimento non lavora sui moti permessi (TᵀQ_c = 0); la coppia sul giunto relativo ψ dà Tᵀ(0, 0, τ) = (τ, −τ) → S = [1; −1].
- WIP in (φ, θ): M_r = [[(m_w + m_b)r² + I_w, m_b r l cos θ], [·, m_b l² + I_b]], h_r = (−m_b r l sin θ θ̇², −m_b g l sin θ); φ non compare (coordinata ciclica).

**Da verificare nella tesi**
- I_b = 4.059 + (I_lift + m_lift l_lift²) è costruita all'asse ("about wheel contact"), ma M(2,2) aggiunge `I_b + m_b c_b²` → termine di Steiner contato due volte (inerzia di pitch all'asse 13.64 invece di 7.50 kg·m²). Stesso schema per I_1, I_2, I_3 del braccio. Da decidere prima dell'LQR.
- c_b = 0.264, ma (66.6·0.231 + 21.5·0.3975)/88.1 = 0.2716.

**Da rivedere**

*Python / NumPy*
- Broadcasting: le dimensioni si confrontano da destra, uguali oppure 1 → (2,) − (2, 1) = (2, 2), senza errore. Controllare `.shape` prima di sottrarre.
- Quadrato = `**2` (`dth**2` dimenticato).
- Variabile da confrontare = la funzione giusta (`reduce` chiamata due volte invece di `M_h_hand`).

*MuJoCo*
- `mj_forward` dopo aver scritto `qpos`/`qvel` e prima di leggere M e bias (dimenticato → errore 90.52 = massa totale).
- API cambiate tra versioni: `mujoco.__version__`, `help(mujoco.nome)`, confrontare "supported" con "invoked with".

*XML / URDF*
- Un elemento = un solo tag con tutti gli attributi, chiuso con `/>` (due `<joint>` = due giunti).
- `XML_ERROR_MISMATCHED_ELEMENT` = un tag aperto e mai chiuso.
- Due righe `<inertia>` simili: modificata quella del link sbagliato e `iyy="0"` nel chassis. Controllo: `grep -n -e '<link' -e 'inertia ' FILE`.

*Dinamica*
- Formule del doppio pendolo copiate per il WIP: sistema diverso, ricavare da capo (copia-incolla, nona volta).

**Domani**: venerdì 11/12, prova di caduta in MuJoCo; decisione su I_b (tesi vs corretta); linearizzazione del WIP ridotto attorno a θ = 0, DLQR, disturbo a impulso, grafici e video; repo pubblico `wip-mujoco-wbc`.


## 2026-12-11 (ven) · P2b – LQR del WIP planare in MuJoCo (priorità colloqui 15–17/12)

**Fatto**
- Ripasso: forma di (2,) − (2, 1) = (2, 2) giusta (terza volta), valori non scritti → [[0, 1], [−1, 0]] spiegato; letture di M senza `mj_forward` (seconda volta); righe prima di `ros2 topic echo` non ricordate.
- Teoria MuJoCo: Computation (soft contact, condim, friction cones), mjData (`ctrl` nu, `qfrc_applied` nv, `xfrc_applied` nbody×6 al CoM in frame mondo), XML `actuator/general` (`ctrlrange`, `ctrllimited`, `gear`) e `body/camera` (`xyaxes`, `trackcom`), notebook ufficiale per `mujoco.Renderer` + 4 domande (spiegate da Claude).
- Decisione su I_b: 7.504334 è all'asse (al contatto I_com < 0) e la tesi riaggiunge m_b l² → Steiner doppio. Nel modello I_b,com = 1.364116 in URDF e MJCF → M_r(2,2) = 7.504334.
- MJCF: senza DOF verticale la ruota non poteva rotolare (N ≈ 0 → attrito nullo) → giunto `z`, `qpos` = (x, z, θ, ψ); luce, `ctrlrange` ±40, camera `side`. `compare.py` con `IDX_RED = [0, 2, 3]` e `np.ix_`: Pinocchio vs MuJoCo 3e-17 / 3e-14, a mano 2e-15 / 1e-14, S = (1, −1).
- `fall_test.py`: θ₀ = 0.02, τ = 0 → θ(0.2) = 0.10579 vs θ₀ cosh(λt) = 0.10610 (0.29 %), scorrimento max 1.4e-4 m.
- `linearize.py`: A, B analitiche e con differenze centrali su Pinocchio (err 2e-9 / 9e-15); ∂θ̈/∂θ = 138.402 → λ = 11.764 s⁻¹, ∂φ̈/∂θ = −464.606, B = (0, 10.7963, 0, −2.64286).
- `lqr_sim.py`: ZOH Ts = 0.002 + `dlqr` di `ccref`, Q = diag(1, 1, 100, 1), R = 0.1 → K = [−3.011, −4.423, −228.11, −36.00], max |eig(Ad − BdK)| = 0.99796. θ₀ = 0.05 recuperato in ~1 s (sottoelongazione −0.012 rad); spinta 5 N·s a t = 2 s recuperata con |θ| < 0.02 rad, τ ≈ 1.4 N·m. Picco τ = 20.5 N·m nei primi ms (assestamento del contatto). Scorrimento: offset ~1.5 mm formato nei primi 50 ms, poi costante.
- `media/lqr_impulse.png` e `.mp4` (`mujoco.Renderer`, 30 fps, `imageio`). Repo pubblico `wip-mujoco-wbc`, push di `main` con 6 commit.

**Concetti chiave**
- Il contatto genera forza normale solo se il corpo può muoversi lungo la normale: senza DOF verticale N ≈ 0 e niente attrito. Il contatto soft dà uno scorrimento piccolo ma non nullo (mm), da misurare con e = x − r(ψ + θ).
- Linearizzazione in θ = 0: ∂q̈/∂θ = M₀⁻¹(0, m_b g l)ᵀ, ∂q̈/∂τ = M₀⁻¹S; a τ = 0 θ(t) = θ₀ cosh(λt). Differenze centrali: colonna j = [f(x₀ + εe_j) − f(x₀ − εe_j)] / 2ε, errore O(ε²).
- `d.ctrl` costante su un `mj_step` → ZOH esatta con Ts = `timestep`; stabilità discreta: max |z| < 1 (`np.max(np.abs(np.linalg.eigvals(Ad - Bd @ K)))`).
- `xfrc_applied[body] = (forza, coppia)` nel frame mondo al CoM, resta finché non lo azzeri; Jᵀf dà anche il momento su θ.
- Stato dai sensori φ = ψ + θ; xyaxes = assi x e y dell'immagine nel mondo, la camera guarda lungo −(x × y).

**Da rivedere**

*Python / NumPy*
- Il risultato di una funzione va assegnato (`M_r, h_r = reduce(M, h)`); `NameError` = riga che lo calcola mancante o cancellata.
- Forma come tupla: `np.zeros((4, 1))`; `np.diag([…])` con una lista.
- `print("K =", K)`: le parti separate da virgole.
- `[0]` si applica a ciò che sta subito a sinistra: `-(K @ x)[0]`, non `-K @ x[0]`.
- Prima il modulo, poi il massimo: `np.max(np.abs(…))` (anche per l'errore relativo).
- Variabili di un ciclo (`dx`) restano dopo il ciclo: non riusarle per sbaglio (`u0 + dx`).
- Variabili usate da più funzioni → a livello di modulo, non dentro `main`.
- Un nome = una cosa: `x` stato LQR ≠ x del carrello; `R` raggio ≠ `R_lqr`.

*MuJoCo*
- Scrivi lo stato → `mj_forward` → leggi (seconda volta senza).
- Cambiata la dimensione di `qpos`: `grep` di tutte le letture `d.qpos`, `d.qvel`, `d.qfrc_…`.
- Log dopo `mj_step`: rileggere da `d.qpos`, non mescolare valori di prima e di dopo lo step.

*Ambiente*
- `Command 'pip' not found` = venv non attivo: `source ~/control-core/.venv/bin/activate`.
- `savefig` non crea cartelle: `mkdir -p media`.
- Controllare `.gitignore` prima di aggiungere file (`*.mp4` ignorato).

*ROS 2*
- Terminale nuovo: `cd ~` + `source ~/ros2_ws/install/setup.bash` (non ricordato).

**Consolidati**: forma di un broadcasting (2,) − (2, 1).

**Domani**: sabato 12/12 (4 h), Pinocchio in C++ (`sudo apt install ros-jazzy-pinocchio`, CMake, `crba`/`rnea` sull'URDF del WIP) che verifica M_r e h_r di oggi; inizio del README di `wip-mujoco-wbc` con grafico e video.



## 2026-12-13 (dom) · P2b – Pinocchio in C++ + README (priorità colloqui 15–17/12)

Programma di sabato 12/12 fatto domenica.

**Fatto**
- Ripasso: le 4 risposte (`mj_forward` tra scrittura e lettura, `-(K @ x)[0]` e raggio spettrale, `cd` + attivazione del venv, `git rm -r --cached build/`) date da Claude su richiesta, da rifare a memoria.
- Teoria: README di Pinocchio (sezione ROS, `find_package`), `examples/overview-urdf.cpp`, commenti di `crba.hpp` e `rnea.hpp` + 3 domande (1 a metà: binding Python che simmetrizza non saputo; 2 giusta nella sostanza; 3 a metà: `CMAKE_PREFIX_PATH`, non il workspace).
- `ros-jazzy-pinocchio` 4.1.0 (dopo `cd ~` e `apt update`); config in `/opt/ros/jazzy/lib/x86_64-linux-gnu/cmake/pinocchio/`.
- `wip-mujoco-wbc/cpp/CMakeLists.txt` giusto al primo colpo (`find_package(pinocchio)`, `target_compile_features cxx_std_17`, `pinocchio::pinocchio`).
- `cpp/wip_check.cpp`: `buildModel`, `crba` + simmetrizzazione, `rnea` per h e g, Mr = TᵀMT, hr = Tᵀh, `wipHand` con Lagrange, confronto `cwiseAbs().maxCoeff()`. M = [[90.52, 22.2196, 0], [22.2196, 7.51479, 0.01046], [0, 0.01046, 0.01046]], h = (−1.71833, −67.4273, 0), g = (2.8e-14, −67.4273, 0); Mr = [[0.519635, 1.66647], [1.66647, 7.50433]], hr = (−0.128875, −67.4273); OK con exit code 0, FAIL ed exit code 1 con kIb = 1.0.
- README di `wip-mujoco-wbc` (scritto da Claude su richiesta): modello, parametri, verifiche, LQR, comandi. PR `feat/cpp-pinocchio-check` con rebase and merge.

**Concetti chiave**
- `crba` in C++ riempie solo il triangolo superiore di `data.M` (anche in 4.1); il binding Python simmetrizza. Copia + `M.triangularView<Eigen::StrictlyLower>() = M.transpose().triangularView<Eigen::StrictlyLower>()` (MATLAB `triu(M) + triu(M,1)'`).
- `rnea` e `crba` restituiscono riferimenti a `data.tau` e `data.M`: dichiarare il risultato per valore (`Eigen::VectorXd h{ … }`), altrimenti la chiamata successiva lo sovrascrive.
- `find_package` cerca `<nome>Config.cmake` nei prefissi standard e in `CMAKE_PREFIX_PATH` (anche in `lib/<arch>/cmake/<nome>/`); `source /opt/ros/jazzy/setup.bash` aggiunge `/opt/ros/jazzy`.
- Dimensione nota in compilazione → tipo fisso (`Matrix<double, 3, 2>`, `Vector2d`); dimensione dal modello → `VectorXd`/`MatrixXd`. Un argomento di template è una costante di compilazione: `model.nv` non può stare tra `< >`.
- M simmetrica ⇒ TᵀMT simmetrica per ogni T: una Mr non simmetrica indica subito un errore nella formula.

**Da rivedere**

*C++ / Eigen*
- `T * qr` con T 3×2 dà 3×1: il tipo del risultato segue le dimensioni (`Vector2d` usato per q).
- `Eigen::Matrix<double, R, C>`: primo argomento il tipo, poi dimensioni costanti; runtime → `VectorXd::Zero(n)`.
- `;` dopo ogni istruzione, anche dopo `{ … }` di un'inizializzazione (errore segnalato alla riga dopo).
- Variabile già creata (`zero`) → usarla, non ricrearla nella chiamata.
- Mr non simmetrica al primo tentativo: controllare la formula prima di cercare altrove.

*Shell*
- Terminale nuovo in `/mnt/c/Users/Utente`: `cd ~` prima di tutto (di nuovo).
- `is not installed` = il comando di installazione non è stato eseguito o è fallito: rileggere l'output di `apt`.

**Domani**: lunedì 14/12 (3 h, margine), 3–4 slide della demo (modello, verifiche, LQR + video), ripasso con il documento "Preparazione secondo colloquio Oversonic" e delle domande di Pinocchio, ripasso a memoria delle 4 domande di oggi.



## 2026-12-21 (lun) · P2b – Concorrenza in C++

Il piano di sabato 19/12 non è stato fatto (report per il laboratorio): i blocchi 1–2 sono stati spostati a oggi.

**Fatto**
- Ripasso: `cd ~` + `source ~/control-core/.venv/bin/activate` dati da Claude; `ripasso21.py` (`mj_forward` e `(K @ x)[0]` trovati da solo, ordine di `max` e `abs` con indizio); `ripasso21dic.cpp` (3×1 in un `Vector2d`, `n` runtime tra `< >`, `;` mancante, con indizi) → `0.2 0.3 0.1`; `~/git-lab/cached-21` (`.gitignore` da solo, `-r` di `git rm -r --cached` con indizio).
- Teoria: `std::thread`, data race, `std::mutex` + `std::lock_guard`, `std::atomic` + 3 domande (1 a metà, 2 spiegata da Claude, 3 giusta nella sostanza).
- `~/cpp-lab/thread-19/race.cpp`: due thread, 1 000 000 incrementi ciascuno. Senza sincronizzazione 1335081, 1538032, 1439230 invece di 2000000; mutex e atomic sempre 2000000. Tempi senza ottimizzazione: race 4.2 ms, atomic 32.3 ms, mutex 148.6 ms. Con `-O2` anche race dà 2000000, ma ThreadSanitizer segnala lo stesso la data race.
- `~/cpp-lab/thread-19/shared_state.cpp`: classe `SharedState` con `set`/`get`, controllo (θ/A)² + (θ̇/(Aω))² = 1. Letture incoerenti senza mutex: 487 su 381319, 468 su 585177, 1372 su 463425; con mutex 0 in 3 lanci. ThreadSanitizer pulito con il mutex.

**Concetti chiave**
- Data race = due thread sulla stessa variabile, almeno uno scrive, nessuna sincronizzazione → comportamento indefinito. `++c` = leggi, somma, scrivi: se due thread leggono lo stesso valore, un incremento si perde.
- `std::lock_guard` prende il mutex nel costruttore e lo rilascia nel distruttore, alla `}`, anche con un `return` anticipato (RAII, come `osqp_cleanup`).
- `std::atomic` basta per una variabile singola (contatore, flag di stop). Per valori che devono restare coerenti (θ e θ̇) serve un mutex e un solo `get()` che copia tutto lo stato: due getter separati, ognuno con il suo lock, danno una coppia incoerente senza data race, e ThreadSanitizer non la vede.
- `mutable` sul mutex: `get() const` può prendere il lock e continua a proteggere `m_state`.
- Nel loop di controllo: lock → copia dello stato → rilascio → calcolo di u.

**Da rivedere**

*C++*
- Lambda: `auto nome = [cattura](parametri) { corpo };` con `=`, `()` e `;` finale.
- Ogni `std::thread` vuole `join()` prima della `}`, altrimenti `terminate called without an active exception`.
- Getter: `Tipo get() const { return m_x; }`, nessun parametro, `const` dopo le parentesi (terza volta).
- Costruttore = nome della classe, nessun tipo, gira una volta; `set` = metodo `void`, si chiama quante volte serve.
- Verso del confronto (`< 1e-9` invece di `> 1e-9`): contava le letture coerenti. Contatore strano → provare totale − contatore.
- Il tipo a sinistra segue le dimensioni del risultato: `T * qr` è 3×1 (seconda volta).
- Un risultato giusto non prova che non ci sia una data race → ThreadSanitizer.

*Python*
- Raggio spettrale: `np.max(np.abs(…))`, prima il modulo (seconda volta).

*Shell / Git*
- Venv: `source <progetto>/.venv/bin/activate`.
- `git rm -r --cached CARTELLA` (terza volta senza `-r`).
- ThreadSanitizer in WSL: `unexpected memory mapping` → `setarch -R ./programma`.

**Domani**: martedì 22/12, executor, callback group e QoS in ROS 2 (`cartpole_cpp/executor_demo`); poi LQR del cart-pole in rclcpp a 500 Hz. Da correggere in `wip-mujoco-wbc`: `wipHand` in `cpp/wip_check.cpp` ignora `qr` e `vr`, manca la stampa `FAIL`.



## 2026-12-26 (sab) · P2b – Executor, callback group e QoS in ROS 2

Giorno di festa usato per recuperare il piano del 22/12 (22–24/12 non fatti, nessuna voce). Blocco 4 rimandato a domenica 27/12.

**Fatto**
- Ripasso: `rip26.cpp` (`;` dopo la lambda e `t2.join()` trovati da solo; `int get() const` + `mutable std::mutex` con indizi) → `2000`; raggio spettrale giusto; u scritto `-k*x` invece di `-(K @ x)[0, 0]`; `~/git-lab/cached-26` e righe del terminale ROS 2 fatti.
- Teoria ROS 2 Jazzy: About Executors, Using Callback Groups, About QoS Settings + 3 domande (1 giusta nella sostanza, 2 spiegata da Claude, 3 compatibilità giusta ma RELIABLE scelto per lo stato a 500 Hz → BEST_EFFORT).
- `cartpole_cpp/src/executor_demo.cpp` (eseguibile `executor_demo_cpp`): timer 10 ms + servizio `~/slow` (`std_srvs/Trigger`, 200 ms), parametri `multi` e `separate_group`, `m_ticks` `std::atomic<int>`. Gap del timer: A (single, stesso gruppo) 207.6 ms; B (multi, stesso gruppo) 208.2 ms; C (single, gruppi diversi) 212.8 ms, più un 135.6 ms dovuto a WSL; D (multi, gruppi diversi) nessun gap, ticks 545 → 713 → 869.
- QoS da CLI: pub `best_effort` + echo `reliable` → nessun messaggio; echo `best_effort` → ok; `ros2 topic info -v`.
- `wip-mujoco-wbc`: bug di `wipHand` dimostrato con qr = (0.4, 0.7) (FAIL); corretto (θ = qr(1), θ̇ = vr(1), `std::sin`, stampa `FAIL`) → OK con (0.4, 0.7) e (0.4, 0.3), FAIL con `kIb = 1.0`. PR `fix/wiphand-args`.

**Concetti chiave**
- Executor = chi esegue le callback. `SingleThreadedExecutor`: una alla volta; una callback lenta blocca anche i timer e le scadenze perse non si recuperano.
- `MutuallyExclusive` = una callback del gruppo alla volta (gruppo di default del nodo); `Reentrant` = anche in parallelo. Parallelismo reale solo con `MultiThreadedExecutor` **e** gruppi diversi (o `Reentrant`).
- Callback in parallelo che condividono membri = data race come con `std::thread` → `std::atomic` per una variabile, mutex + un solo `get()` per uno stato coerente.
- QoS: pub RELIABLE + sub BEST_EFFORT compatibili, il contrario no. Stato ad alta frequenza: BEST_EFFORT, KEEP_LAST depth 1 (`SensorDataQoS`): conta il campione più recente, ritrasmettere aggiunge latenza.
- `create_wall_timer`/`create_service` restituiscono uno `SharedPtr`: se non lo salvi in un membro, vengono distrutti subito. `ros2 run` vuole il nome del target CMake; il servizio prende il nome del nodo.

**Da rivedere**

*C++*
- Getter `const` che prende un lock → `mutable std::mutex` (quarta volta sul getter).
- Callback = funzione, non stringa: `[this]() { onTimer(); }`; callback di servizio con i parametri (request, response).
- `bool` senza virgolette: `"true"` compila e vale `true` (anche `"false"`).
- Numero → testo: `std::to_string(n)`, non `std::string(n)`.
- `std::chrono`: `.count()` per avere il `double`; non confrontare `double` e durata; `now` letto una sola volta.
- Nome del parametro ROS ≠ variabile C++: `get_parameter("nome").as_bool()`.
- Log: `RCLCPP_WARN(get_logger(), "gap: %.1f ms", dt)`.

*Python*
- Prodotto matrice-vettore con `@`, non `*`: (1, 4) * (4, 1) dà (4, 4) senza errore; da (1, 1) a scalare → `[0, 0]`.

*ROS 2*
- `ros2 run <pacchetto> <target>`; in caso di dubbio `ros2 pkg executables <pacchetto>`.
- Stato a 500 Hz: BEST_EFFORT, non RELIABLE.

**Domani**: domenica 27/12, blocco 4 del piano del 22/12: `plant_sim_cpp` (`rk4Step` + `cartPoleDynamics`, `SensorDataQoS`, 500 Hz), `lqr_controller_cpp` (Q = diag(1, 1, 10, 1), R = 0.1, Ts = 0.002 → K ≈ [−3.1149, −5.6376, −45.559, −10.296]), `balance.launch.py`; poi rosbag2, PlotJuggler, jitter e CI di `cartpole-ros2`.



## 2026-12-28 (lun) · P2b – Cart-pole LQR in rclcpp a 500 Hz

Blocco 4 del piano del 22/12 (domenica 27/12 non fatto). Ripasso rimandato.

**Fatto**
- `cartpole-ros2` trovato in `~/ros2_ws/src/cartpole-ros2` (`find ~/ros2_ws -name .git`); cancellato `executor_demo.cppnano` vuoto; branch `feat/lqr-balance`, fast-forward su main.
- `cartpole_cpp/src/plant_sim.cpp` (`plant_sim_cpp`): parametro `theta0` (default 0.1), `cartPoleDynamics` + `rk4Step<4, 1>` con lambda `[this](x, u)`, timer 2 ms, pub `/cart_pole/state` (`CartPoleState`) e sub `/cart_pole/force` (`Float64`) con `SensorDataQoS`. `ros2 topic hz`: 499.9 Hz, std 0.13 ms, max 7 ms (WSL). Senza controllore θ diverge.
- `cartpole_cpp/src/lqr_controller.cpp` (`lqr_controller_cpp`): `cartPoleLinearUpright` → `StateSpace<4, 1>` (ZOH, Ts = 0.002) → `dlqr<4, 1>` con Q = diag(1, 1, 10, 1), R = 0.1, tol 1e-9 → K = [−3.1149, −5.6376, −45.5594, −10.2964]; u = −K x nel callback dello stato.
- `launch/balance.launch.py`: θ₀ = 0.05 portato a |θ| < 1e-3 in circa 3 s.
- Primo comando ricevuto: F = 4.007 N invece di −K₃θ₀ ≈ 2.3 N: il controllore si collega circa 0.1 s dopo l'impianto, e nel frattempo θ = θ₀ cosh(λt), λ = √((M + m)g/(Ml)) = 4.646 s⁻¹ → a 0.12 s θ ≈ 0.058, θ̇ ≈ 0.136 → u ≈ 4.0 N.
- CMake: `find_package(Eigen3)`, include da `$ENV{HOME}/control-core/include`, `target_link_libraries(… Eigen3::Eigen)`; `<depend>eigen</depend>` in `package.xml`.

**Concetti chiave**
- Il namespace di un messaggio è il pacchetto che lo definisce, lo stesso dell'`#include`: `std_msgs/msg/float64.hpp` → `std_msgs::msg::Float64`; `cartpole_interfaces/msg/cart_pole_state.hpp` → `cartpole_interfaces::msg::CartPoleState`.
- La lambda passata a `rk4Step` deve usare i suoi argomenti `x`, `u`: RK4 la chiama con stati intermedi. Con `m_x` dentro, k1 = k2 = k3 = k4 → Eulero.
- `rclcpp::spin` = SingleThreadedExecutor: `onForce` e `onTimer` mai in parallelo → `m_u` senza mutex.
- Template con tipi Eigen: argomenti espliciti (`rk4Step<4, 1>`, `dlqr<4, 1>`).
- All'avvio impianto e controllore non sono sincronizzati: la scoperta DDS lascia circa 0.1 s di anello aperto.

**Da rivedere**

*C++ / rclcpp*
- Namespace dei messaggi: sbagliato tre volte (`cartpole_interfaces::msg::Float64`, `std_msgs::msg::CartPoleState` due volte). Guardare l'`#include` prima di scrivere il tipo.
- `a{ b }` / `a = b`: il valore va da destra a sinistra (`theta0{ m_x[2] }` al contrario).
- Membro già dichiarato → nel costruttore solo `m_x(2) = …`, senza tipo (altrimenti shadowing).
- Lambda: parametri con il tipo e `return` (prima versione senza tipi, con `m_x`/`m_u` e senza `return`).
- `SharedPtr` → `msg->campo`, non `msg.campo`.
- `RCLCPP_INFO`/`RCLCPP_ERROR(get_logger(), "formato", …)`: il logger come primo argomento.
- Oggetto messaggio: `std_msgs::msg::Float64()`, con le parentesi.
- `Eigen::Matrix<double, 1, 1> R = 0.1;` non compila → `R << 0.1;`.
- Copia-incolla: `StateMonitor` nel `main` di `plant_sim` (decima volta: rileggere i nomi).
- `−` (U+2212) copiato da un testo formattato → `stray '\342'`: i segni si riscrivono dalla tastiera; controllo con `grep -nP '[^\x00-\x7F]' file`.
- Elementi Eigen con `()`: `m_x(2)`, `m_u(0)`.

*ROS 2 / build*
- `<depend>X</depend>` = `build_depend` + `build_export_depend` + `exec_depend`: una forma sola, altrimenti `redundant`.
- Molti errori di compilazione → correggere solo il primo e ricompilare.
- `ros2 topic echo` avviato prima del publisher → serve il tipo: `ros2 topic echo /topic std_msgs/msg/Float64 …`.
- `git status` in `~` → `not a git repository`: prima trovare il repo.

*Python*
- NOT logico: `not` in Python, `!` in C++, `~` in MATLAB; `~` in Python e C++ è il NOT bit a bit.

**Domani**: martedì 29/12, ripasso rimandato di oggi; rosbag2 di `balance.launch.py`, PlotJuggler (θ, F, primo comando circa 0.1 s dopo l'avvio), jitter del loop Python vs C++; repo pubblico `cartpole-ros2` con README e CI (`colcon build` + `colcon test`).



## 2026-12-29 (mar) · P2b – Test, rosbag2, PlotJuggler, jitter e CI di cartpole-ros2

**Fatto**
- Ripasso: `rip29.cpp` (`R << 0.1` e `mutable std::mutex` trovati da solo; shadowing di `m_x` e verso di `m_x(2) = theta0` con indizio; `std::to_string` non ricordato) → `theta = 0.050000 R = 0.1`; `rip29.py` giusto al primo colpo ((2, 2), −1.0, √2, False); `~/git-lab/cached-29` con `git rm -r --cached build/` al primo colpo; echo di `/cart_pole/force` prima del publisher con il tipo `std_msgs/msg/Float64`.
- Teoria ROS 2 Jazzy: Running Tests from the Command Line, Writing Basic Tests with C++ with GTest, ament_cmake "Linting and Testing" + 3 domande (tutte a metà, spiegate da Claude).
- `colcon test` sul workspace: corretti flake8 (W391 in `balance.launch.py`; 14 errori in `cartpole_py`: import inutilizzati e in ordine sbagliato, righe vuote, rientro in `setup.py`, `theta`/`dtheta` ricalcolati), lint_cmake (spazi a fine riga) e xmllint (`member_of_group` prima dei `test_depend`) in `cartpole_interfaces`; `uncrustify` disattivato (`set(ament_cmake_uncrustify_FOUND TRUE)`, stile clang-format); `cartpole_py/fake_plant.py` vuoto e tracciato dal 7/12 rimosso con `git rm`.
- `cartpole_cpp/test/test_lqr_gain.cpp` (`ament_add_gtest`): `MatchesReference` (K = [−3.1149, −5.6376, −45.5594, −10.2964], tol 1e-4) e `ClosedLoopStable` (raggio spettrale di Ad − BdK < 1), `ASSERT_TRUE` sulla convergenza di `dlqr`; fallimento apposta con K(0, 2) = −45.0.
- `ros2 bag record` avviato prima di `balance.launch.py` → `~/bags/balance_01` (3149 stati, 3132 forze); PlotJuggler (`ros-jazzy-plotjuggler-ros`, MCAP, publish time) con θ e F, `media/balance.png`.
- `fake_plant` con parametro `rate_hz` (Ts = 1/rate_hz per timer e integrazione). `tools/jitter.py` con `rosbag2_py.SequentialReader`, a 500 Hz su circa 30 s: rclpy media 2.000 ms, σ 0.104 ms, p99 2.269 ms, max 4.154 ms, 2 > 3 ms su 15911; rclcpp media 2.000 ms, σ 0.117 ms, p99 2.352 ms, max 3.786 ms, 13 su 17982.
- Avvio di `balance.launch.py`: primo comando 32 ms dopo il primo stato (circa 0.1 s il 28/12) → F₀ atteso ≈ −K₃θ − K₄θ̇ ≈ 2.66 N.
- `cartpole-ros2` pubblico: CI in `ros:jazzy-ros-base` (control-core clonato in `$HOME`, rosdep, `colcon build`, `colcon test` + `colcon test-result`); README in inglese scritto da Claude su richiesta (modello, LQR, grafico, tabella dei tempi, test, comandi); PR `feat/test-ci-readme` con rebase and merge; `main` protetto con check `build`.

**Concetti chiave**
- `colcon test` esegue i test e salva gli XML in `build/<pkg>/test_results/`, uscendo con 0 anche se falliscono; il verdetto è `colcon test-result --verbose` (exit ≠ 0 con fallimenti). In CI servono entrambi. I risultati di un test tolto restano in `build/` → `colcon test-result --delete-yes`.
- `ament_lint_auto_find_test_dependencies()` registra un test per ogni linter nei `<test_depend>` (gruppo `ament_lint_common`); `set(ament_cmake_<linter>_FOUND TRUE)` prima della chiamata lo salta. Con `-DBUILD_TESTING=OFF` il blocco dei test non viene compilato né registrato.
- `package.xml` formato 3: metadati → tutti i `*_depend` → `member_of_group` → `export`.
- Jitter = σ(Δt). Con un callback leggero (µs contro 2 ms) rclpy e rclcpp hanno jitter uguale entro il rumore: domina l'OS (WSL2, kernel non RT) e DDS. C++ serve quando il callback pesa (MPC, QP) o con garanzie real-time.
- L'avvio di nodi separati non è deterministico (scoperta DDS da 30 a 100 ms): impianto che aspetta un subscriber (`count_subscribers()`) o lifecycle node.

**Da rivedere**

*C++*
- Numero → testo: `std::to_string(x)` (seconda volta; ripasso tra 3 giorni).
- `CartPoleParams` è un tipo: prima l'oggetto (`control_core::CartPoleParams p{};`), poi lo si passa; argomenti nell'ordine della firma `(p, A, B)`.
- Metodi con le parentesi: `sys.Ad()`, non `sys.Ad`.
- Tipo come nella firma: `int maxIter`, non `double`.
- Uscite passate per riferimento (`P`, `K`) dichiarate prima della chiamata; `K` resta zero se `dlqr` non converge → `ASSERT_TRUE(ok)` prima di usarlo.

*Python*
- `:` dopo `while`/`if`; il blocco è il rientro: `if` dentro il `while` (prima versione con l'`if` dopo il ciclo).
- Segnaposto `...` dello scheletro stampati come testo; `source di` dal commento finito nella CI (copia-incolla senza adattare, undicesima volta).
- flake8 di ROS 2: apici singoli, spazio dopo la virgola, righe ≤ 99 caratteri.

*Shell / ROS 2*
- `cp` non crea la cartella di destinazione → `mkdir -p` (come `savefig`).
- Percorso con spazi tra virgolette; `C:\…` → `/mnt/c/…`.
- Un nodo gira finché non lo fermi: la verifica si fa da un altro terminale (`ros2 topic hz`); il traceback `KeyboardInterrupt` dopo Ctrl+C è normale.
- Correzioni in nano: salvare (Ctrl+O, Invio, Ctrl+X) e ricontrollare con il linter sul singolo file.

*Git*
- Titoli dei commit all'imperativo (`ignore`, non `ignored`).
- Branch già spinto: correzione con un commit nuovo + `git push`, non `--amend`.

**Consolidati**: `git rm -r --cached CARTELLA` (primo colpo, da confermare la prossima volta); `ros2 topic echo` con il tipo quando il publisher non c'è.

**Domani**: mercoledì 30/12, inizio P2c: API C di MuJoCo da un programma C++ con CMake (installazione della release, `mj_loadXML`, `mj_step` su `models/wip_planar.xml` di `wip-mujoco-wbc`), poi primo nodo rclcpp che fa girare MuJoCo e pubblica `joint_states`.

## 2026-12-30 (mer) · P2c – API C di MuJoCo ed eccezioni

Sessione sospesa alle 19:45: blocchi 3 (`MjSim` + `mj_fall`) e 4 (nodo `mujoco_sim_cpp`) non fatti.

**Fatto**
- Ripasso: `rip30.cpp` (chiesto come passare `Params` al costruttore e come misurare con `steady_clock`; `std::to_string` da solo) → `J = 0.200000`, 2.2e-4 s (stima di 1e-5 troppo bassa: conta il `std::cout` sul terminale WSL); Python giusto (0.3486…, 44); shell/Git: `cd` prima di `mkdir` (intendeva `mkdir -p`), add/commit/push con indizio, `std_msgs::msg::jointState` invece di `sensor_msgs::msg::JointState`.
- Teoria MuJoCo, API C (Simulation: Initialization, Simulation loop, Data layout, Errors) + 3 domande: 1 `NULL` giusto, `error_sz` creduto la lunghezza dell'errore; 2 ordine di deallocazione invertito, report di ASan creduto "deallocazione sbagliata" (è `detected memory leaks`); 3 indice di θ in `qpos` = 2 giusto, nq = nv attribuito a Eulero (dipende dal tipo di giunto).
- MuJoCo 4.2.0 scaricato in `~/opt` (esito da verificare con `find`).
- learncpp 27.1–27.3 (perché le eccezioni, `throw`/`try`/`catch`, eccezioni e funzioni, stack unwinding). 27.4–27.5, domande ed `exc.cpp` non fatti.

**Concetti chiave**
- `mj_loadXML(file, vfs, error, error_sz)` restituisce `NULL` se fallisce e scrive il messaggio nel buffer `error`, di capacità `error_sz`.
- `mjData` si crea da un `mjModel` e ne dipende: prima `mj_deleteData`, poi `mj_deleteModel`. Senza deallocazione ASan segnala `detected memory leaks`.
- `qpos`/`qvel` seguono l'ordine dei giunti nell'XML: nel WIP (x, z, θ, ψ), quindi θ = `qpos[2]`.
- nq = nv per `slide` e `hinge` (1 e 1); `ball` (4 e 3) e `free` (7 e 6) usano un quaternione → nq > nv, come in Pinocchio.
- Stack unwinding: un'eccezione risale le funzioni chiamanti fino al primo `catch` compatibile e distrugge le variabili locali lungo la strada (i distruttori vengono chiamati).

**Da rivedere**

*C++*
- Misura del tempo: `auto t0{ std::chrono::steady_clock::now() };` … `std::chrono::duration<double>(t1 - t0).count()` in secondi.
- Oggetto di parametri: prima lo si crea, poi lo si passa al costruttore.

*ROS 2*
- Namespace del messaggio = pacchetto dell'`#include` (quarta volta): `sensor_msgs/msg/joint_state.hpp` → `sensor_msgs::msg::JointState`.

*MuJoCo*
- `error_sz` = capacità del buffer, non lunghezza del messaggio.
- Ordine: `mj_deleteData` poi `mj_deleteModel`.

*Shell*
- Cartelle annidate: `mkdir -p`, non `cd` in una cartella che non esiste.

**Domani**: giovedì 31/12 (mezza giornata), ripasso; esito dell'installazione e `mj_versionString()`; learncpp 27.4–27.5 + `exc.cpp`; `MjSim` + `mj_fall`. Nodo `mujoco_sim_cpp` a sabato 2/1.

## 2027-01-02 (sab) · P2c – MuJoCo da C++ e primo nodo rclcpp

31/12 non fatto (nessuna voce). Eccezioni (learncpp 27.4–27.5, `exc.cpp`) spostate a lunedì 4/1.

**Fatto**
- Ripasso: `rip02.cpp` (tipo passato al posto dell'oggetto, `step` senza parentesi, `std::to_string` trovati da solo; getter `const` con indizio) → `t = 0.200000`; include e campi di `sensor_msgs/msg/JointState` spiegati da Claude; `mj_delete…` scritti come dichiarazioni invece che come chiamate (ordine giusto), `error_sz` creduto la dimensione dell'errore (seconda volta); `mkdir -p` al primo colpo, `git init` + add + commit dati da Claude.
- Voce NOTES del 30/12 ricostruita da Claude e pubblicata (PR `docs/notes-30`).
- MuJoCo 4.2.0 in `~/opt/mujoco-4.2.0` (`lib/libmujoco.so`, `include/mujoco/mujoco.h`).
- `wip-mujoco-wbc/cpp/mj_sim.h`: classe `MjSim` (`mj_loadXML` + `mj_makeData` nel costruttore, `mj_deleteData` + `mj_deleteModel` con controllo di `nullptr` nel distruttore, copia `= delete`, `ok()`, `error()`, getter/setter di qpos, qvel, ctrl, `forward()`, `step()`).
- `cpp/mj_fall.cpp`: caduta libera (τ = 0, θ₀ = 0.02 rad, 100 passi da 2 ms) → t = 0.2, θ = 0.10579 contro θ₀ cosh(λt) = 0.106101, errore 0.293 %, exit 0: uguale a `fall_test.py`. CMake con `find_library` e `MODEL_PATH` come definizione di compilazione. ASan pulito; distruttore commentato → `detected memory leaks`; file inesistente → messaggio di MuJoCo, exit 1. `.gitignore`: `build*/`.
- `ros/wip_mujoco_sim` (ament_cmake, collegato in `~/ros2_ws/src` con `ln -s`): nodo `mujoco_sim_cpp` con parametro `theta0`, timer 2 ms (`setCtrl(0, 0.0)` → `step()`), `/joint_states` con `SensorDataQoS` a circa 500 Hz; senza controllo θ = 3.39 rad, x ≈ −4 m. Errore `libmujoco.so.4.2.0: cannot open shared object file` (exit 127) dopo l'installazione → `INSTALL_RPATH`.

**Concetti chiave**
- RAII su una API C: ciò che si crea (`mj_loadXML`, `mj_makeData`) si libera nel distruttore in ordine inverso; copia vietata, altrimenti due distruttori liberano gli stessi puntatori. Da fuori si usano solo i metodi della classe, mai l'API C.
- I membri si costruiscono prima del corpo del costruttore: `MjSim m_sim{ MODEL_PATH };` ha già caricato il modello quando il nodo controlla `m_sim.ok()`.
- Indici: `qpos`/`qvel` per coordinata di giunto (nq = nv = 4), `ctrl` per attuatore (nu = 1). Fuori dall'array = comportamento indefinito, nessun errore del compilatore. Prima il comando, poi `mj_step`.
- RPATH: dalla cartella `build/` l'eseguibile trova le librerie esterne; la copia installata da `install(TARGETS …)` no → `set_target_properties(… PROPERTIES INSTALL_RPATH …)`.
- Per τ = 0 intorno a θ = 0: θ̈ = λ²θ, λ² = m_b g l · M_r,11 / det M_r(0) → λ = 11.764 s⁻¹, θ(t) = θ₀ cosh(λt).

**Da rivedere**

*C++*
- Getter `const` dopo le `()` (quinta e sesta volta: `time()` nel ripasso, `Error()` in `MjSim`).
- Metodo = oggetto + punto + parentesi: `!sim.ok()`, non `!ok`.
- `puntatore->campo[i]`: `m_data->ctrl[i]`, non `ctrl->qvel[i]`.
- Dichiarazione ≠ chiamata: `void mj_deleteData(mjData* d);` è la firma, nel codice si scrive `mj_deleteData(m_data);`.
- Argomenti nell'ordine della firma: `setCtrl(int i, double v)` → `setCtrl(0, 0.0)`.
- Nomi copiati senza adattarli (dodicesima e tredicesima volta): `sim` invece di `m_sim` nel nodo, `thSim`/`thLin` invece di `th_mj`/`th_lin`, `m_jointPub` invece di `m_statePub`. Prima di compilare: Ctrl+W sul vecchio nome in nano.
- `std::to_string(x)` giusto al primo colpo: ripasso tra 7 giorni.

*ROS 2*
- `#include "sensor_msgs/msg/joint_state.hpp"` → `sensor_msgs::msg::JointState`; campi `header`, `name`, `position`, `velocity`, `effort`.
- `RCLCPP_ERROR(get_logger(), "%s", testo.c_str())`: logger e formato (seconda volta).
- `declare_parameter` non crea la variabile: subito dopo `get_parameter("nome").as_double()`.
- `rclcpp::SensorDataQoS`, con la S maiuscola.

*MuJoCo*
- `error_sz` = capacità del buffer, non lunghezza del messaggio (seconda volta).

*Git*
- Repo nuovo: `git init` → modifica → `git add` → `git commit -m "tipo: verbo all'imperativo"`.

**Consolidati**: `mkdir -p` per le cartelle annidate (primo colpo, da confermare la prossima volta).

**Domani**: lunedì 4/1 (3 h), learncpp 27.4–27.5 + `exc.cpp`; `mujoco_sim_cpp` con subscriber della coppia (`Float64` su `/wip/tau`, `SensorDataQoS`) → `setCtrl(0, tau)`; poi nodo `wip_lqr_cpp` con K = [−3.011, −4.423, −228.11, −36.00] e stato (φ, φ̇, θ, θ̇) da `/joint_states`.
